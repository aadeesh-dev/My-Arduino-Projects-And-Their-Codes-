# Touchless Automatic Handwash Dispenser

> **Difficulty:** Beginner · **Board:** Arduino Uno / Nano · **Sketch:** [`automatic_handwash_dispenser.ino`](./automatic_handwash_dispenser.ino)

A contactless hygiene dispenser: when you place your hands beneath the nozzle, an **HC-SR04** ultrasonic sensor detects the hand and activates a **5V relay module** that powers a mini DC water/sanitizer pump automatically.

---

## Wiring Guide (Where to Join Each Wire)

| Component | Module / Wire Pin | Connect To | Notes |
|---|---|---|---|
| **HC-SR04 Ultrasonic** | `VCC` | Arduino `5V` | Sensor power |
| **HC-SR04 Ultrasonic** | `GND` | Arduino `GND` | Common ground |
| **HC-SR04 Ultrasonic** | `TRIG` | Arduino `D9` | Trigger pulse |
| **HC-SR04 Ultrasonic** | `ECHO` | Arduino `D8` | Echo return |
| **1-Channel Relay** | `VCC` | Arduino `5V` | Relay coil power |
| **1-Channel Relay** | `GND` | Arduino `GND` | Common ground |
| **1-Channel Relay** | `IN` | Arduino `D10` | Turns pump ON/OFF |
| **DC Submersible Pump** | Pump `+` wire | Relay `NO` (Normally Open) | Switched positive |
| **External Battery/5V-12V** | Battery `+` | Relay `COM` (Common) | Separate power for motor! |
| **External Battery/5V-12V** | Battery `-` | Pump `-` wire | Completes pump circuit |

> **Safety Tip:** Never connect a DC pump directly to an Arduino digital pin or the Arduino `5V` pin — motors draw high current spikes that can damage or reset your board. Always switch the pump through a relay or MOSFET with its own power supply.

---

## Required Libraries

- **None** — uses built-in Arduino functions only.
