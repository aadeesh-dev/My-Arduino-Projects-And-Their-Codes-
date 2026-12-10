# Bluetooth RC Car (L298N + RGB Headlights + Horn + Failsafe)

> **Difficulty:** Intermediate · **Board:** Arduino Uno / Nano · **Sketch:** [`bluetooth_rc_car_l298n.ino`](./bluetooth_rc_car_l298n.ino)

A feature-packed Bluetooth RC car using an **L298N dual H-bridge motor driver** and **HC-05 Bluetooth module**. Includes 10-step PWM speed control (`0`–`9`), differential curved steering (`G`/`H`/`I`/`J`), an RGB status & headlight LED, a horn buzzer, and a **5-second failsafe auto-stop** if Bluetooth disconnects!

![Bluetooth RC Car Reference Diagram](./assets/wiring_diagram.png)

---

## Wiring Guide (Matches Updated Code)

| Component | Module / Wire Pin | Connect To Arduino Pin | Notes |
|---|---|---|---|
| **L298N Motor Driver** | `ENA` *(remove jumper)* | `D3` (PWM) | Left motor speed |
| **L298N Motor Driver** | `IN1` / `IN2` | `D4` / `D5` | Left motor direction |
| **L298N Motor Driver** | `IN3` / `IN4` | `D6` / `D7` | Right motor direction |
| **L298N Motor Driver** | `ENB` *(remove jumper)* | `D9` (PWM) | Right motor speed |
| **L298N Motor Driver** | `12V` / `GND` | Battery Pack (`7.4V–12V`) | **Always join Battery `-` to Arduino `GND`!** |
| **RGB LED (Common Cathode)** | `R` / `G` / `B` | `D10` / `D11` / `D12` (via **220 Ω**) | Red=Disconnected, Green=Idle, Yellow=Reverse, White=Headlight |
| **RGB LED** | Common `-` | `GND` | Ground |
| **Horn Buzzer** | `+` / `-` | `D13` / `GND` | Triggered by `'Y'` / `'y'` |
| **HC-05 Bluetooth** | `VCC` / `GND` | `5V` / `GND` | Power |
| **HC-05 Bluetooth** | `TX` / `RX` | `D0 (RX)` / `D1 (TX)` | Unplug before uploading code to Arduino! |

> **Diagram Note:** `assets/wiring_diagram.png` shows the initial wiring layout; the sketch was later updated to use PWM pins `3` and `9` for `ENA`/`ENB` speed control and `10/11/12/13` for RGB + horn. Follow the table above!

---

## Bluetooth Command Reference

| Key | Action | Key | Action |
|---|---|---|---|
| `F` / `B` | Forward / Backward | `L` / `R` | Spin Left / Right |
| `G` / `H` | Curve Forward-Left / Forward-Right | `I` / `J` | Curve Back-Left / Back-Right |
| `S` | Stop all motors | `0`–`9` | Set speed (`0` to `255`) |
| `X` / `x` | White Headlights ON / OFF | `Y` / `y` | Horn ON / OFF |

## Required Libraries

- **None** — uses built-in Arduino functions only.
