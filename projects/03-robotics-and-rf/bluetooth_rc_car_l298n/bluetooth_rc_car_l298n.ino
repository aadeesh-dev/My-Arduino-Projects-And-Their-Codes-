/*
  ==============================================================================
  PROJECT: Bluetooth RC Car (100Hz Slew-Rate Ramp + Deadband + Failsafe L298N)
  BOARD:   Arduino Uno / Nano
  LEVEL:   Advanced Robotics Motion Control (L298N Differential Drive)
  ==============================================================================

  ENGINEERING HIGHLIGHTS:
  - 100 Hz Slew-Rate Limiter (Trapezoidal Acceleration/Deceleration Ramp):
    Instead of snapping PWM from 0 -> 255 in 1 microsecond (which causes brownout
    resets and wheel slip), `currentLeftPwm` and `currentRightPwm` ramp smoothly
    every 10 ms toward their target velocities (faster deceleration for crisp stops).
  - Motor Deadband Compensation: DC motors don't overcome static friction below
    ~65 PWM. Non-zero target commands map smoothly into [65 .. 255].
  - Watchdog Link-Loss Failsafe: If no Bluetooth command arrives within 2.0 s,
    motors ramp down to a full stop and RGB pulses Red.
  - Independent Headlights & Non-Blocking RGB Telemetry:
      * Disconnected: Breathing Red pulse
      * Connected Idle: Solid Green (or White if Headlights ON)
      * Reversing: Flashing Amber/Yellow warning

  WIRING GUIDE (WHERE TO JOIN EACH WIRE):
  ------------------------------------------------------------------------------
  Component Pin            -> Connect To Arduino Pin
  ------------------------------------------------------------------------------
  L298N ENA (Remove jumper)-> Digital Pin 3 (PWM - Left motor speed)
  L298N IN1 / IN2          -> Digital Pin 4 / Digital Pin 5
  L298N IN3 / IN4          -> Digital Pin 6 / Digital Pin 7
  L298N ENB (Remove jumper)-> Digital Pin 9 (PWM - Right motor speed)
  L298N 12V / GND          -> Battery Pack (7.4V-12V) + Common GND to Arduino
  RGB LED R / G / B        -> D10 / D11 / D12 (each via 220 Ohm resistor) -> GND
  Horn Buzzer (+) / (-)    -> Digital Pin 13 / GND
  HC-05 VCC / GND          -> 5V / GND
  HC-05 TX / RX            -> Digital Pin 0 (RX) / Digital Pin 1 (TX)
  ------------------------------------------------------------------------------

  REQUIRED LIBRARIES:
  None (uses built-in Arduino functions only).
  ==============================================================================
*/

#define ENA 3
#define IN1 4
#define IN2 5
#define ENB 9
#define IN3 6
#define IN4 7

#define BUZ_PIN 13
#define R_PIN 10
#define G_PIN 11
#define B_PIN 12

// Kinematics & control loop parameters
const unsigned long CONTROL_PERIOD_MS = 10UL;   // 100 Hz motion update rate
const unsigned long FAILSAFE_TIMEOUT_MS = 2000UL; // Auto-stop if BT silent > 2s
const int ACCEL_STEP = 14;                        // Max PWM increase per 10ms tick
const int DECEL_STEP = 26;                        // Faster braking ramp per 10ms tick
const int MIN_EFFECTIVE_PWM = 65;                 // Static friction deadband compensation

// Motion state (signed -255..+255 where negative = reverse)
int maxSpeed = 255;
int targetLeftPwm = 0;
int targetRightPwm = 0;
int currentLeftPwm = 0;
int currentRightPwm = 0;

bool btConnected = false;
bool headlightsOn = false;
bool hornOn = false;
unsigned long lastCmdTime = 0;
unsigned long lastControlTick = 0;

void setRGB(uint8_t r, uint8_t g, uint8_t b) {
  analogWrite(R_PIN, r);
  analogWrite(G_PIN, g);
  digitalWrite(B_PIN, (b > 127) ? HIGH : LOW); // Pin 12 is non-PWM on Uno
}

// Compensate motor deadband so low speeds still turn the wheels smoothly
int mapDeadband(int signedSpeed) {
  if (signedSpeed == 0) return 0;
  int mag = abs(signedSpeed);
  int scaled = map(constrain(mag, 1, 255), 1, 255, MIN_EFFECTIVE_PWM, 255);
  return (signedSpeed > 0) ? scaled : -scaled;
}

void setDifferentialTarget(int leftCmd, int rightCmd) {
  targetLeftPwm = mapDeadband(leftCmd);
  targetRightPwm = mapDeadband(rightCmd);
}

// Move `current` toward `target` bounded by asymmetric accel/decel slew rates
int slewStep(int current, int target) {
  if (current == target) return current;
  // Determine whether magnitude is decreasing / reversing (use brisker decel step)
  bool braking = (abs(target) < abs(current)) || ((current > 0 && target < 0) || (current < 0 && target > 0));
  int step = braking ? DECEL_STEP : ACCEL_STEP;

  if (current < target) return min(target, current + step);
  return max(target, current - step);
}

// Push signed (-255..255) PWM commands to the L298N H-bridge pins
void applyMotors(int leftPwm, int rightPwm) {
  if (leftPwm > 0) {
    analogWrite(ENA, leftPwm);
    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);
  } else if (leftPwm < 0) {
    analogWrite(ENA, -leftPwm);
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, HIGH);
  } else {
    analogWrite(ENA, 0);
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, LOW);
  }

  if (rightPwm > 0) {
    analogWrite(ENB, rightPwm);
    digitalWrite(IN3, HIGH);
    digitalWrite(IN4, LOW);
  } else if (rightPwm < 0) {
    analogWrite(ENB, -rightPwm);
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, HIGH);
  } else {
    analogWrite(ENB, 0);
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, LOW);
  }
}

void handleCommand(char cmd) {
  switch (cmd) {
    case 'F': setDifferentialTarget(maxSpeed, maxSpeed); break;
    case 'B': setDifferentialTarget(-maxSpeed, -maxSpeed); break;
    case 'L': setDifferentialTarget(-maxSpeed, maxSpeed); break;
    case 'R': setDifferentialTarget(maxSpeed, -maxSpeed); break;
    case 'G': setDifferentialTarget(maxSpeed / 4, maxSpeed); break;
    case 'H': setDifferentialTarget(maxSpeed, maxSpeed / 4); break;
    case 'I': setDifferentialTarget(-maxSpeed / 4, -maxSpeed); break;
    case 'J': setDifferentialTarget(-maxSpeed, -maxSpeed / 4); break;
    case 'S':
    case 'T': setDifferentialTarget(0, 0); break;

    case 'Y': hornOn = true; digitalWrite(BUZ_PIN, HIGH); break;
    case 'y': hornOn = false; digitalWrite(BUZ_PIN, LOW); break;

    case 'X': headlightsOn = true; break;
    case 'x': headlightsOn = false; break;

    case '0': maxSpeed = 0;   break;
    case '1': maxSpeed = 28;  break;
    case '2': maxSpeed = 56;  break;
    case '3': maxSpeed = 85;  break;
    case '4': maxSpeed = 113; break;
    case '5': maxSpeed = 141; break;
    case '6': maxSpeed = 170; break;
    case '7': maxSpeed = 198; break;
    case '8': maxSpeed = 226; break;
    case '9': maxSpeed = 255; break;
  }
}

void updateStatusLED(unsigned long now) {
  if (!btConnected) {
    // Disconnected: smooth 1 Hz breathing Red pulse
    int phase = (int)((now % 1000UL) * 255UL / 500UL);
    uint8_t level = (phase <= 255) ? phase : (510 - phase);
    setRGB(level, 0, 0);
  } else if (targetLeftPwm < 0 || targetRightPwm < 0) {
    // Reversing hazard strobe (Amber/Yellow)
    bool flash = ((now / 200UL) % 2) == 0;
    setRGB(flash ? 255 : 0, flash ? 180 : 0, 0);
  } else if (headlightsOn) {
    setRGB(255, 255, 255); // White Headlights ON
  } else if (targetLeftPwm == 0 && targetRightPwm == 0) {
    setRGB(0, 200, 0); // Connected & Idle -> Green
  } else {
    setRGB(0, 80, 0);  // Driving forward -> Dim Green telemetry
  }
}

void setup() {
  Serial.begin(9600);
  pinMode(IN1, OUTPUT); pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT); pinMode(IN4, OUTPUT);
  pinMode(ENA, OUTPUT); pinMode(ENB, OUTPUT);
  pinMode(BUZ_PIN, OUTPUT);
  pinMode(R_PIN, OUTPUT); pinMode(G_PIN, OUTPUT); pinMode(B_PIN, OUTPUT);

  applyMotors(0, 0);
  setRGB(255, 0, 0);
}

void loop() {
  unsigned long now = millis();

  // 1. Drain any pending Bluetooth command bytes
  while (Serial.available() > 0) {
    btConnected = true;
    lastCmdTime = now;
    char cmd = Serial.read();
    handleCommand(cmd);
  }

  // 2. Link-loss failsafe watchdog
  if (btConnected && (now - lastCmdTime > FAILSAFE_TIMEOUT_MS)) {
    btConnected = false;
    setDifferentialTarget(0, 0);
    digitalWrite(BUZ_PIN, LOW);
  }

  // 3. Deterministic 100 Hz Slew-Rate Motion Control Loop
  if (now - lastControlTick >= CONTROL_PERIOD_MS) {
    lastControlTick = now;
    currentLeftPwm = slewStep(currentLeftPwm, targetLeftPwm);
    currentRightPwm = slewStep(currentRightPwm, targetRightPwm);
    applyMotors(currentLeftPwm, currentRightPwm);
    updateStatusLED(now);
  }
}
