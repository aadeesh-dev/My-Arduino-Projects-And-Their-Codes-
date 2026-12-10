/*
  ==============================================================================
  PROJECT: Smart RFID Door Lock (EEPROM Persistence + Brute-Force Lockout FSM)
  BOARD:   Arduino Uno / Nano
  LEVEL:   Intermediate -> Advanced Embedded Security Architecture
  ==============================================================================

  ENGINEERING HIGHLIGHTS:
  - EEPROM Persistent Key Database: Authorized 4-byte RFID UIDs survive power
    loss! Seeds your 2 default cards on first boot, and supports live Serial
    commands: `LIST`, `ADD <uid>`, `CLEAR` (reset to defaults).
  - 3-Strike Brute-Force Lockout FSM: 3 consecutive unknown card taps trigger a
    15-second security lockout with non-blocking Red LED warning strobe.
  - Smooth Servo Deadbolt Easing + Non-Blocking Auto-Relock (5 seconds).

  WIRING GUIDE (WHERE TO JOIN EACH WIRE):
  ------------------------------------------------------------------------------
  Component Pin            -> Connect To Arduino Uno/Nano Pin
  ------------------------------------------------------------------------------
  RC522 3.3V               -> 3.3V  (IMPORTANT: Never wire RC522 to 5V!)
  RC522 GND                -> GND
  RC522 RST                -> Digital Pin 9
  RC522 SDA (SS)           -> Digital Pin 10
  RC522 MOSI               -> Digital Pin 11
  RC522 MISO               -> Digital Pin 12
  RC522 SCK                -> Digital Pin 13
  Servo Signal (Orange)    -> Digital Pin 3
  Servo VCC / GND          -> 5V / GND
  Red LED (+)              -> Digital Pin 5 (via 220 Ohm resistor) -> GND
  Green LED (+)            -> Digital Pin 6 (via 220 Ohm resistor) -> GND
  ------------------------------------------------------------------------------

  REQUIRED LIBRARIES:
  - SPI, Servo, EEPROM (built into Arduino IDE)
  - RFID (included in this repository's `libraries/RFID/` folder)
  ==============================================================================
*/

#include <SPI.h>
#include <RFID.h>
#include <Servo.h>
#include <EEPROM.h>

RFID rfid(10, 9); // SDA/SS = Pin 10, RST = Pin 9
unsigned char str[MAX_LEN];

Servo lockServo;
const int LOCK_POS = 0;
const int UNLOCK_POS = 100;
const uint8_t SERVO_PIN = 3;
const uint8_t RED_LED_PIN = 5;
const uint8_t GREEN_LED_PIN = 6;

// Security timing constants
const unsigned long UNLOCK_DURATION_MS = 5000UL;
const unsigned long LOCKOUT_DURATION_MS = 15000UL;
const unsigned long CARD_COOLDOWN_MS = 1200UL;
const uint8_t MAX_FAILED_ATTEMPTS = 3;

// EEPROM layout: [MAGIC=0xA5][COUNT][UID_0 (16 chars)]...[UID_7 (16 chars)]
const uint8_t EEPROM_MAGIC = 0xA5;
const uint8_t MAX_CARDS = 8;
const uint8_t UID_SLOT_SIZE = 16;

enum LockState {
  STATE_LOCKED,
  STATE_UNLOCKED,
  STATE_SECURITY_LOCKOUT
};

LockState lockState = STATE_LOCKED;
uint8_t failedAttempts = 0;
unsigned long stateTimerAt = 0;
unsigned long lastCardScanAt = 0;
unsigned long lastLedToggleAt = 0;
bool lockoutLedState = false;

int currentServoAngle = LOCK_POS;
int targetServoAngle = LOCK_POS;
unsigned long lastServoStepAt = 0;

// Write a card UID string into EEPROM slot `idx`
void saveCardSlot(uint8_t idx, const String &uid) {
  int baseAddr = 2 + (idx * UID_SLOT_SIZE);
  for (uint8_t i = 0; i < UID_SLOT_SIZE; i++) {
    char c = (i < uid.length()) ? uid[i] : '\0';
    EEPROM.update(baseAddr + i, (uint8_t)c);
  }
}

// Read a card UID string from EEPROM slot `idx`
String loadCardSlot(uint8_t idx) {
  int baseAddr = 2 + (idx * UID_SLOT_SIZE);
  String uid = "";
  for (uint8_t i = 0; i < UID_SLOT_SIZE; i++) {
    char c = (char)EEPROM.read(baseAddr + i);
    if (c == '\0') break;
    uid += c;
  }
  return uid;
}

uint8_t getCardCount() {
  uint8_t count = EEPROM.read(1);
  return (count <= MAX_CARDS) ? count : 0;
}

void seedDefaultCards() {
  EEPROM.update(0, EEPROM_MAGIC);
  EEPROM.update(1, 2);
  saveCardSlot(0, "15922114122");
  saveCardSlot(1, "439125403");
}

void initDatabase() {
  if (EEPROM.read(0) != EEPROM_MAGIC || getCardCount() == 0) {
    seedDefaultCards();
    Serial.println(F("[EEPROM] Seeded default authorized UIDs."));
  }
}

bool isCardAuthorized(const String &uid) {
  uint8_t count = getCardCount();
  for (uint8_t i = 0; i < count; i++) {
    if (loadCardSlot(i) == uid) return true;
  }
  return false;
}

bool enrollCard(const String &uid) {
  if (uid.length() == 0 || uid.length() >= UID_SLOT_SIZE) return false;
  if (isCardAuthorized(uid)) return true;
  uint8_t count = getCardCount();
  if (count >= MAX_CARDS) return false;
  saveCardSlot(count, uid);
  EEPROM.update(1, count + 1);
  return true;
}

void printAuthorizedCards() {
  uint8_t count = getCardCount();
  Serial.print(F("[DB] Authorized cards ("));
  Serial.print(count);
  Serial.println(F("):"));
  for (uint8_t i = 0; i < count; i++) {
    Serial.print(F("  #")); Serial.print(i + 1); Serial.print(F(": "));
    Serial.println(loadCardSlot(i));
  }
}

void updateServoSmooth(unsigned long now) {
  if (currentServoAngle == targetServoAngle) return;
  if (now - lastServoStepAt < 10UL) return;
  lastServoStepAt = now;
  currentServoAngle += (currentServoAngle < targetServoAngle) ? 1 : -1;
  lockServo.write(currentServoAngle);
}

void handleSerialCommands() {
  if (!Serial.available()) return;
  String cmd = Serial.readStringUntil('\n');
  cmd.trim();
  if (cmd == "LIST") {
    printAuthorizedCards();
  } else if (cmd.startsWith("ADD ")) {
    String uid = cmd.substring(4);
    uid.trim();
    Serial.println(enrollCard(uid) ? F("[DB] Card enrolled!") : F("[DB] Enroll failed (full or invalid)."));
  } else if (cmd == "RESET") {
    seedDefaultCards();
    Serial.println(F("[DB] Reset EEPROM to default cards."));
  }
}

void setup() {
  Serial.begin(9600);
  SPI.begin();
  rfid.init();
  initDatabase();

  pinMode(RED_LED_PIN, OUTPUT);
  pinMode(GREEN_LED_PIN, OUTPUT);
  digitalWrite(RED_LED_PIN, LOW);
  digitalWrite(GREEN_LED_PIN, LOW);

  lockServo.attach(SERVO_PIN);
  lockServo.write(LOCK_POS);

  Serial.println(F("[INIT] Security-Grade RFID Lock Ready."));
  Serial.println(F("Serial Admin Commands: LIST | ADD <card_id> | RESET"));
  printAuthorizedCards();
}

void loop() {
  unsigned long now = millis();
  handleSerialCommands();
  updateServoSmooth(now);

  // State timeouts & LED status feedback
  if (lockState == STATE_UNLOCKED && (now - stateTimerAt >= UNLOCK_DURATION_MS)) {
    targetServoAngle = LOCK_POS;
    lockState = STATE_LOCKED;
    digitalWrite(GREEN_LED_PIN, LOW);
    Serial.println(F("[AUTO-LOCK] 5s elapsed -> Door LOCKED."));
  } else if (lockState == STATE_SECURITY_LOCKOUT) {
    if (now - lastLedToggleAt >= 150UL) {
      lastLedToggleAt = now;
      lockoutLedState = !lockoutLedState;
      digitalWrite(RED_LED_PIN, lockoutLedState ? HIGH : LOW);
    }
    if (now - stateTimerAt >= LOCKOUT_DURATION_MS) {
      lockState = STATE_LOCKED;
      failedAttempts = 0;
      digitalWrite(RED_LED_PIN, LOW);
      Serial.println(F("[SECURITY] Lockout expired -> System re-armed."));
    }
    return; // Ignore RFID scans during active lockout
  }

  // Poll RC522 RFID reader with tap cooldown
  if ((now - lastCardScanAt >= CARD_COOLDOWN_MS) && rfid.findCard(PICC_REQIDL, str) == MI_OK) {
    if (rfid.anticoll(str) == MI_OK) {
      lastCardScanAt = now;
      String cardId = "";
      for (int i = 0; i < 4; i++) {
        cardId += (0x0F & (str[i] >> 4));
        cardId += (0x0F & str[i]);
      }

      Serial.print(F("[SCAN] Card UID: "));
      Serial.println(cardId);

      if (isCardAuthorized(cardId)) {
        failedAttempts = 0;
        lockState = STATE_UNLOCKED;
        stateTimerAt = now;
        targetServoAngle = UNLOCK_POS;
        digitalWrite(RED_LED_PIN, LOW);
        digitalWrite(GREEN_LED_PIN, HIGH);
        Serial.println(F("[ACCESS GRANTED] Unlocking for 5 seconds."));
      } else {
        failedAttempts++;
        Serial.print(F("[ACCESS DENIED] Attempt "));
        Serial.print(failedAttempts);
        Serial.print('/');
        Serial.println(MAX_FAILED_ATTEMPTS);

        digitalWrite(RED_LED_PIN, HIGH);
        delay(200);
        digitalWrite(RED_LED_PIN, LOW);

        if (failedAttempts >= MAX_FAILED_ATTEMPTS) {
          lockState = STATE_SECURITY_LOCKOUT;
          stateTimerAt = now;
          Serial.println(F("[LOCKOUT] Too many failed taps! Locked for 15 seconds."));
        }
      }
    }
    rfid.selectTag(str);
  }
  rfid.halt();
}
