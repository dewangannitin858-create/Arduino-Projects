/*
 * DrainWatch - FINAL 5-Second Auto-Check Code
 * Sensor Height = 27.0 cm | Container = 13.0 cm | Pipe = 4.0 cm
 *
 * Pinout:
 *   LCD    : RS=D2, E=D3, D4=D4, D5=D5, D6=D6, D7=D7
 *   Sensor : TRIG=D8, ECHO=D9
 *   Buzzer : D10
 *   LEDs   : Green=D11, White=D12, Yellow=A2, Blue=A3
 */

#include <LiquidCrystal.h>

LiquidCrystal lcd(2, 3, 4, 5, 6, 7);

// --- PINS ---
const int TRIG_PIN   = 8;
const int ECHO_PIN   = 9;
const int BUZZER_PIN = 10;

const int LED_GREEN  = 11; // 2 Green LEDs
const int LED_WHITE  = 12; // 2 White LEDs
const int LED_YELLOW = A2; // 2 Yellow LEDs
const int LED_BLUE   = A3; // 2 Blue LEDs

// --- PHYSICAL SETTINGS (cm) ---
const float EMPTY_DIST_CM    = 27.0; // Base to sensor height
const float CONTAINER_HEIGHT = 13.0; // Container total height

// --- 4-STAGE THRESHOLDS (cm from base) ---
const float GREEN_MAX  = 5.5; // 0.0 - 5.5 cm -> NORMAL (2 Green LEDs)
const float WHITE_MAX  = 6.5; // 5.6 - 6.5 cm -> CAUTION +1 cm (2 White LEDs)
const float YELLOW_MAX = 7.5; // 6.6 - 7.5 cm -> WARNING +2 cm (2 Yellow LEDs)
                              // > 7.5 cm     -> ALERT! BLOCKAGE (All 8 LEDs)

unsigned long checkCount = 0;

void setAllLeds(bool state) {
  digitalWrite(LED_GREEN,  state);
  digitalWrite(LED_WHITE,  state);
  digitalWrite(LED_YELLOW, state);
  digitalWrite(LED_BLUE,   state);
}

void playBeeps(int count, int onMs, int offMs) {
  for (int i = 0; i < count; i++) {
    digitalWrite(BUZZER_PIN, HIGH);
    delay(onMs);
    digitalWrite(BUZZER_PIN, LOW);
    if (i < count - 1) delay(offMs);
  }
}

void setup() {
  Serial.begin(9600);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(LED_GREEN, OUTPUT);
  pinMode(LED_WHITE, OUTPUT);
  pinMode(LED_YELLOW, OUTPUT);
  pinMode(LED_BLUE, OUTPUT);

  setAllLeds(LOW);
  digitalWrite(BUZZER_PIN, LOW);

  delay(400);
  lcd.begin(16, 2);

  // Welcome Screen + Welcome Beep
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("   WELCOME TO   ");
  lcd.setCursor(0, 1);
  lcd.print("  DRAINWATCH!   ");

  Serial.println("================================================");
  Serial.println("   DRAINWATCH STARTED (Checking every 5 sec)    ");
  Serial.println("================================================");

  playBeeps(2, 80, 80);
  setAllLeds(HIGH);
  delay(300);
  setAllLeds(LOW);
  delay(700);
  lcd.clear();
}

// Single ultrasonic reading (cm)
float readSingleDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(5);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(20);
  digitalWrite(TRIG_PIN, LOW);

  unsigned long duration = pulseIn(ECHO_PIN, HIGH, 35000UL); // 35ms timeout
  if (duration == 0) return -1.0;

  return (duration * 0.0343) / 2.0;
}

// 5-sample median with 100ms settle delay (prevents JSN-SR04T false short echoes)
float getStableDistance() {
  float samples[5];
  int validCount = 0;

  for (int i = 0; i < 5; i++) {
    float d = readSingleDistance();
    if (d >= 5.0 && d <= 400.0) {
      samples[validCount++] = d;
    }
    delay(100); // 100ms rest so transducer stops ringing before next ping
  }

  if (validCount == 0) return -1.0;

  // Sort valid samples ascending
  for (int i = 0; i < validCount - 1; i++) {
    for (int j = i + 1; j < validCount; j++) {
      if (samples[j] < samples[i]) {
        float temp = samples[i];
        samples[i] = samples[j];
        samples[j] = temp;
      }
    }
  }

  return samples[validCount / 2]; // Return median
}

void loop() {
  unsigned long cycleStart = millis();
  checkCount++;

  float dist = getStableDistance();

  Serial.print("[Check #");
  Serial.print(checkCount);
  Serial.print("] ");

  // 1) If sensor gives no echo
  if (dist < 0) {
    lcd.setCursor(0, 0);
    lcd.print("Sensor Error!   ");
    lcd.setCursor(0, 1);
    lcd.print("Check Probe/Pin ");

    Serial.println("ERROR: No echo (Check white plug & D8/D9)");
    Serial.flush();

    setAllLeds(LOW);
    playBeeps(1, 50, 0);
  }
  else {
    // 2) Calculate live water level from base
    float waterLevel = EMPTY_DIST_CM - dist;
    if (waterLevel < 0.0) waterLevel = 0.0;
    if (waterLevel > CONTAINER_HEIGHT) waterLevel = CONTAINER_HEIGHT;

    Serial.print("Sensor Dist: ");
    Serial.print(dist, 1);
    Serial.print(" cm | Water: ");
    Serial.print(waterLevel, 1);
    Serial.print(" cm | Status: ");

    // LCD Line 1: Live water depth
    lcd.setCursor(0, 0);
    lcd.print("Level: ");
    if (waterLevel < 10.0) lcd.print(" ");
    lcd.print(waterLevel, 1);
    lcd.print(" cm  ");

    // LCD Line 2 + LEDs + Buzzer order
    lcd.setCursor(0, 1);

    if (waterLevel <= GREEN_MAX) {
      Serial.println("NORMAL (GREEN)");
      Serial.flush();
      lcd.print("Status: NORMAL  ");
      setAllLeds(LOW);
      digitalWrite(LED_GREEN, HIGH);
      playBeeps(1, 60, 0);          // 1 short beep
    }
    else if (waterLevel <= WHITE_MAX) {
      Serial.println("CAUTION +1cm (WHITE)");
      Serial.flush();
      lcd.print("CAUTION: RISING ");
      setAllLeds(LOW);
      digitalWrite(LED_WHITE, HIGH);
      playBeeps(2, 70, 70);         // 2 short beeps
    }
    else if (waterLevel <= YELLOW_MAX) {
      Serial.println("WARNING +2cm (YELLOW)");
      Serial.flush();
      lcd.print("WARNING: HIGH!  ");
      setAllLeds(LOW);
      digitalWrite(LED_YELLOW, HIGH);
      playBeeps(2, 110, 80);        // 2 medium beeps
    }
    else {
      Serial.println("ALERT! BLOCKAGE (ALL 8 LEDs)");
      Serial.flush();
      lcd.print("ALERT! BLOCKAGE ");
      setAllLeds(HIGH);
      playBeeps(3, 120, 80);        // 3 urgent beeps
    }
  }

  // Wait the remaining time so every check happens exactly every 5 seconds
  unsigned long elapsed = millis() - cycleStart;
  if (elapsed < 5000UL) {
    delay(5000UL - elapsed);
  }
}
