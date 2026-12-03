/*
 * Project: DrainWatch - Smart Drainage Blockage & Water-Level Alert System
 * Board:   Arduino Uno R3
 * Display: 16x2 LCD (4-bit parallel mode on A0-A5, No I2C required)
 * Sensor:  JSN-SR04T Waterproof Ultrasonic Sensor (TRIG=D9, ECHO=D10)
 * Alerts:  Green=D3, Yellow=D4, Critical(Red/Blue)=D5, Buzzer=D6
 */

#include <LiquidCrystal.h>

// LCD Pins: RS=A0, E=A1, D4=A2, D5=A3, D6=A4, D7=A5
LiquidCrystal lcd(A0, A1, A2, A3, A4, A5);

// Sensor & Output Pins
const int TRIG_PIN     = 9;
const int ECHO_PIN     = 10;
const int LED_GREEN    = 3;
const int LED_YELLOW   = 4;
const int LED_CRITICAL = 5; // Red ya Blue LED
const int BUZZER_PIN   = 6;

// --- CALIBRATION SETTINGS (Model ke hisaab se adjust karein) ---
// JSN-SR04T ka minimum blind zone ~25 cm hota hai.
// Probe ko khali bottom se ~45 cm upar mount karein taaki 20 cm water level par bhi safe gap rahe.
const float EMPTY_DIST_CM = 45.0;  // Khali drain me sensor se bottom ki doori (cm)
const float WARN_LEVEL    = 8.0;   // 8 cm se upar -> WARNING
const float CRIT_LEVEL    = 14.0;  // 14 cm se upar -> CRITICAL + BUZZER

void setup() {
  Serial.begin(9600);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(LED_GREEN, OUTPUT);
  pinMode(LED_YELLOW, OUTPUT);
  pinMode(LED_CRITICAL, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  // Startup Self-Test
  lcd.begin(16, 2);
  lcd.setCursor(0, 0);
  lcd.print("  DRAINWATCH   ");
  lcd.setCursor(0, 1);
  lcd.print(" System Ready! ");

  digitalWrite(LED_GREEN, HIGH);
  digitalWrite(LED_YELLOW, HIGH);
  digitalWrite(LED_CRITICAL, HIGH);
  digitalWrite(BUZZER_PIN, HIGH);
  delay(250);
  digitalWrite(BUZZER_PIN, LOW);
  delay(1200);

  digitalWrite(LED_GREEN, LOW);
  digitalWrite(LED_YELLOW, LOW);
  digitalWrite(LED_CRITICAL, LOW);
  lcd.clear();
}

// Single ultrasonic distance reading (cm)
float readSingleDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(5);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(15); // 15us pulse ideal for JSN-SR04T
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 30000); // 30ms timeout
  if (duration == 0) return -1.0;
  return (duration * 0.0343) / 2.0;
}

// 5-sample moving average to prevent water ripple flickering
float getFilteredDistance() {
  float sum = 0;
  int validCount = 0;

  for (int i = 0; i < 5; i++) {
    float d = readSingleDistance();
    if (d > 20.0 && d < 400.0) {
      sum += d;
      validCount++;
    }
    delay(35);
  }

  if (validCount == 0) return -1.0;
  return sum / validCount;
}

void loop() {
  float dist = getFilteredDistance();

  if (dist < 0) {
    lcd.setCursor(0, 0);
    lcd.print("Sensor Error!   ");
    lcd.setCursor(0, 1);
    lcd.print("Check Probe/Dist");
    Serial.println("ERROR: Out of range (Check sensor or >25cm gap)");

    digitalWrite(LED_GREEN, LOW);
    digitalWrite(LED_YELLOW, LOW);
    digitalWrite(LED_CRITICAL, LOW);
    digitalWrite(BUZZER_PIN, LOW);
    delay(500);
    return;
  }

  float waterDepth = EMPTY_DIST_CM - dist;
  if (waterDepth < 0) waterDepth = 0.0;

  Serial.print("Sensor Dist: ");
  Serial.print(dist, 1);
  Serial.print(" cm | Water Depth: ");
  Serial.print(waterDepth, 1);
  Serial.print(" cm | Status: ");

  // LCD Line 1: Water Depth
  lcd.setCursor(0, 0);
  lcd.print("Level: ");
  lcd.print(waterDepth, 1);
  lcd.print(" cm    ");

  // LCD Line 2 + Alert Indicators
  lcd.setCursor(0, 1);
  if (waterDepth > CRIT_LEVEL) {
    Serial.println("CRITICAL - BLOCKAGE!");
    lcd.print("CRITICAL! BLOCK ");
    digitalWrite(LED_GREEN, LOW);
    digitalWrite(LED_YELLOW, LOW);
    digitalWrite(LED_CRITICAL, HIGH);
    digitalWrite(BUZZER_PIN, HIGH);
  } 
  else if (waterDepth >= WARN_LEVEL) {
    Serial.println("WARNING - RISING");
    lcd.print("WARNING: RISING ");
    digitalWrite(LED_GREEN, LOW);
    digitalWrite(LED_YELLOW, HIGH);
    digitalWrite(LED_CRITICAL, LOW);
    digitalWrite(BUZZER_PIN, LOW);
  } 
  else {
    Serial.println("NORMAL");
    lcd.print("Status: NORMAL  ");
    digitalWrite(LED_GREEN, HIGH);
    digitalWrite(LED_YELLOW, LOW);
    digitalWrite(LED_CRITICAL, LOW);
    digitalWrite(BUZZER_PIN, LOW);
  }

  delay(250);
}
