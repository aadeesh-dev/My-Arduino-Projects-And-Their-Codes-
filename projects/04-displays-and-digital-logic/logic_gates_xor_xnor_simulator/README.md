# Interactive Digital Logic Gates Simulator (XOR & XNOR)

> **Difficulty:** Beginner · **Board:** Arduino Uno / Nano · **Sketch:** [`logic_gates_xor_xnor_simulator.ino`](./logic_gates_xor_xnor_simulator.ino)

Demonstrates boolean **XOR** (`A ^ B`) and **XNOR** (`!(C ^ D)`) digital logic gates physically using 4 pushbuttons as binary inputs (`0`/`1`) and 2 LEDs as live outputs.

### Truth Tables

| Input A | Input B | XOR Output (`D6`) | XNOR Output (`D7`) |
|---|---|---|---|
| `0` (Released) | `0` (Released) | **OFF (`0`)** | **ON (`1`)** |
| `0` (Released) | `1` (Pressed) | **ON (`1`)** | **OFF (`0`)** |
| `1` (Pressed) | `0` (Released) | **ON (`1`)** | **OFF (`0`)** |
| `1` (Pressed) | `1` (Pressed) | **OFF (`0`)** | **ON (`1`)** |

---

## Wiring Guide (Where to Join Each Wire)

| Component | Pin | Connect To Arduino Pin | Notes |
|---|---|---|---|
| **XOR Button A** | Pin 1 / Pin 2 | `D5` / `GND` | Uses internal `INPUT_PULLUP` |
| **XOR Button B** | Pin 1 / Pin 2 | `D4` / `GND` | Uses internal `INPUT_PULLUP` |
| **XNOR Button C** | Pin 1 / Pin 2 | `D2` / `GND` | Uses internal `INPUT_PULLUP` |
| **XNOR Button D** | Pin 1 / Pin 2 | `D3` / `GND` | Uses internal `INPUT_PULLUP` |
| **XOR Output LED** | `+` / `-` | `D6` (via **220 Ω**) / `GND` | Lights when A ≠ B |
| **XNOR Output LED** | `+` / `-` | `D7` (via **220 Ω**) / `GND` | Lights when C == D |

## Required Libraries

- **None** — uses built-in Arduino functions only.
