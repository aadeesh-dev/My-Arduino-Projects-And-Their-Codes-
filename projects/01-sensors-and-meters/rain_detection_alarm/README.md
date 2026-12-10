# Rain Detection Alarm

> **Difficulty:** Beginner · **Board:** Arduino Uno / Nano · **Sketch:** [`rain_detection_alarm.ino`](./rain_detection_alarm.ino)

Monitors a raindrop sensor pad using an analog input (`A0`). When water droplets land on the sensor traces, the analog value drops below a threshold (`300`) and sounds an active buzzer alarm while printing rain status changes to the Serial Monitor.

---

## Wiring Guide (Where to Join Each Wire)

| Component | Module / Wire Pin | Connect To Arduino Pin | Notes |
|---|---|---|---|
| **Rain Sensor Module** | `VCC` | `5V` | Power supply |
| **Rain Sensor Module** | `GND` | `GND` | Ground |
| **Rain Sensor Module** | `AO` (Analog Out) | `A0` (Analog Pin 0) | Returns ~1023 dry, lower when wet |
| **Rain Sensor Plate** | 2-pin connector | Comparator PCB `2-pin` header | Either orientation works |
| **Active Buzzer** | `+` (Longer leg) | `D9` (Digital Pin 9) | Driven HIGH when rain is detected |
| **Active Buzzer** | `-` (Shorter leg) | `GND` | Ground |

---

## Components Required

- 1 × Arduino Uno (or Nano)
- 1 × Raindrop Detection Sensor Module (Plate + Comparator PCB)
- 1 × 5V Active Buzzer
- Jumper wires

## Required Libraries

- **None** — uses built-in `analogRead()` and `digitalWrite()`.

---

## Calibration Tip

Open **Tools → Serial Monitor** (`9600` baud) and place a drop of water on the sensor pad. Adjust `const int rainThreshold = 300;` inside [`rain_detection_alarm.ino`](./rain_detection_alarm.ino) to control how sensitive the alarm is.
