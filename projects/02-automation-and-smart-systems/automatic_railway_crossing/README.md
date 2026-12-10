# Automatic Railway Crossing Gate Controller

> **Difficulty:** Beginner · **Board:** Arduino Uno / Nano · **Sketch:** [`automatic_railway_crossing.ino`](./automatic_railway_crossing.ino)

Automates dual railway barrier gates using two **IR obstacle sensors** placed before and after the level crossing. When an approaching train triggers the entry sensor, both servo gates lower to `0°`; once the train clears the exit sensor, the gates raise back to `90°`.

---

## Wiring Guide (Where to Join Each Wire)

| Component | Module / Wire Pin | Connect To Arduino Pin | Notes |
|---|---|---|---|
| **Entry IR Sensor** | `VCC` | `5V` | Power |
| **Entry IR Sensor** | `GND` | `GND` | Ground |
| **Entry IR Sensor** | `OUT` | `D8` (Digital Pin 8) | Outputs `LOW` when train arrives |
| **Exit IR Sensor** | `VCC` | `5V` | Power |
| **Exit IR Sensor** | `GND` | `GND` | Ground |
| **Exit IR Sensor** | `OUT` | `D9` (Digital Pin 9) | Outputs `LOW` when train leaves |
| **Left Gate Servo** | Signal (Orange/Yellow) | `D7` (Digital Pin 7) | PWM servo control |
| **Left Gate Servo** | `VCC` (Red) / `GND` (Brown) | `5V` / `GND` | Use external 5V if servos jitter |
| **Right Gate Servo** | Signal (Orange/Yellow) | `D6` (Digital Pin 6) | PWM servo control |
| **Right Gate Servo** | `VCC` (Red) / `GND` (Brown) | `5V` / `GND` | Share GND with Arduino |

---

## Required Libraries

- **Servo** (built into the Arduino IDE).
