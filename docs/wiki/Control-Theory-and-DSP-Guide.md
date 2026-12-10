# Control Theory, DSP Filtering & Embedded Architecture Guide

Every project in this repository applies real-world embedded systems & robotics engineering patterns while using standard hobby hardware:

---

## 1. Median + EMA Digital Signal Processing (DSP)

Raw ultrasonic (`HC-SR04`) and analog (`LDR`, `Rain`) sensors suffer from two kinds of noise:
- **Outlier Spikes:** A single stray ultrasonic echo returning `0` or `450 cm`.
- **High-Frequency Jitter:** Small +/- 1–2 cm fluctuations on steady targets.

Our sketches solve both in two stages:
1. **3-Sample or 5-Sample Median Filter:** Sorts consecutive pings and picks the middle value, completely deleting single-sample spikes.
2. **Exponential Moving Average (EMA):** `y[n] = alpha * x[n] + (1 - alpha) * y[n-1]` smoothly filters jitter without needing large sample arrays in Arduino Uno's 2 KB SRAM.

---

## 2. Schmitt Trigger Hysteresis & Persistence Filtering

Instead of comparing against a single threshold (which causes relay/buzzer chatter when readings hover near the boundary):
- **Hysteresis (`rain_detection_alarm`):** Turns ON below `300`, turns OFF only above `420` (120-unit deadband).
- **Time-Qualified Persistence (`automatic_ldr_street_light`, `sunrise_wake_up_alarm`):** Sensor must remain consistently dark/bright for `1.5s–3.0s` before committing a state change.

---

## 3. Non-Blocking Finite State Machines (FSMs)

Using `delay(3000)` freezes the microcontroller so buttons, safety aborts, and sensors stop working. Instead, sketches like `smart_ultrasonic_dustbin`, `automatic_railway_crossing`, `rfid_door_lock`, and `rf_receiver_launcher` use **`millis()`-driven Finite State Machines**:
- Pressing **RESET** during a 5-second relay firing cycle aborts **immediately**.
- Waving your hand while the dustbin lid is closing **instantly reverses** the servo back open.

---

## 4. Trapezoidal Slew-Rate Limiting & Deadband Compensation

In `bluetooth_rc_car_l298n`, a `100 Hz` motion loop ramps motor PWM gradually toward the target velocity (`ACCEL_STEP = 14`, `DECEL_STEP = 26` per `10 ms`) and maps non-zero speeds above `MIN_EFFECTIVE_PWM = 65` to overcome motor static friction — preventing L298N current brownouts and wheel slip.
