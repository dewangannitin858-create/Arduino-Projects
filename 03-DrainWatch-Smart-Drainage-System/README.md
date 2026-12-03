# DrainWatch – Smart Drainage Blockage & Water-Level Alert System

> **Assembly & Circuit Diagram:** Complete hardware setup aur wiring diagram dekhne ke liye is folder me maujood [`drainage project.webp`](./drainage%20project.webp) file par click karein.

## Overview
**DrainWatch** is an Arduino Uno-based smart drainage monitoring prototype that continuously measures water levels in a drainage channel using a waterproof ultrasonic sensor, detects abnormal water rise caused by blockages, and triggers real-time LCD, LED, and buzzer alerts.

---

## Components Required
- **Arduino Uno R3** (with USB Type-A to Type-B cable)
- **JSN-SR04T Waterproof Ultrasonic Sensor** (probe + control module)
- **16×2 LCD Display (JHD 162A)** — wired in 4-bit parallel mode (no I2C module required)
- **5V Active Buzzer**
- **3× 5mm LEDs** (Green, Yellow, Red/Blue)
- **220Ω Resistors** (for LEDs, LCD backlight, and contrast control)
- **Breadboard & Jumper Wires** (Male-to-Male & Male-to-Female)
- **Prototype Channel:** Transparent container (22–25 cm height), 20mm PVC pipe + ball valve, and sunboard stand

---

## Pin Configuration

### 1. Sensor, LEDs & Buzzer
| Component | Pin | Arduino Uno Pin |
| :--- | :--- | :--- |
| **JSN-SR04T Sensor** | VCC / GND | `5V` / `GND` |
| **JSN-SR04T Sensor** | TRIG / ECHO | `D9` / `D10` |
| **Green LED** (+ 220Ω) | Anode (+) / Cathode (-) | `D3` / `GND` |
| **Yellow LED** (+ 220Ω) | Anode (+) / Cathode (-) | `D4` / `GND` |
| **Critical LED (Red/Blue)** (+ 220Ω) | Anode (+) / Cathode (-) | `D5` / `GND` |
| **5V Active Buzzer** | Red (+) / Black (-) | `D6` / `GND` |

### 2. 16×2 LCD Display (4-Bit Parallel Mode — No I2C)
| LCD Pin | Name | Connection |
| :--- | :--- | :--- |
| Pin 1 | VSS | `GND` |
| Pin 2 | VDD | `5V` |
| Pin 3 | V0 (Contrast) | 2× 220Ω resistors in series → `GND` |
| Pin 4 | RS | `A0` |
| Pin 5 | RW | `GND` |
| Pin 6 | E | `A1` |
| Pin 7–10 | D0–D3 | *Not Connected* |
| Pin 11 | D4 | `A2` |
| Pin 12 | D5 | `A3` |
| Pin 13 | D6 | `A4` |
| Pin 14 | D7 | `A5` |
| Pin 15 | LED+ (A) | 1× 220Ω resistor → `5V` |
| Pin 16 | LED- (K) | `GND` |

---

## Working Principle & Alert Thresholds
The waterproof ultrasonic probe measures distance to the water surface and computes depth relative to the empty channel bottom:

```text
Distance    = (Pulse Duration × 0.0343) / 2
Water Depth = EMPTY_DIST_CM - Measured Distance
