/*
  ==============================================================================
  PROJECT: Wireless 433MHz RF Launcher — Receiver (CRC + Non-Blocking Abort FSM)
  BOARD:   Arduino Uno / Nano
  LEVEL:   Advanced Embedded Safety & Protocol Engineering
  ==============================================================================

  ENGINEERING HIGHLIGHTS:
  - CRC-Checked RF Packet Validation + Rolling Sequence Deduplication:
    Validates `[0xAA][SEQ][CMD][XOR_CRC]` (plus backward-compatible `"START"`),
    and ignores duplicate burst packets sharing the same sequence number.
  - 100% Non-Blocking Firing State Machine (`IDLE` / `RUNNING` / `FIRING`):
    Unlike naive `delay(5000)` relay holds that freeze the CPU, our firing
    phase uses `millis()`, meaning pressing RESET **immediately aborts firing
    and de-energizes both relays within milliseconds**!
  - Zero-Lock Safety Interlock: Refuses local or RF start when timer = 00:00.

  WIRING GUIDE (WHERE TO JOIN EACH WIRE):
  ------------------------------------------------------------------------------
  Component Pin            -> Connect To Arduino Uno/Nano Pin
  ------------------------------------------------------------------------------
  433MHz RF RX VCC / GND   -> 5V / GND
  433MHz RF RX DATA        -> Digital Pin 3
  Relay Module IN1 / IN2   -> Digital Pin 10 / 11 (Active LOW)
  Buzzer (+) / (-)         -> Digital Pin 9 / GND
  Music Trigger Module     -> Digital Pin 2 (pulses HIGH for 200ms at T-3s)
  START / DEC / INC / RST  -> Digital Pins 4 / 5 / 6 / 7 <-> GND (INPUT_PULLUP)
  16x2 I2C LCD SDA / SCL   -> Analog Pin A4 / A5 (Address 0x27)
  ------------------------------------------------------------------------------

  REQUIRED LIBRARIES:
  - Wire & SPI (built into Arduino IDE)
  - LCD_I2C (by Blackhack — from Arduino Library Manager)
  - RadioHead (included in this repository's `libraries/RadioHead/` folder)
  ==============================================================================
*/

#include <Wire.h>
#include <LCD_I2C.h>
#include <RH_ASK.h>
#include <SPI.h>

RH_ASK rf(2000, 3, -1, -1); // 2000 bps, RX = Pin 3

const uint8_t RELAY1_PIN = 10;
const uint8_t RELAY2_PIN = 11;
const uint8_t BUZZER_PIN = 9;
const uint8_t MUSIC_PIN = 2;

const uint8_t SW_RESET_PIN = 7;
const uint8_t SW_INC_PIN = 6;
const uint8_t SW_DEC_PIN = 5;
const uint8_t SW_START_PIN = 4;

const unsigned long RELAY_HOLD_MS = 5000UL;
const unsigned long TIMER_MAX_SECONDS = 3600UL;
const unsigned long DEBOUNCE_MS = 80UL;

LCD_I2C lcd(0x27, 16, 2);

enum LauncherState {
  STATE_IDLE,
  STATE_RUNNING,
  STATE_FIRING
};

LauncherState state = STATE_IDLE;
unsigned long remainingSeconds = 0;
unsigned long lastTickAt = 0;
unsigned long fireStartedAt = 0;
unsigned long musicPulseAt = 0;
bool musicPulseActive = false;

// Deduplicate burst packets from transmitter
uint8_t lastAcceptedSeq = 0;
unsigned long lastAcceptedSeqAt = 0;

// Non-blocking button tracking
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
  // Active-LOW relay board: LOW = energized, HIGH = safe OFF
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

void triggerAbortReset() {
  setRelays(false);
  digitalWrite(MUSIC_PIN, LOW);
  musicPulseActive = false;
  state = STATE_IDLE;
  remainingSeconds = 0;
  tone(BUZZER_PIN, 600, 180);
  Serial.println(F("[ABORT/RESET] Relays SAFE OFF, timer = 00:00"));
  updateLCD();
}

void toggleStartPause(unsigned long now, const __FlashStringHelper *source) {
  if (state == STATE_FIRING) return; // Only RESET aborts active firing
  if (remainingSeconds == 0) {
    Serial.print(source);
    Serial.println(F(" blocked: Zero-Lock active (00:00)"));
    tone(BUZZER_PIN, 900, 120);
    return;
  }

  if (state == STATE_IDLE) {
    state = STATE_RUNNING;
    lastTickAt = now;
    tone(BUZZER_PIN, 2000, 120);
    Serial.print(source); Serial.println(F(" -> Countdown STARTED"));
  } else if (state == STATE_RUNNING) {
    state = STATE_IDLE;
    tone(BUZZER_PIN, 800, 120);
    Serial.print(source); Serial.println(F(" -> Countdown PAUSED"));
  }
  updateLCD();
}

void handleButtons(unsigned long now) {
  if (pollButtonPress(btnReset, now)) {
    triggerAbortReset();
    return;
  }
  if (state == STATE_FIRING) return; // Lock adjustments while firing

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
    toggleStartPause(now, F("[BTN]"));
  }
}

void processRF(unsigned long now) {
  uint8_t buf[32];
  uint8_t buflen = sizeof(buf) - 1;
  if (!rf.recv(buf, &buflen)) return;

  // 1. Preferred 4-byte CRC-protected packet: [0xAA][SEQ][CMD][XOR_CRC]
  if (buflen == 4 && buf[0] == 0xAA) {
    uint8_t expectedCrc = buf[0] ^ buf[1] ^ buf[2];
    if (buf[3] != expectedCrc) {
      Serial.println(F("[RF DROP] Bad CRC checksum!"));
      return;
    }
    uint8_t seq = buf[1];
    if (seq == lastAcceptedSeq && (now - lastAcceptedSeqAt < 1500UL)) {
      return; // Ignore redundant burst copy
    }
    lastAcceptedSeq = seq;
    lastAcceptedSeqAt = now;
    if (buf[2] == 'S') {
      toggleStartPause(now, F("[RF-CRC]"));
    }
    return;
  }

  // 2. Fallback compatibility for legacy plain-text "START" packets
  buf[buflen] = '\0';
  if (strcmp((char *)buf, "START") == 0) {
    toggleStartPause(now, F("[RF-TXT]"));
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(RELAY1_PIN, OUTPUT);
  pinMode(RELAY2_PIN, OUTPUT);
  setRelays(false);

  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(MUSIC_PIN, OUTPUT);
  digitalWrite(MUSIC_PIN, LOW);

  pinMode(SW_RESET_PIN, INPUT_PULLUP);
  pinMode(SW_INC_PIN, INPUT_PULLUP);
  pinMode(SW_DEC_PIN, INPUT_PULLUP);
  pinMode(SW_START_PIN, INPUT_PULLUP);

  lcd.begin();
  lcd.backlight();
  updateLCD();

  if (!rf.init()) Serial.println(F("[ERR] RF receiver init failed!"));
  else Serial.println(F("[INIT] CRC RF Launcher Receiver Ready."));
}

void loop() {
  unsigned long now = millis();

  handleButtons(now);
  processRF(now);

  // End 200ms non-blocking music trigger pulse
  if (musicPulseActive && (now - musicPulseAt >= 200UL)) {
    musicPulseActive = false;
    digitalWrite(MUSIC_PIN, LOW);
  }

  if (state == STATE_RUNNING && (now - lastTickAt >= 1000UL)) {
    unsigned long elapsed = (now - lastTickAt) / 1000UL;
    lastTickAt += elapsed * 1000UL;
    remainingSeconds = (remainingSeconds <= elapsed) ? 0 : (remainingSeconds - elapsed);
    updateLCD();

    if (remainingSeconds > 0 && remainingSeconds <= 5) {
      tone(BUZZER_PIN, 2000, 110);
    }
    if (remainingSeconds == 3) {
      digitalWrite(MUSIC_PIN, HIGH);
      musicPulseActive = true;
      musicPulseAt = now;
      Serial.println(F("[T-3s] Music trigger pulsed!"));
    }
    if (remainingSeconds == 0) {
      state = STATE_FIRING;
      fireStartedAt = now;
      setRelays(true);
      tone(BUZZER_PIN, 1500, 1000);
      Serial.println(F("[FIRE] Relays ENERGIZED (5s hold; press RESET anytime to abort)."));
      updateLCD();
    }
  } else if (state == STATE_FIRING && (now - fireStartedAt >= RELAY_HOLD_MS)) {
    setRelays(false);
    state = STATE_IDLE;
    Serial.println(F("[DONE] Relay hold complete -> Safe OFF."));
    updateLCD();
  }
}
