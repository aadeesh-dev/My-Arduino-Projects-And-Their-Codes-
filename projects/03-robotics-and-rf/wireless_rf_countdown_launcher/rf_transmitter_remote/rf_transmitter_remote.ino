/*
  ==============================================================================
  PROJECT: Wireless 433MHz RF Launcher — CRC-Protected Remote (Transmitter)
  BOARD:   Arduino Uno / Nano
  LEVEL:   Intermediate-Advanced Embedded RF Protocol
  ==============================================================================

  ENGINEERING HIGHLIGHTS:
  - Framed Checksummed RF Packet (`[0xAA][SEQ][CMD][XOR_CRC]`):
    433 MHz ASK bands pick up constant atmospheric/EMI noise. Instead of
    sending plain text, every trigger sends a 4-byte framed packet with a
    sync header (0xAA), rolling sequence ID, command code ('S'), and XOR CRC,
    transmitted 3x in a burst for high link reliability while the receiver
    deduplicates identical sequence IDs!
  - Software Button Debounce (50 ms) + 1-Second Transmit Cooldown.

  WIRING GUIDE (WHERE TO JOIN EACH WIRE):
  ------------------------------------------------------------------------------
  Component Pin            -> Connect To Arduino Pin
  ------------------------------------------------------------------------------
  433MHz RF TX VCC / GND   -> 5V / GND
  433MHz RF TX DATA        -> Digital Pin 12 (Default RadioHead TX pin)
  Trigger Pushbutton       -> Digital Pin 4 <-> GND (INPUT_PULLUP)
  Feedback Buzzer (+)/(-)  -> Digital Pin 9 / GND
  ------------------------------------------------------------------------------

  REQUIRED LIBRARIES:
  - SPI (built into Arduino IDE)
  - RadioHead (included in this repository's `libraries/RadioHead/` folder)
  ==============================================================================
*/

#include <RH_ASK.h>
#include <SPI.h>

RH_ASK rf;

#define BUTTON_PIN 4
#define BUZZER_PIN 9

const uint8_t PKT_SYNC = 0xAA;
const uint8_t CMD_START_TOGGLE = 'S';

uint8_t sequenceId = 1;
bool lastRawReading = HIGH;
bool stableButton = HIGH;
unsigned long lastDebounceAt = 0;
unsigned long lastSendAt = 0;

void sendProtectedPacket(uint8_t cmd) {
  uint8_t pkt[4];
  pkt[0] = PKT_SYNC;
  pkt[1] = sequenceId;
  pkt[2] = cmd;
  pkt[3] = pkt[0] ^ pkt[1] ^ pkt[2]; // XOR integrity checksum

  // Transmit 3 redundant copies so RF interference doesn't drop the trigger;
  // receiver deduplicates by sequenceId!
  for (uint8_t retry = 0; retry < 3; retry++) {
    rf.send(pkt, sizeof(pkt));
    rf.waitPacketSent();
    delay(20);
  }

  Serial.print(F("[RF TX] Sent packet SEQ="));
  Serial.print(sequenceId);
  Serial.println(F(" CMD=START (3x burst, CRC OK)"));

  sequenceId++;
  if (sequenceId == 0) sequenceId = 1; // Keep sequence non-zero
}

void setup() {
  Serial.begin(9600);
  if (!rf.init()) {
    Serial.println(F("[ERR] RF Transmitter init failed!"));
  }

  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(BUZZER_PIN, OUTPUT);
  Serial.println(F("[INIT] CRC-Protected 433MHz Remote Ready."));
}

void loop() {
  unsigned long now = millis();
  bool raw = digitalRead(BUTTON_PIN);

  if (raw != lastRawReading) {
    lastDebounceAt = now;
    lastRawReading = raw;
  }

  if (now - lastDebounceAt >= 50UL) {
    if (raw != stableButton) {
      stableButton = raw;
      if (stableButton == LOW && (now - lastSendAt >= 1000UL)) {
        lastSendAt = now;
        sendProtectedPacket(CMD_START_TOGGLE);
        tone(BUZZER_PIN, 1200, 140);
      }
    }
  }
}
