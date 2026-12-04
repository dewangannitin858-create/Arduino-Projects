# 03 - DrainWatch: Smart Drainage Blockage & Water-Level Alert System (3-Level)

An **Arduino Uno** based real-time water-level and drainage blockage monitoring prototype featuring a **3-Level visual and audio alert system**, a **16×2 LCD display**, and a **3-sample median noise filter** tailored for waterproof ultrasonic sensors (`JSN-SR04T` / `HC-SR04`).

---

## Features & Improvements

* **3-Level Progressive Alert System:** Clear visual LED grouping paired with distinct buzzer patterns for Normal, Warning, and High Alert stages.
* **3-Sample Median Filtering:** Takes 3 distance readings with an `80 ms` echo-settle delay between pings to eliminate false ringing echoes common in waterproof ultrasonic transducers.
* **Non-Blocking High Alert Alarm:** Uses `millis()` timing so all LEDs and the buzzer flash rapidly (`180 ms` interval) during critical blockage without freezing sensor checks.
* **Startup Hardware Self-Test:** Displays a welcome banner on the LCD, flashes all 4 LED groups, and triggers a short test beep on boot.
* **Live Diagnostics:** Outputs real-time water depth on the 16×2 LCD and detailed check logs over the Serial Monitor (`9600` baud).

---

## Components Required

* **1x** Arduino Uno R3
* **1x** Ultrasonic Distance Sensor (`JSN-SR04T` Waterproof or `HC-SR04`)
* **1x** 16×2 Alphanumeric LCD Display (4-bit parallel mode)
* **1x** 10kΩ Potentiometer (for LCD contrast)
* **1x** 5V Active Buzzer
* **4x** LED Color Groups / Pairs (Green, White, Yellow, Blue)
* **4x** `220Ω` Current-Limiting Resistors
* Breadboard & Jumper Wires

---

## Pin Connections

| Component | Pin / Label | Arduino Uno Pin | Notes |
| :--- | :--- | :--- | :--- |
| **16×2 LCD** | `RS` | **D2** | Register Select |
| **16×2 LCD** | `E` | **D3** | Enable |
| **16×2 LCD** | `D4` | **D4** | Data Bit 4 |
| **16×2 LCD** | `D5` | **D5** | Data Bit 5 |
| **16×2 LCD** | `D6` | **D6** | Data Bit 6 |
| **16×2 LCD** | `D7` | **D7** | Data Bit 7 |
| **Ultrasonic Sensor** | `TRIG` | **D8** | `15 µs` trigger pulse |
| **Ultrasonic Sensor** | `ECHO` | **D9** | Echo return input |
| **5V Active Buzzer** | `+` (Signal) | **D10** | `-` connected to `GND` |
| **Green LEDs** | Anode (`+`) | **D11** | Level 1 (Normal) via `220Ω` resistor |
| **White LEDs** | Anode (`+`) | **D12** | Level 1 (Normal) via `220Ω` resistor |
| **Yellow LEDs** | Anode (`+`) | **A2** | Level 2 (Warning) via `220Ω` resistor |
| **Blue LEDs** | Anode (`+`) | **A3** | Level 3 (High Alert) via `220Ω` resistor |

> **Power & Ground:** Connect LCD `VSS`, `RW`, and `K` along with all LED cathodes (`-`), Buzzer (`-`), and Sensor `GND` to Arduino **GND**. Connect LCD `VDD`, `A` (with resistor), and Sensor `VCC` to Arduino **5V**.

---

## 3-Level Alert Thresholds & Behavior

Water depth is calculated using `waterLevel = EMPTY_DIST_CM - correctedDist` (default empty sensor height = `27.0 cm`):

| Alert Level | Water Depth Range | LCD Status | LED Behavior | Buzzer Behavior |
| :--- | :--- | :--- | :--- | :--- |
| **Level 1: NORMAL** | `0.0 cm – 5.0 cm` | `Status: NORMAL` | **Green + White** ON (Steady) | OFF (Silent) |
| **Level 2: WARNING** | `5.1 cm – 6.7 cm` | `Status: WARNING!` | **Yellow** ON (Steady) | Short `90 ms` beep every check |
| **Level 3: HIGH ALERT** | `> 6.7 cm` | `!! HIGH ALERT !!` | **Blue + ALL LEDs** blinking (`180 ms`) | Continuous pulsed alarm beep |
| **Sensor Error** | Invalid / Out of range | `Sensor Error!` | All LEDs OFF | OFF |

---

## Customization Constants (In Code)

You can tune the system directly at the top of the `.ino` file without changing the core logic:

* `EMPTY_DIST_CM` (`27.0`): Distance in cm from the ultrasonic sensor face to the dry drain base.
* `CALIBRATION_OFFSET` (`0.0`): Fine-tuning offset (`+` or `-` cm) to match physical ruler measurements.
* `NORMAL_MAX` (`5.0`) & `WARNING_MAX` (`6.7`): Water depth thresholds (in cm) for Level 1 and Level 2.
* `CHECK_INTERVAL` (`2000`): Sampling interval in milliseconds (`2000 ms` = 2 seconds).
* `BLINK_INTERVAL` (`180`): Flash speed in milliseconds during Level 3 High Alert.
* `BEEP_ON_WARNING` (`true`): Set to `false` to keep Level 2 Warning silent.

---

## Required Library & How to Run

1. **Library:** Uses Arduino's built-in **`LiquidCrystal.h`** library (no external library installation required).
2. Wire all components according to the pin table above.
3. Open the `.ino` sketch in **Arduino IDE**, select **Board: Arduino Uno** and your **COM Port**, and click **Upload**.
4. Open **Serial Monitor** at **`9600` baud** to view live distance and alert logs:
   ```text
   === DrainWatch 3-Level System Started ===
   [Check #1] Dist: 24.2 cm | Water: 2.8 cm | LEVEL 1: NORMAL (Green + White ON)
   [Check #2] Dist: 21.1 cm | Water: 5.9 cm | LEVEL 2: WARNING (Yellow ON)
   [Check #3] Dist: 19.5 cm | Water: 7.5 cm | LEVEL 3: HIGH ALERT (Blue + ALL BLINKING)
   ```
