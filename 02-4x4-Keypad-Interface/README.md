# 02 - 4x4 Matrix Membrane Keypad Interface

Interface an 8-pin **4x4 Matrix Membrane Keypad** (`0–9`, `A–D`, `*`, `#`) with an **Arduino Uno** and read real-time key presses on the Serial Monitor.

---

## Circuit & Hardware Preview

### Wiring Diagram
![Circuit Diagram](./circuit_diagram.png)

### Hardware Setup
![Hardware Setup](./hardware_setup.jpg)

---

## Components Required
* **1x** Arduino Uno
* **1x** 4x4 Matrix Membrane Keypad (8-pin)
* **8x** Male-to-Male Jumper Wires
* **1x** USB Type-B Cable

---

## Pin Connections

Hold the keypad with the buttons facing you and count the connector pins from **left to right (Pin 1 to Pin 8)**:

| Keypad Pin (Left to Right) | Keypad Function | Arduino Uno Pin |
| :--- | :--- | :--- |
| Pin 1 | **R1** (Row 1) | **D10** |
| Pin 2 | **R2** (Row 2) | **D11** |
| Pin 3 | **R3** (Row 3) | **D12** |
| Pin 4 | **R4** (Row 4) | **D13** |
| Pin 5 | **C1** (Column 1) | **D6** |
| Pin 6 | **C2** (Column 2) | **D7** |
| Pin 7 | **C3** (Column 3) | **D8** |
| Pin 8 | **C4** (Column 4) | **D9** |

---

## Required Library

Before compiling [`02-4x4-Keypad-Interface.ino`](./02-4x4-Keypad-Interface.ino), install the **Keypad** library:
1. Open **Arduino IDE**.
2. Go to **Sketch > Include Library > Manage Libraries...**.
3. Search for **`Keypad`** by **Mark Stanley, Alexander Brevig** and click **Install**.

---

## How to Run & Expected Output

1. Connect the keypad to pins **D6–D13** as shown in the table above.
2. Open [`02-4x4-Keypad-Interface.ino`](./02-4x4-Keypad-Interface.ino) in Arduino IDE.
3. Select **Board: Arduino Uno** and your **COM Port**, then click **Upload**.
4. Open **Serial Monitor** (`Ctrl + Shift + M`) and set the baud rate to **`9600`**.
5. Press any key on the keypad to see the character printed on screen:

![Serial Monitor Output](./serial_output.png)
