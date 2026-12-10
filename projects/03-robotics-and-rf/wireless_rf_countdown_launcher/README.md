# Wireless 433MHz RF Countdown Launcher (Dual-Relay Controller)

> **Difficulty:** Intermediate-Advanced · **Board:** 2 × Arduino Uno / Nano  
> **Sketches:**
> - **Remote Transmitter:** [`rf_transmitter_remote.ino`](./rf_transmitter_remote/rf_transmitter_remote.ino)
> - **Receiver (RadioHead ASK — Recommended):** [`rf_receiver_launcher.ino`](./rf_receiver_launcher/rf_receiver_launcher.ino)
> - **Receiver (Simple Interrupt Pin Variant):** [`rf_receiver_launcher_interrupt.ino`](./rf_receiver_launcher_interrupt/rf_receiver_launcher_interrupt.ino)

A two-unit wireless 433 MHz RF countdown timer and dual-relay controller with a **16×2 I2C LCD**, **4 local pushbuttons**, **Zero-Lock safety** (won't fire if timer is `00:00`), **countdown warning beeps**, a **T-3s music module trigger**, and **5-second dual relay activation**.

> **Safety Warning:** Always bench-test with LEDs or a multimeter first with igniters/high-current loads disconnected!

---

## Wiring Guide — Unit 1: Handheld RF Transmitter

| Component | Pin | Connect To Arduino Pin | Notes |
|---|---|---|---|
| **433MHz RF Transmitter** | `VCC` / `GND` | `5V` / `GND` | Solder a 17.3 cm wire to `ANT` for range |
| **433MHz RF Transmitter** | `DATA` | `D12` | Default RadioHead `RH_ASK` TX pin |
| **Trigger Pushbutton** | Pin 1 / Pin 2 | `D4` / `GND` | Uses `INPUT_PULLUP` |
| **Feedback Buzzer** | `+` / `-` | `D9` / `GND` | Beeps when `"START"` is sent |

---

## Wiring Guide — Unit 2: Countdown Receiver & Relay Base

| Component | Pin | Connect To Arduino Pin | Notes |
|---|---|---|---|
| **433MHz RF Receiver** | `VCC` / `GND` | `5V` / `GND` | Solder a 17.3 cm antenna wire |
| **433MHz RF Receiver** | `DATA` | `D3` | Configured as `rxPin = 3` (or `INT1` in interrupt variant) |
| **2-Channel Relay** | `IN1` / `IN2` | `D10` / `D11` | **Active LOW** (`LOW` = energized for 5s) |
| **2-Channel Relay** | `VCC` / `GND` | `5V` / `GND` | External 5V recommended if using heavy relays |
| **Buzzer** | `+` / `-` | `D9` / `GND` | Countdown & confirmation tones |
| **Music Trigger** | Trigger Input | `D2` | Pulses `HIGH` for 200ms at `T-3s` *(RadioHead sketch)* |
| **START / PAUSE Button** | Pin 1 / Pin 2 | `D4` / `GND` | `INPUT_PULLUP` |
| **DEC (-) Button** | Pin 1 / Pin 2 | `D5` / `GND` | `INPUT_PULLUP` |
| **INC (+) Button** | Pin 1 / Pin 2 | `D6` / `GND` | `INPUT_PULLUP` |
| **RESET Button** | Pin 1 / Pin 2 | `D7` / `GND` | `INPUT_PULLUP` |
| **16×2 I2C LCD** | `VCC` / `GND` | `5V` / `GND` | Address `0x27` |
| **16×2 I2C LCD** | `SDA` / `SCL` | `A4` / `A5` | Hardware I2C bus |

---

## Required Libraries

- **Wire** & **SPI** (built into Arduino IDE)
- **LCD_I2C** (by Blackhack — Library Manager)
- **RadioHead** — included in this repository at [`libraries/RadioHead/`](../../../libraries/RadioHead/)
