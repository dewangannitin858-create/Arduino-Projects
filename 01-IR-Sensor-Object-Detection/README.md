# 01 — IR Sensor Object Detection

A beginner-friendly **Arduino Uno** project that uses an **IR (Infrared) Obstacle Avoidance Sensor** to detect nearby objects in real time, trigger visual (LED) and audible (5V Buzzer) alerts, and log live object counts over the Serial Monitor.

---

## Connection Diagram

![IR Sensor Object Detection Connection Diagram](./ir-sensor-diagram.png)

---

## Components Required

| S.No. | Component | Specification | Qty |
| :---: | :--- | :--- | :---: |
| 1 | Microcontroller | Arduino Uno R3 (with USB cable) | 1 |
| 2 | Sensor | IR Obstacle Avoidance Sensor Module (3-pin, LM393 / FC-51) | 1 |
| 3 | Indicator LED | 5mm Red LED *(optional — mirrors onboard D13 LED)* | 1 |
| 4 | Resistor | 220 Ω (current-limiting resistor for LED) | 1 |
| 5 | Buzzer | 5V Active Buzzer *(optional)* | 1 |
| 6 | Prototyping | Breadboard & Jumper Wires (M–M, M–F) | 1 Set |

**Required Libraries:** `None` (Uses built-in Arduino Core functions only).

---

## Pin Connections

| Component | Component Pin | Arduino Uno Pin | Description |
| :--- | :--- | :---: | :--- |
| **IR Sensor Module** | `VCC` | `5V` | 5V DC power supply |
| **IR Sensor Module** | `GND` | `GND` | Ground |
| **IR Sensor Module** | `OUT` | `D2` | Digital signal output |
| **5mm Indicator LED** | Anode (`+`) via `220 Ω` | `D8` | Turns ON when object is detected |
| **5mm Indicator LED** | Cathode (`-`) | `GND` | Ground |
| **5V Active Buzzer** | Positive (`+`) | `D9` | Sounds alert when object is detected |
| **5V Active Buzzer** | Negative (`-`) | `GND` | Ground |

---

## How It Works

1. The IR sensor module emits infrared light through its **IR Transmitter LED** (clear/white LED).
2. When an object enters the detection range (typically **2 cm – 30 cm**), the IR rays reflect back onto the **IR Receiver Photodiode** (black LED).
3. The onboard **LM393 comparator** pulls the `OUT` pin **LOW** (active-low logic) and illuminates the module's obstacle indicator LED.
4. Arduino Uno reads `D2` continuously:
   - **Object Detected (`LOW`):** Turns ON the external LED (`D8`), onboard LED (`D13`), and 5V Buzzer (`D9`), increments the detection counter, and prints `[ALERT]` to the Serial Monitor.
   - **No Object (`HIGH`):** Turns OFF all alerts and logs `[CLEAR]`.

---

## Sensitivity Calibration Tip

- Turn the **blue potentiometer (trim pot)** on the IR sensor module with a small screwdriver to adjust detection distance:
  - **Clockwise:** Increases detection range.
  - **Counter-clockwise:** Decreases detection range (useful if it triggers falsely from ambient light).
- Avoid pointing the sensor directly at bright sunlight, as sunlight contains strong infrared radiation.

---

## How to Upload & Run

1. Wire the components as shown in the **Connection Diagram** and **Pin Connections** table.
2. Open [`01-IR-Sensor-Object-Detection.ino`](./01-IR-Sensor-Object-Detection.ino) in **Arduino IDE**.
3. Go to **Tools → Board → Arduino Uno** and select your active **COM Port**.
4. Click **Upload (`→`)**.
5. Open **Tools → Serial Monitor** and set the baud rate to **`9600`**.
6. Move your hand or an object in front of the IR sensor to test the LED, buzzer, and live counter.

### Sample Serial Monitor Output

```text
=========================================
  01 - IR Sensor Object Detection Ready  
=========================================
Status: CLEAR (Waiting for object...)
[ALERT] Object Detected! | Total Count: 1
[CLEAR] Path is clear.
[ALERT] Object Detected! | Total Count: 2
[CLEAR] Path is clear.
```
