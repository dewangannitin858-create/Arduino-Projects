# DrainWatch – Smart Drainage Blockage & Water-Level Alert System

![Arduino Uno](https://img.shields.io/badge/Board-Arduino%20Uno%20R3-00979D?style=flat&logo=arduino)
![Sensor](https://img.shields.io/badge/Sensor-JSN--SR04T%20Ultrasonic-blue?style=flat)
![Display](https://img.shields.io/badge/Display-16x2%20LCD%20(4--Bit)-green?style=flat)
![Status](https://img.shields.io/badge/Status-Working%20Prototype-brightgreen?style=flat)

An Arduino Uno-based non-contact smart drainage monitoring system that measures water depth every **5 seconds**, displays live readings on a **16×2 LCD (4-bit parallel mode)**, and triggers **4-stage visual (8 LEDs)** and **audible (5V buzzer)** alerts before urban drain overflow occurs.

![DrainWatch System Architecture Diagram](./drainwatch-diagram.png)

---

## Project Overview

Urban drains frequently get clogged with silt and plastic debris, causing sudden street waterlogging during heavy discharge or rainfall. **DrainWatch** tracks rising water depth inside a miniature drainage channel and provides progressive early warnings across four alert zones.

### Physical Prototype Dimensions
- **Sensor Mounting Height:** `27.0 cm` from container base
- **Drainage Container Height:** `13.0 cm`
- **PVC Outlet Pipe Height:** `4.0 cm` above base (20mm PVC pipe with manual ball valve to simulate blockages)

---

## Key Features

- **5-Second Auto-Check Loop:** Continuously samples water depth every 5 seconds with numbered Serial Monitor logs (`[Check #1]`, `[Check #2]`, ...) at `9600 baud`.
- **Non-Contact Ultrasonic Sensing:** Uses a waterproof **JSN-SR04T** ultrasonic probe (also compatible with **HC-SR04**) to avoid water corrosion.
- **Median Echo Filter:** Takes 5 ultrasonic readings with a `100 ms` settle gap between pings and computes the median to suppress ripples and transducer ringing.
- **4-Stage Progressive Alerts:** Controls **8 color-coded LEDs** in 4 pairs (Green, White, Yellow, Blue) plus distinct **5-second rhythmic buzzer responses** for every stage.
- **Zero Extra Libraries:** Uses the built-in `LiquidCrystal.h` library in 4-bit mode (no I2C backpack required).
- **Boot Self-Test:** Displays a welcome message, plays a startup beep, and flashes all 8 LEDs on power-up.

---

## Water-Level Formula & 4-Stage Alert Thresholds

```text
Distance (cm)    = (Echo Duration × 0.0343) / 2
Water Level (cm) = 27.0 - Median Distance (cm)
```

| Stage | Water Level (from Base) | Active LEDs (8 Total) | Buzzer (Every 5s) | 16×2 LCD Line 2 |
| :--- | :--- | :--- | :--- | :--- |
| **Stage 1 – Normal** | `0.0 – 5.5 cm` | 2 Green ON | 1 short beep | `Status: NORMAL` |
| **Stage 2 – Caution (+1 cm)** | `5.6 – 6.5 cm` | 2 White ON | 2 short beeps | `CAUTION: RISING` |
| **Stage 3 – Warning (+2 cm)** | `6.6 – 7.5 cm` | 2 Yellow ON | 2 medium beeps | `WARNING: HIGH!` |
| **Stage 4 – Critical (+3 cm)** | `> 7.5 cm` (up to `13.0 cm`) | **All 8 LEDs ON** (incl. 2 Blue) | **3 urgent beeps** | `ALERT! BLOCKAGE` |

---

## Hardware & Software Requirements

### Hardware
| S.No. | Component | Specification | Qty |
| :---: | :--- | :--- | :---: |
| 1 | Microcontroller | Arduino Uno R3 (ATmega328P, 5V) | 1 |
| 2 | Ultrasonic Sensor | JSN-SR04T Waterproof (or HC-SR04) | 1 |
| 3 | Display | 16×2 Alphanumeric LCD (JHD 162A, 4-Bit Mode) | 1 |
| 4 | Visual Indicators | 5mm LEDs (2 Green, 2 White, 2 Yellow, 2 Blue) | 8 |
| 5 | Audio Actuator | 5V Active Buzzer | 1 |
| 6 | Resistors | 220 Ω (8 for LEDs, 1 for LCD Backlight, 1 for Contrast) | 10 |
| 7 | Prototyping | 400-Point Breadboard & Jumper Wires (M–M, M–F) | 1 Set |
| 8 | Drainage Model | 13 cm Transparent Container, 20mm PVC Pipe + Ball Valve, Stand | 1 Set |

### Software
- **Arduino IDE** (v1.8.x / v2.x)
- Built-in **`LiquidCrystal.h`** library

---

## Circuit Pinout (Clean Layout)

> **Power Rails:** Connect Arduino `5V` to the breadboard Red (`+`) rail and Arduino `GND` to the Blue (`-`) rail.

### 16×2 LCD (4-Bit Parallel Mode)
| LCD Pin | Name | Connection |
| :--- | :--- | :--- |
| Pin 1 | `VSS` | Breadboard `GND` |
| Pin 2 | `VDD` | Breadboard `5V` (direct) |
| Pin 3 | `V0` (Contrast) | `220 Ω` resistor → `GND` *(or direct `GND` if faint)* |
| Pin 4 | `RS` | Arduino **`D2`** |
| Pin 5 | `RW` | Breadboard `GND` |
| Pin 6 | `E` | Arduino **`D3`** |
| Pins 7–10 | `D0 – D3` | *Not Connected* |
| Pin 11 | `D4` | Arduino **`D4`** |
| Pin 12 | `D5` | Arduino **`D5`** |
| Pin 13 | `D6` | Arduino **`D6`** |
| Pin 14 | `D7` | Arduino **`D7`** |
| Pin 15 | `LED+` | `220 Ω` resistor → Breadboard `5V` |
| Pin 16 | `LED-` | Breadboard `GND` |

### Ultrasonic Sensor, Buzzer & 8 LEDs (4 Pairs)
| Component | Pin / Wiring | Arduino Pin |
| :--- | :--- | :--- |
| Ultrasonic Sensor | `VCC` / `GND` | Breadboard `5V` / `GND` |
| Ultrasonic Sensor | `TRIG` / `ECHO` | **`D8`** / **`D9`** |
| 5V Active Buzzer | Red (`+`) / Black (`-`) | **`D10`** / `GND` |
| Green LED Pair (2 pcs) | Each `+` via `220 Ω` to shared pin; `-` to `GND` | **`D11`** |
| White LED Pair (2 pcs) | Each `+` via `220 Ω` to shared pin; `-` to `GND` | **`D12`** |
| Yellow LED Pair (2 pcs) | Each `+` via `220 Ω` to shared pin; `-` to `GND` | **`A2`** |
| Blue LED Pair (2 pcs) | Each `+` via `220 Ω` to shared pin; `-` to `GND` | **`A3`** |

---

## Repository Structure

```text
03-DrainWatch-Smart-Drainage-System/
├── README.md                 # Project documentation
├── drainwatch.ino            # Final 5-second auto-check Arduino sketch
└── drainwatch-diagram.png    # System architecture & wiring diagram
```

---

## How to Run

1. Wire the components as shown in the **Circuit Pinout** tables above.
2. Open `drainwatch.ino` in the **Arduino IDE**.
3. Select **Tools → Board → Arduino Uno** and your active **COM Port**, then click **Upload**.
4. Open **Tools → Serial Monitor** at **`9600 baud`** to view live readings every 5 seconds.

> **JSN-SR04T Blind-Zone Note:** The waterproof JSN-SR04T sensor has a physical minimum range of ~20–22 cm. For full-container accuracy up to `13 cm` depth without blind-zone clamping, mount the probe at `35 cm` above the base and update `EMPTY_DIST_CM = 35.0;` in `drainwatch.ino`.

---

## Future Scope

- Migrate to **ESP32** for Wi-Fi/IoT cloud dashboards and mobile/SMS flood alerts.
- Add a **5V relay module** to automatically trigger a backup drainage pump at Stage 4.
- Power the unit with a **solar panel + Li-ion battery** inside an IP65 waterproof enclosure for street deployment.
