# Touchless Smart Ultrasonic Dustbin

> **Difficulty:** Beginner · **Board:** Arduino Uno / Nano · **Sketch:** [`smart_ultrasonic_dustbin.ino`](./smart_ultrasonic_dustbin.ino)  
> **Demo Video:** [Watch on YouTube](https://youtu.be/S3U_8gX3p_Q)

Automatically opens the dustbin lid via a servo motor whenever a hand or trash item comes within **30 cm** of the front-mounted **HC-SR04** ultrasonic sensor, holds the lid open for 3 seconds, and closes it smoothly.

![Smart Dustbin Circuit Diagram](./assets/circuit_diagram.png)

---

## Wiring Guide (Matches This Sketch)

| Component | Module / Wire Pin | Connect To Arduino Pin | Notes |
|---|---|---|---|
| **HC-SR04 Ultrasonic** | `VCC` / `GND` | `5V` / `GND` | Sensor power |
| **HC-SR04 Ultrasonic** | `TRIG` | `D9` | Trigger pulse |
| **HC-SR04 Ultrasonic** | `ECHO` | `D8` | Echo return |
| **Lid Servo Motor** | Signal (Orange) | `D3` (PWM) | `0°` = Closed, `90°` = Open |
| **Lid Servo Motor** | `VCC` (Red) / `GND` (Brown) | `5V` / `GND` | Use external 5V + common GND if servo stalls |

> **Diagram Note:** The reference image above (`circuit_diagram.png`) illustrates the physical layout using pins 5, 6, and 7, whereas this code is wired to **TRIG = D9**, **ECHO = D8**, and **Servo = D3**. Follow the table above (or change the three `const int` pin numbers at the top of `smart_ultrasonic_dustbin.ino`).

---

## Required Libraries

- **Servo** (built into the Arduino IDE).
