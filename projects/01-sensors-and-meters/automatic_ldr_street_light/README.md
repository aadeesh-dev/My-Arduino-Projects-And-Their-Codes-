# Automatic LDR Street Light

> **Difficulty:** Beginner · **Board:** Arduino Uno / Nano · **Sketch:** [`automatic_ldr_street_light.ino`](./automatic_ldr_street_light.ino)

An automatic dusk-to-dawn street light controller. An **LDR (Light Dependent Resistor)** sensor module monitors ambient brightness and turns an LED street light **ON** when it gets dark and **OFF** when daylight returns.

---

## Wiring Guide (Where to Join Each Wire)

| Component | Module / Wire Pin | Connect To Arduino Pin | Notes |
|---|---|---|---|
| **LDR Sensor Module** | `VCC` | `5V` | Powers the comparator board |
| **LDR Sensor Module** | `GND` | `GND` | Common ground |
| **LDR Sensor Module** | `DO` (Digital Out) | `D2` (Digital Pin 2) | Outputs `HIGH` in dark, `LOW` in bright light |
| **Street Light LED** | Anode (`+`, longer leg) | `D13` (via **220 Ω resistor**) | Built-in `L` LED on Uno mirrors Pin 13 |
| **Street Light LED** | Cathode (`-`, shorter leg) | `GND` | Ground return |

---

## Components Required

- 1 × Arduino Uno (or Nano)
- 1 × Digital LDR Light Sensor Module (4-pin or 3-pin with `DO`)
- 1 × LED (any color) + 1 × 220 Ω resistor
- Breadboard and jumper wires

## Required Libraries

- **None** — uses built-in Arduino functions (`pinMode`, `digitalRead`, `digitalWrite`).

---

## How to Run & Calibrate

1. Wire the LDR module and LED according to the table above.
2. Open [`automatic_ldr_street_light.ino`](./automatic_ldr_street_light.ino) in Arduino IDE and upload it.
3. Open **Tools → Serial Monitor** (`9600` baud).
4. Cover the LDR with your hand — the LED should light up (`LDR Digital Reading: 1`).
5. **Tip:** If your LED behaves backwards or triggers too early/late, turn the small blue **potentiometer screw** on the LDR module with a screwdriver until it switches at your preferred brightness.
