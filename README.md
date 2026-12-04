# Arduino Projects Hub

Welcome to **Arduino Projects Hub** — an open, beginner-to-intermediate collection of **Arduino Uno** projects, sensor interfaces, and embedded C/C++ sketches (`.ino`).

This repository is organized like a master directory where **each project lives in its own dedicated folder** with ready-to-upload code, pinout details, and component requirements so anyone can explore, build, and learn easily.

---

## How This Repository Is Organized

Every project is placed inside its own folder following the standard Arduino sketch naming rule (folder name matches the `.ino` file name):

```text
Arduino-Projects/
├── 01-IR-Sensor-Object-Detection/
│   ├── 01-IR-Sensor-Object-Detection.ino
│   └── README.md                  # Pin connections & circuit notes
├── 02-4x4-Keypad-Interface/
│   ├── 02-4x4-Keypad-Interface.ino
│   └── README.md                  # Pin connections & library info
├── 03-DrainWatch-Smart-Drainage-System/
│   ├──608cef55-a9cd-45ea-987d-ff59c301f6c5.webp
|   ├──drainwatch.ino
|   └── README.md                  # Pin connections & library info
└── README.md
```

---

## Projects Index

> **Note:** This list is continuously updated as new hardware and sensor projects are added. Click on any project folder to view its code and wiring connections.

| # | Project Name | Key Components | Required Libraries | Folder |
| :--- | :--- | :--- | :--- | :--- |
| 01 | **IR Sensor Object Detection** | Arduino Uno, IR Obstacle Sensor, LED | None (Built-in) | [`01-IR-Sensor-Object-Detection`](./01-IR-Sensor-Object-Detection) |
| 02 | **4x4 Matrix Keypad Interface** | Arduino Uno, 4x4 Membrane Keypad | `Keypad` | [`02-4x4-Keypad-Interface`](./02-4x4-Keypad-Interface) |
| 03 | **DrainWatch – Smart Drainage Blockage & Water-Level Alert System** | Arduino Uno, Ultrasonic Sensor (HC-SR04/JSN-SR04T), 16×2 LCD (4-Bit), 8 LEDs, 5V Buzzer | `LiquidCrystal` (Built-in) | [`03-DrainWatch-Smart-Drainage-System`](./03-DrainWatch-Smart-Drainage-System) |

---

## How to Use Any Project

1. **Choose a Project:** Open any project folder from the table above.
2. **Check Wiring & Libraries:** Read the pin connections and required libraries listed inside that folder (or at the top of the `.ino` file).
3. **Download the Sketch:** Download the `.ino` file (or clone this entire repository using `git clone https://github.com/dewangannitin858-create/Arduino-Projects.git`).
4. **Upload via Arduino IDE:**
   * Open the `.ino` file in **Arduino IDE**.
   * Install any required library via **Sketch > Include Library > Manage Libraries...**.
   * Select **Board: Arduino Uno** and your **COM Port**, then click **Upload**.
5. **Test Output:** Open **Serial Monitor** (usually at `9600` baud) or observe the connected hardware.

---

## Open for Learners & Makers

Feel free to use, modify, and build upon any code in this repository for your own electronics learning, college labs, or DIY prototypes.
