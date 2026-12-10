# Bluetooth RC Car (Adafruit Motor Shield v1)

> **Difficulty:** Beginner · **Board:** Arduino Uno + L293D Motor Shield v1 · **Sketch:** [`bluetooth_rc_car_adafruit_shield.ino`](./bluetooth_rc_car_adafruit_shield.ino)

A 4-wheel Bluetooth-controlled RC car built with an **Adafruit L293D Motor Driver Shield (v1)** and an **HC-05 Bluetooth module**. Supports forward, reverse, tank turns, and smooth diagonal curved steering (`I`, `J`, `K`, `M`).

---

## Wiring Guide (Where to Join Each Wire)

| Component | Pin / Terminal | Connect To | Notes |
|---|---|---|---|
| **L293D Motor Shield** | Header pins | Stack directly on Arduino Uno | Uses pins 3, 4, 5, 6, 7, 8, 11, 12 |
| **Left DC Motors (×2)** | Motor wires | Shield `M1` & `M2` terminals | Swap +/- wires if wheel spins backwards |
| **Right DC Motors (×2)** | Motor wires | Shield `M3` & `M4` terminals | Swap +/- wires if wheel spins backwards |
| **Battery Pack (7–12V)** | `+` / `-` | Shield `EXT_PWR` screw terminal | Remove `PWR` jumper if powering Uno separately |
| **HC-05 Bluetooth** | `VCC` / `GND` | `5V` / `GND` | Power |
| **HC-05 Bluetooth** | `TX` | Arduino `D0` (`RX`) | **Unplug TX/RX while uploading code!** |
| **HC-05 Bluetooth** | `RX` | Arduino `D1` (`TX`) | Recommended: 1 kΩ + 2 kΩ voltage divider |

---

## Required Libraries

- **Adafruit Motor Shield library** (v1 — provides `<AFMotor.h>`).
