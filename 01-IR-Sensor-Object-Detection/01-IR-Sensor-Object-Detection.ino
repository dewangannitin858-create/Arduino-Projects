/*
 * Project 01: IR Sensor Object Detection
 * Board     : Arduino Uno R3
 * Libraries : None (Built-in Arduino Core only)
 *
 * Pin Connections:
 *   IR Sensor VCC -> 5V
 *   IR Sensor GND -> GND
 *   IR Sensor OUT -> D2
 *   Indicator LED -> D8 (via 220 Ohm resistor, Cathode to GND)
 *   5V Buzzer (+) -> D9 (Negative to GND)
 */

// Pin Definitions
const int IR_SENSOR_PIN = 2;   // IR Sensor digital output pin
const int LED_PIN       = 8;   // External indicator LED pin
const int BUZZER_PIN    = 9;   // 5V Active Buzzer pin (optional)

// Most IR obstacle modules (FC-51 / LM393) output LOW when an object is detected.
// Set this to false if your sensor outputs HIGH on detection.
const bool ACTIVE_LOW = true;

// State tracking variables (prevents Serial Monitor spam & counts detections)
bool lastObjectState = false;
unsigned long objectCount = 0;

void setup() {
  Serial.begin(9600);

  pinMode(IR_SENSOR_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(LED_BUILTIN, OUTPUT);

  // Ensure outputs start OFF
  digitalWrite(LED_PIN, LOW);
  digitalWrite(BUZZER_PIN, LOW);
  digitalWrite(LED_BUILTIN, LOW);

  Serial.println("=========================================");
  Serial.println("  01 - IR Sensor Object Detection Ready  ");
  Serial.println("=========================================");
  Serial.println("Status: CLEAR (Waiting for object...)");
}

void loop() {
  int sensorRaw = digitalRead(IR_SENSOR_PIN);
  bool objectDetected = ACTIVE_LOW ? (sensorRaw == LOW) : (sensorRaw == HIGH);

  // Trigger outputs live
  if (objectDetected) {
    digitalWrite(LED_PIN, HIGH);
    digitalWrite(LED_BUILTIN, HIGH);
    digitalWrite(BUZZER_PIN, HIGH);
  } else {
    digitalWrite(LED_PIN, LOW);
    digitalWrite(LED_BUILTIN, LOW);
    digitalWrite(BUZZER_PIN, LOW);
  }

  // Print to Serial Monitor only when state changes (clean logs)
  if (objectDetected != lastObjectState) {
    lastObjectState = objectDetected;

    if (objectDetected) {
      objectCount++;
      Serial.print("[ALERT] Object Detected! | Total Count: ");
      Serial.println(objectCount);
    } else {
      Serial.println("[CLEAR] Path is clear.");
    }
  }

  delay(50); // Short debounce delay for stable readings
}
