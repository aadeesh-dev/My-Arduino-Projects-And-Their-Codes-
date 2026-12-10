# Smart Blind Stick (Assistive Obstacle Detector)

> **Difficulty:** Beginner · **Board:** Arduino Uno / Nano  
> **Main Sketch (v2):** [`smart_blind_stick.ino`](./smart_blind_stick.ino) · **Basic Sketch (v1):** [`smart_blind_stick_basic.ino`](./smart_blind_stick_basic/smart_blind_stick_basic.ino)

An assistive smart walking stick that helps visually impaired users detect obstacles ahead using an **HC-SR04** ultrasonic sensor.

- **v2 (Recommended — [`smart_blind_stick.ino`](./smart_blind_stick.ino)):** Triggers an audio **buzzer**, silent **vibration motor** haptic feedback, and **Green/Red status LEDs** whenever an obstacle is within `50 cm`.
- **v1 (Minimal — [`smart_blind_stick_basic.ino`](./smart_blind_stick_basic/smart_blind_stick_basic.ino)):** Lightweight version with only the HC-SR04 sensor and a buzzer (`< 100 cm`).

---

## Wiring Guide (v2 — Full Version)

| Component | Module / Wire Pin | Connect To Arduino Pin | Notes |
|---|---|---|---|
| **HC-SR04 Ultrasonic** | `VCC` / `GND` | `5V` / `GND` | Sensor power |
| **HC-SR04 Ultrasonic** | `TRIG` | `D9` | Trigger pulse |
| **HC-SR04 Ultrasonic** | `ECHO` | `D10` | Echo return |
| **Active Buzzer** | `+` / `-` | `D11` / `GND` | Audio obstacle alert (use `D8` for v1) |
| **Green LED (Safe)** | `+` / `-` | `D12` (via **220 Ω**) / `GND` | Lit when path is clear (`> 50 cm`) |
| **Red LED (Danger)** | `+` / `-` | `D13` (via **220 Ω**) / `GND` | Lit when obstacle `<= 50 cm` |
| **Coin Vibration Motor** | `+` / `-` | `D7` / `GND` | Haptic feedback (use NPN transistor for heavy motors) |

---

## Required Libraries

- **None** — uses built-in Arduino functions only.
