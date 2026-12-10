/*
  ==============================================================================
  PROJECT: Digital Logic Gates Simulator (Debounced XOR/XNOR + Live Telemetry)
  BOARD:   Arduino Uno / Nano
  LEVEL:   Beginner -> Intermediate Digital Logic Instrumentation
  ==============================================================================

  ENGINEERING HIGHLIGHTS:
  - Per-Channel 25 ms Debouncing: Prevents mechanical button contact bounce
    from causing microsecond LED flicker.
  - Event-Driven Truth-Table Telemetry: Logs the exact boolean equation
    (`XOR: A=1 ^ B=0 => Y=1 | XNOR: !(C=0 ^ D=0) => Y=1`) in Serial Monitor
    whenever any input changes state.

  WIRING GUIDE (WHERE TO JOIN EACH WIRE):
  ------------------------------------------------------------------------------
  Component Pin            -> Connect To Arduino Pin
  ------------------------------------------------------------------------------
  XOR Input Button A / B   -> Digital Pin 5 / Pin 4 <-> GND (INPUT_PULLUP)
  XNOR Input Button C / D  -> Digital Pin 2 / Pin 3 <-> GND (INPUT_PULLUP)
  XOR Output LED (+)       -> Digital Pin 6 (via 220 Ohm resistor) -> GND
  XNOR Output LED (+)      -> Digital Pin 7 (via 220 Ohm resistor) -> GND
  ------------------------------------------------------------------------------

  REQUIRED LIBRARIES:
  None (uses built-in Arduino functions only).
  ==============================================================================
*/

const uint8_t BTN_XOR_A = 5;
const uint8_t BTN_XOR_B = 4;
const uint8_t BTN_XNOR_C = 2;
const uint8_t BTN_XNOR_D = 3;
const uint8_t LED_XOR = 6;
const uint8_t LED_XNOR = 7;

const unsigned long DEBOUNCE_MS = 25UL;

struct DebouncedInput {
  uint8_t pin;
  bool lastRaw;
  bool logicState; // true = pressed (1), false = released (0)
  unsigned long changedAt;
};

DebouncedInput inA = {BTN_XOR_A, HIGH, false, 0};
DebouncedInput inB = {BTN_XOR_B, HIGH, false, 0};
DebouncedInput inC = {BTN_XNOR_C, HIGH, false, 0};
DebouncedInput inD = {BTN_XNOR_D, HIGH, false, 0};

// Returns true if the debounced logical state changed
bool updateInput(DebouncedInput &inp, unsigned long now) {
  bool raw = digitalRead(inp.pin);
  if (raw != inp.lastRaw) {
    inp.lastRaw = raw;
    inp.changedAt = now;
  }
  if (now - inp.changedAt >= DEBOUNCE_MS) {
    bool active = (raw == LOW); // INPUT_PULLUP: LOW = logic 1
    if (active != inp.logicState) {
      inp.logicState = active;
      return true;
    }
  }
  return false;
}

void logTruthState(bool xorOut, bool xnorOut) {
  Serial.print(F("XOR("));
  Serial.print(inA.logicState); Serial.print(F(","));
  Serial.print(inB.logicState); Serial.print(F(")="));
  Serial.print(xorOut);
  Serial.print(F("  |  XNOR("));
  Serial.print(inC.logicState); Serial.print(F(","));
  Serial.print(inD.logicState); Serial.print(F(")="));
  Serial.println(xnorOut);
}

void setup() {
  Serial.begin(9600);
  pinMode(BTN_XOR_A, INPUT_PULLUP);
  pinMode(BTN_XOR_B, INPUT_PULLUP);
  pinMode(BTN_XNOR_C, INPUT_PULLUP);
  pinMode(BTN_XNOR_D, INPUT_PULLUP);
  pinMode(LED_XOR, OUTPUT);
  pinMode(LED_XNOR, OUTPUT);

  Serial.println(F("[INIT] Debounced XOR & XNOR Logic Simulator Ready."));
  digitalWrite(LED_XNOR, HIGH); // 0 XNOR 0 = 1 at startup
  logTruthState(false, true);
}

void loop() {
  unsigned long now = millis();

  bool changed = updateInput(inA, now) |
                 updateInput(inB, now) |
                 updateInput(inC, now) |
                 updateInput(inD, now);

  bool xorResult = inA.logicState ^ inB.logicState;
  bool xnorResult = !(inC.logicState ^ inD.logicState);

  digitalWrite(LED_XOR, xorResult ? HIGH : LOW);
  digitalWrite(LED_XNOR, xnorResult ? HIGH : LOW);

  if (changed) {
    logTruthState(xorResult, xnorResult);
  }
}
