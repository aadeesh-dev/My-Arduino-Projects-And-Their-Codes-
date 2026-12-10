# I2C 16x2 LCD Scrolling Greeting & Custom Smiley

> **Difficulty:** Beginner · **Board:** Arduino Uno / Nano · **Sketch:** [`i2c_lcd_scrolling_greeting.ino`](./i2c_lcd_scrolling_greeting.ino)

Displays a custom-designed 5×8 pixel **smiley icon** alongside scrolling welcome text (`"ATL Welcomes You"`) on a 16×2 I2C LCD screen using `F()` Flash-string macros.

---

## Wiring Guide (Where to Join Each Wire)

| 16×2 I2C LCD Pin | Connect To Arduino Uno/Nano | Notes |
|---|---|---|
| `VCC` | `5V` | Power |
| `GND` | `GND` | Ground |
| `SDA` | `A4` | Hardware I2C Data |
| `SCL` | `A5` | Hardware I2C Clock |

---

## Required Libraries

- **LCD_I2C** (by Blackhack) — install from Arduino Library Manager.
