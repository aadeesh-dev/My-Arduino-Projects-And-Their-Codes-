/*
  ==============================================================================
  PROJECT: Wireless Countdown Launcher — Interrupt RF Receiver (Non-Blocking FSM)
  BOARD:   Arduino Uno / Nano
  LEVEL:   Intermediate-Advanced Interrupt & Safety State Machine
  ==============================================================================

  ENGINEERING HIGHLIGHTS:
  - Hardware External Interrupt (`INT1` on Pin 3) with ISR Glitch Rejector
    (ignores contact/RF bounce faster than 500 ms inside the handler).
  - 100% Non-Blocking Firing Phase: Pressing RESET immediately aborts relay
    firing at any moment.

  WIRING GUIDE (WHERE TO JOIN EACH WIRE):
  ------------------------------------------------------------------------------
  Component Pin            -> Connect To Arduino Uno/Nano Pin
  ------------------------------------------------------------------------------
  RF Receiver Digital Out  -> Digital Pin 3 (Hardware External Interrupt INT1)
  RF Receiver VCC / GND    -> 5V / GND
  Relay Module IN1 / IN2   -> Digital Pin 10 / 11 (Active LOW)
  Buzzer (+) / (-)         -> Digital Pin 9 / GND
  START / DEC / INC / RST  -> Digital Pins 4 / 5 / 6 / 7 <-> GND (INPUT_PULLUP)
  16x2 I2C LCD SDA / SCL   -> Analog Pin A4 / A5 (Address 0x27)
  ------------------------------------------------------------------------------

  REQUIRED LIBRARIES:
  - Wire (built into Arduino IDE)
  - LCD_I2C (by Blackhack — from Arduino Library Manager)
  ==============================================================================
*/

#include <Wire.h>
#include <LCD_I2C.h>

const uint8_t RELAY1_PIN = 10;
const uint8_t RELAY2_PIN = 11;
const uint8_t BUZZER_PIN = 9;
const uint8_t RF_PIN = 3;

const uint8_t SW_RESET_PIN = 7;
const uint8_t SW_INC_PIN = 6;
const uint8_t SW_DEC_PIN = 5;
const uint8_t SW_START_PIN = 4;

const unsigned long RELAY_HOLD_MS = 5000UL;
const unsigned long TIMER_MAX_SECONDS = 3600UL;
const unsigned long DEBOUNCE_MS = 80UL;

LCD_I2C lcd(0x27, 16, 2);

enum LauncherState { STATE_IDLE, STATE_RUNNING, STATE_FIRING };
LauncherState state = STATE_IDLE;

volatile bool rfStartRequest = false;
volatile unsigned long lastIsrAt = 0;

unsigned long remainingSeconds = 0;
unsigned long lastTickAt = 0;
unsigned long fireStartedAt = 0;

struct DebouncedBtn {
  uint8_t pin;
  bool lastRaw;
  bool stable;
  unsigned long changedAt;
};

DebouncedBtn btnReset = {SW_RESET_PIN, HIGH, HIGH, 0};
DebouncedBtn btnInc   = {SW_INC_PIN,   HIGH, HIGH, 0};
DebouncedBtn btnDec   = {SW_DEC_PIN,   HIGH, HIGH, 0};
DebouncedBtn btnStart = {SW_START_PIN, HIGH, HIGH, 0};

// ISR with 500ms glitch-rejection guard
void rfPulseISR() {
  unsigned long now = millis();
  if (now - lastIsrAt >= 500UL) {
    lastIsrAt = now;
    rfStartRequest = true;
  }
}

bool pollButtonPress(DebouncedBtn &b, unsigned long now) {
  bool raw = digitalRead(b.pin);
  if (raw != b.lastRaw) {
    b.changedAt = now;
    b.lastRaw = raw;
  }
  if (now - b.changedAt >= DEBOUNCE_MS) {
    if (raw != b.stable) {
      b.stable = raw;
      if (b.stable == LOW) return true;
    }
  }
  return false;
}

void setRelays(bool active) {
  digitalWrite(RELAY1_PIN, active ? LOW : HIGH);
  digitalWrite(RELAY2_PIN, active ? LOW : HIGH);
}

void updateLCD() {
  lcd.setCursor(0, 0);
  lcd.print(F("Timer: "));
  unsigned int mins = remainingSeconds / 60;
  unsigned int secs = remainingSeconds % 60;
  char buf[6];
  sprintf(buf, "%02u:%02u", mins, secs);
  lcd.print(buf);
  lcd.print(F("    "));

  lcd.setCursor(0, 1);
  if (state == STATE_FIRING)         lcd.print(F("STATUS: FIRE!    "));
  else if (state == STATE_RUNNING)   lcd.print(F("STATUS: RUNNING  "));
  else if (remainingSeconds == 0)    lcd.print(F("STATUS: ZERO-LOCK"));
  else                               lcd.print(F("STATUS: ARMED    "));
}

void toggleStartPause(unsigned long now) {
  if (state == STATE_FIRING) return;
  if (remainingSeconds == 0) {
    tone(BUZZER_PIN, 900, 120);
    return;
  }
  if (state == STATE_IDLE) {
    state = STATE_RUNNING;
    lastTickAt = now;
    tone(BUZZER_PIN, 2000, 120);
  } else {
    state = STATE_IDLE;
    tone(BUZZER_PIN, 800, 120);
  }
  updateLCD();
}

void setup() {
  Serial.begin(115200);
  pinMode(RELAY1_PIN, OUTPUT);
  pinMode(RELAY2_PIN, OUTPUT);
  setRelays(false);
  pinMode(BUZZER_PIN, OUTPUT);

  pinMode(SW_RESET_PIN, INPUT_PULLUP);
  pinMode(SW_INC_PIN, INPUT_PULLUP);
  pinMode(SW_DEC_PIN, INPUT_PULLUP);
  pinMode(SW_START_PIN, INPUT_PULLUP);

  pinMode(RF_PIN, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(RF_PIN), rfPulseISR, FALLING);

  lcd.begin();
  lcd.backlight();
  updateLCD();
  Serial.println(F("[INIT] Interrupt RF Launcher Ready."));
}

void loop() {
  unsigned long now = millis();

  if (pollButtonPress(btnReset, now)) {
    setRelays(false);
    state = STATE_IDLE;
    remainingSeconds = 0;
    tone(BUZZER_PIN, 600, 180);
    updateLCD();
    return;
  }

  if (state != STATE_FIRING) {
    if (pollButtonPress(btnInc, now)) {
      remainingSeconds += (remainingSeconds < 60) ? 5 : 30;
      if (remainingSeconds > TIMER_MAX_SECONDS) remainingSeconds = TIMER_MAX_SECONDS;
      updateLCD();
    }
    if (pollButtonPress(btnDec, now)) {
      unsigned long step = (remainingSeconds <= 60) ? 5 : 30;
      remainingSeconds = (remainingSeconds <= step) ? 0 : (remainingSeconds - step);
      updateLCD();
    }
    if (pollButtonPress(btnStart, now)) {
      toggleStartPause(now);
    }
  }

  if (rfStartRequest) {
    rfStartRequest = false;
    toggleStartPause(now);
  }

  if (state == STATE_RUNNING && (now - lastTickAt >= 1000UL)) {
    unsigned long elapsed = (now - lastTickAt) / 1000UL;
    lastTickAt += elapsed * 1000UL;
    remainingSeconds = (remainingSeconds <= elapsed) ? 0 : (remainingSeconds - elapsed);
    updateLCD();

    if (remainingSeconds > 0 && remainingSeconds <= 5) tone(BUZZER_PIN, 2000, 110);
    if (remainingSeconds == 0) {
      state = STATE_FIRING;
      fireStartedAt = now;
      setRelays(true);
      tone(BUZZER_PIN, 1500, 1000);
      updateLCD();
    }
  } else if (state == STATE_FIRING && (now - fireStartedAt >= RELAY_HOLD_MS)) {
    setRelays(false);
    state = STATE_IDLE;
    updateLCD();
  }
}
