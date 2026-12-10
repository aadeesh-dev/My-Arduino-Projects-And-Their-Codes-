/*
  ==============================================================================
  PROJECT: Rain Detection Alarm
  BOARD:   Arduino Uno / Nano
  LEVEL:   Beginner
  ==============================================================================

  HOW IT WORKS:
  A raindrop sensor plate changes resistance when water droplets bridge its
  copper traces. In dry conditions, the analog output stays high (~900-1023).
  When rain lands on the sensor, the reading drops below the threshold (300),
  triggering an active buzzer alarm and logging alerts to the Serial Monitor.

  WIRING GUIDE (WHERE TO JOIN EACH WIRE):
  ------------------------------------------------------------------------------
  Component Pin            -> Connect To Arduino Pin
  ------------------------------------------------------------------------------
  Rain Sensor Module VCC   -> 5V
  Rain Sensor Module GND   -> GND
  Rain Sensor Module AO    -> Analog Pin A0 (Analog Output)
  Active Buzzer (+)        -> Digital Pin 9
  Active Buzzer (-)        -> GND
  ------------------------------------------------------------------------------
  Note: The rain sensor plate connects to the small comparator PCB via 2 pins
  (polarity does not matter between the plate and comparator board).

  REQUIRED LIBRARIES:
  None (uses built-in Arduino functions only).
  ==============================================================================
*/

const int rainSensorPin = A0; // Analog Pin A0 reads moisture level (0 = very wet, 1023 = dry)
const int buzzerPin = 9;      // Digital Pin 9 drives the active buzzer
const int rainThreshold = 300; // Trigger alarm when analog reading drops below 300

// Tracks whether rain is currently active so we only print status changes once
bool isRaining = false;

void setup() {
  // Configure rainSensorPin as an INPUT to read analog voltage
  pinMode(rainSensorPin, INPUT);

  // Configure buzzerPin as an OUTPUT to sound the alarm
  pinMode(buzzerPin, OUTPUT);
  digitalWrite(buzzerPin, LOW); // Ensure buzzer starts silent

  // Start Serial Monitor at 9600 baud for live sensor readings
  Serial.begin(9600);
  Serial.println(F("Rain Detection Alarm Ready."));
}

void loop() {
  // Read the raw 10-bit ADC value from the rain sensor (0 to 1023)
  int sensorValue = analogRead(rainSensorPin);

  // Print the reading so you can calibrate rainThreshold for your sensor
  Serial.print(F("Rain Sensor Value: "));
  Serial.println(sensorValue);

  // Lower values mean more water on the sensor pad
  if (sensorValue < rainThreshold) {
    if (!isRaining) {
      isRaining = true;              // Remember that it is now raining
      digitalWrite(buzzerPin, HIGH); // Turn ON the buzzer
      Serial.println(F("ALERT: Rain detected! Alarm activated."));
    }
  } else {
    if (isRaining) {
      isRaining = false;             // Remember that the sensor is dry again
      digitalWrite(buzzerPin, LOW);  // Turn OFF the buzzer
      Serial.println(F("CLEAR: Rain stopped! Alarm deactivated."));
    }
  }

  // Wait 100ms between readings for stability
  delay(100);
}
