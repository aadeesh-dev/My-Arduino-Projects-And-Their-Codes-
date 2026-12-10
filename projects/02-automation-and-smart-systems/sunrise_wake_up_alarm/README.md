# Automatic Sunrise Wake-Up Alarm

> **Difficulty:** Intermediate · **Board:** Arduino Uno / Nano · **Sketch:** [`sunrise_wake_up_alarm.ino`](./sunrise_wake_up_alarm.ino)

Wakes you up naturally at sunrise using an **LDR light sensor** and non-blocking `millis()` buzzer beeps:
1. **Sunrise Trigger:** When morning brightness drops the LDR reading below `100`, the buzzer beeps every 500 ms.
2. **Dismiss & Daily Lockout:** Pressing the pushbutton stops the alarm immediately and locks it out for the rest of the day so it won't keep ringing.
3. **Nighttime Auto-Reset:** Once the room gets dark again (`> 700`), the lockout clears automatically so the alarm is armed for the next morning!

---

## Wiring Guide (Where to Join Each Wire)

| Component | Wire / Pin | Connect To Arduino Pin | Notes |
|---|---|---|---|
| **LDR (Bare Photoresistor)** | Leg 1 | `5V` | Voltage divider top |
| **LDR (Bare Photoresistor)** | Leg 2 | `A0` **and** 10 kΩ resistor leg 1 | Junction goes to `A0` |
| **10 kΩ Resistor** | Leg 2 | `GND` | Pull-down leg of voltage divider |
| **Active Buzzer** | `+` / `-` | `D10` / `GND` | Beeps every 500 ms |
| **Dismiss Pushbutton** | Pin 1 / Pin 2 | `D2` / `GND` | Uses internal `INPUT_PULLUP` (no resistor needed) |

---

## Required Libraries

- **None** — uses built-in Arduino functions (`analogRead`, `millis`, `INPUT_PULLUP`).
