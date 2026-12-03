/*
  Project: 02 - 4x4 Matrix Membrane Keypad Interface
  Board: Arduino Uno
  Author: Nitin Kumar Dewangan

  Description:
  Reads key presses from an 8-pin 4x4 matrix membrane keypad and prints
  the pressed character to the Serial Monitor at 9600 baud.

  Pin Connections (Keypad pins left to right facing buttons):
  - Pin 1 (R1) -> Digital Pin 10
  - Pin 2 (R2) -> Digital Pin 11
  - Pin 3 (R3) -> Digital Pin 12
  - Pin 4 (R4) -> Digital Pin 13
  - Pin 5 (C1) -> Digital Pin 6
  - Pin 6 (C2) -> Digital Pin 7
  - Pin 7 (C3) -> Digital Pin 8
  - Pin 8 (C4) -> Digital Pin 9

  Required Library:
  - Keypad (by Mark Stanley, Alexander Brevig)
    Install via Arduino IDE: Sketch > Include Library > Manage Libraries...
*/

#include <Keypad.h>

const byte ROWS = 4; // Four rows
const byte COLS = 4; // Four columns

// Keymap matching the 4x4 membrane keypad layout
char hexaKeys[ROWS][COLS] = {
  {'1', '2', '3', 'A'},
  {'4', '5', '6', 'B'},
  {'7', '8', '9', 'C'},
  {'*', '0', '#', 'D'}
};

byte rowPins[ROWS] = {10, 11, 12, 13}; // R1, R2, R3, R4
byte colPins[COLS] = {6, 7, 8, 9};     // C1, C2, C3, C4

// Initialize Keypad instance
Keypad customKeypad = Keypad(makeKeymap(hexaKeys), rowPins, colPins, ROWS, COLS);

void setup() {
  Serial.begin(9600);
  Serial.println("4x4 Keypad Ready. Press any key...");
}

void loop() {
  char customKey = customKeypad.getKey();

  if (customKey) {
    Serial.print("Key Pressed: ");
    Serial.println(customKey);
  }
}
