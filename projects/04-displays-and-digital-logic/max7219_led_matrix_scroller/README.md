# MAX7219 8x8 LED Matrix Scrolling Text Banner

> **Difficulty:** Beginner · **Board:** Arduino Uno / Nano · **Sketch:** [`max7219_led_matrix_scroller.ino`](./max7219_led_matrix_scroller.ino)

Scrolls custom text smoothly across **6 daisy-chained 8×8 MAX7219 LED matrix modules** (48×8 total resolution) using the `MD_Parola` and `MD_MAX72XX` libraries.

---

## Wiring Guide (Where to Join Each Wire)

| MAX7219 Matrix Pin | Connect To Arduino Uno/Nano | Notes |
|---|---|---|
| `VCC` | `5V` | Use external 5V if running >4 modules at high brightness |
| `GND` | `GND` | Common ground |
| `DIN` (Data In) | `D12` | Connect to the **IN** side of Module #1 |
| `CS` (Load) | `D11` | Chip Select |
| `CLK` (Clock) | `D10` | Shift clock |

> **Chaining Tip:** Connect `DOUT` of Module #1 → `DIN` of Module #2, and so on. If you have 4 modules instead of 6, change `#define MAX_DEVICES 6` to `4`. If text appears upside-down or mirrored, change `FC16_HW` to `PAROLA_HW` or `GENERIC_HW`.

---

## Required Libraries

Install from **Arduino Library Manager**:
- **MD_Parola** (by majicDesigns)
- **MD_MAX72XX** (by majicDesigns)
- **SPI** (built into Arduino IDE)
