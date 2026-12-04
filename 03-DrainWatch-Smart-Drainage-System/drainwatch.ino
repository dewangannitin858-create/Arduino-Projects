/*
 * DrainWatch - Customized 3-Level Alert System
 * Level 1 (NORMAL)     : Green + White LEDs ON (Steady)
 * Level 2 (WARNING)    : Yellow LEDs ON (Steady) + Short Warning Beep
 * Level 3 (HIGH ALERT) : Blue + ALL LEDs Blinking + Alarm Beep
 *
 * Wiring (Current Clean Circuit):
 *   16x2 LCD (4-bit) : RS=D2, E=D3, D4=D4, D5=D5, D6=D6, D7=D7
 *   Ultrasonic Sensor: TRIG=D8, ECHO=D9
 *   5V Active Buzzer : D10
 *   LED Pairs        : Green=D11, White=D12, Yellow=A2, Blue=A3
 */

#include <LiquidCrystal.h>

// 16x2 LCD Pins (RS, E, D4, D5, D6, D7)
LiquidCrystal lcd(2, 3, 4, 5, 6, 7);

// Sensor & Buzzer Pins
const int TRIG_PIN   = 8;
const int ECHO_PIN   = 9;
const int BUZZER_PIN = 10;

// 4 Color LED Group Pins
const int GREEN_LED  = 11;
const int WHITE_LED  = 12;
const int YELLOW_LED = A2;
const int BLUE_LED   = A3;

// --- CUSTOMIZATION SETTINGS ---
const float EMPTY_DIST_CM      = 27.0; // Sensor height from base (change to 26.5 or 35.0 if adjusted)
const float CALIBRATION_OFFSET = 0.0;  // Fine-tune if needed (+ or - cm)

// 3-Level Water Depth Thresholds (cm)
const float NORMAL_MAX  = 5.0;  // 0.0 to 5.0 cm  -> LEVEL 1: NORMAL (Green + White)
const float WARNING_MAX = 6.7;  // 5.1 to 6.7 cm  -> LEVEL 2: WARNING (Yellow)
                                // Above 6.7 cm   -> LEVEL 3: HIGH ALERT (Blue + All Blinking)

// Timing Settings (milliseconds)
const unsigned long CHECK_INTERVAL = 2000; // Check water level every 2 seconds (change to 5000 for 5s)
const unsigned long BLINK_INTERVAL = 180;  // Fast blink speed for High Alert (lower = faster)
const bool BEEP_ON_WARNING         = true; // Set to false if you want Warning mode silent

// State Variables
int currentLevel = 0; // 0=Error, 1=Normal, 2=Warning, 3=High Alert
bool blinkState = false;
unsigned long lastCheckTime = 0;
unsigned long lastBlinkTime = 0;
unsigned long checkCount = 0;

// Helper Functions for LEDs
void setAllLeds(bool state) {
  digitalWrite(GREEN_LED,  state ? HIGH : LOW);
  digitalWrite(WHITE_LED,  state ? HIGH : LOW);
  digitalWrite(YELLOW_LED, state ? HIGH : LOW);
  digitalWrite(BLUE_LED,   state ? HIGH : LOW);
}

void setLevel1Normal() {
  digitalWrite(GREEN_LED,  HIGH);
  digitalWrite(WHITE_LED,  HIGH);
  digitalWrite(YELLOW_LED, LOW);
  digitalWrite(BLUE_LED,   LOW);
  digitalWrite(BUZZER_PIN, LOW);
}

void setLevel2Warning() {
  digitalWrite(GREEN_LED,  LOW);
  digitalWrite(WHITE_LED,  LOW);
  digitalWrite(YELLOW_LED, HIGH);
  digitalWrite(BLUE_LED,   LOW);
  digitalWrite(BUZZER_PIN, LOW);
}

// Single Ultrasonic Reading (cm)
float readSingleDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(5);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(15); // Optimal trigger pulse for JSN-SR04T
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 30000); // 30ms timeout
  if (duration == 0) return -1.0;

  float dist = (duration * 0.0346) / 2.0; // Speed of sound ~25°C
  if (dist < 5.0 || dist > 400.0) return -1.0; // Reject electrical noise
  return dist;
}

// 3-Sample Median Filter with 80ms Echo Settle Pause
float getFilteredDistance() {
  float readings[3];
  int validCount = 0;

  for (int i = 0; i < 3; i++) {
    float d = readSingleDistance();
    if (d > 0) {
      readings[validCount++] = d;
    }
    delay(80); // Prevents JSN-SR04T false ringing echoes
  }

  if (validCount == 0) return -1.0;
  if (validCount == 1) return readings[0];
  if (validCount == 2) return (readings[0] + readings[1]) / 2.0;

  // Sort 3 readings and return the middle (median) value
  for (int i = 0; i < 2; i++) {
    for (int j = i + 1; j < 3; j++) {
      if (readings[j] < readings[i]) {
        float temp = readings[i];
        readings[i] = readings[j];
        readings[j] = temp;
      }
    }
  }
  return readings[1];
}

void setup() {
  Serial.begin(9600);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  pinMode(GREEN_LED, OUTPUT);
  pinMode(WHITE_LED, OUTPUT);
  pinMode(YELLOW_LED, OUTPUT);
  pinMode(BLUE_LED, OUTPUT);

  // Welcome Screen + Welcome Beep + Quick LED Check
  lcd.begin(16, 2);
  lcd.setCursor(0, 0);
  lcd.print("   WELCOME TO   ");
  lcd.setCursor(0, 1);
  lcd.print(" DRAINWATCH 3-L ");

  setAllLeds(true);
  digitalWrite(BUZZER_PIN, HIGH);
  delay(200);
  digitalWrite(BUZZER_PIN, LOW);
  delay(1200);

  setAllLeds(false);
  lcd.clear();

  Serial.println("=== DrainWatch 3-Level System Started ===");
  // Force an immediate first reading in loop()
  lastCheckTime = millis() - CHECK_INTERVAL;
}

void loop() {
  unsigned long now = millis();

  // 1. Periodic Water-Level Check
  if (now - lastCheckTime >= CHECK_INTERVAL) {
    lastCheckTime = now;
    checkCount++;

    // Pause buzzer briefly while pinging to keep power rail clean
    digitalWrite(BUZZER_PIN, LOW);

    float dist = getFilteredDistance();

    if (dist < 0) {
      currentLevel = 0;
      setAllLeds(false);
      digitalWrite(BUZZER_PIN, LOW);

      lcd.setCursor(0, 0);
      lcd.print("Sensor Error!   ");
      lcd.setCursor(0, 1);
      lcd.print("Check Wiring/Pin");

      Serial.print("[Check #");
      Serial.print(checkCount);
      Serial.println("] ERROR: No valid echo received");
      return;
    }

    float correctedDist = dist + CALIBRATION_OFFSET;
    float waterLevel = EMPTY_DIST_CM - correctedDist;
    if (waterLevel < 0.0) waterLevel = 0.0;

    // Update LCD Line 1 (Live Water Depth)
    lcd.setCursor(0, 0);
    lcd.print("Level: ");
    lcd.print(waterLevel, 1);
    lcd.print(" cm     ");

    // Print Live Data to Serial Monitor
    Serial.print("[Check #");
    Serial.print(checkCount);
    Serial.print("] Dist: ");
    Serial.print(correctedDist, 1);
    Serial.print(" cm | Water: ");
    Serial.print(waterLevel, 1);
    Serial.print(" cm | ");

    // Determine 3 Alert Levels
    lcd.setCursor(0, 1);
    if (waterLevel <= NORMAL_MAX) {
      currentLevel = 1;
      setLevel1Normal();
      lcd.print("Status: NORMAL  ");
      Serial.println("LEVEL 1: NORMAL (Green + White ON)");
    }
    else if (waterLevel <= WARNING_MAX) {
      currentLevel = 2;
      setLevel2Warning();
      lcd.print("Status: WARNING!");
      Serial.println("LEVEL 2: WARNING (Yellow ON)");

      if (BEEP_ON_WARNING) {
        digitalWrite(BUZZER_PIN, HIGH);
        delay(90);
        digitalWrite(BUZZER_PIN, LOW);
      }
    }
    else {
      currentLevel = 3;
      lcd.print("!! HIGH ALERT !!");
      Serial.println("LEVEL 3: HIGH ALERT (Blue + ALL BLINKING)");
    }
  }

  // 2. Continuous Non-Blocking Blinking for Level 3 (High Alert)
  if (currentLevel == 3 && (now - lastBlinkTime >= BLINK_INTERVAL)) {
    lastBlinkTime = now;
    blinkState = !blinkState;

    // Blink Blue + Green + White + Yellow together with Buzzer
    setAllLeds(blinkState);
    digitalWrite(BUZZER_PIN, blinkState ? HIGH : LOW);
  }
}
