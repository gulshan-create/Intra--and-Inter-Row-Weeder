/*
  Inter- and Intra-Row Weeder
  ------------------------------------------------------------
  Controller: ESP8266 NodeMCU (D-pin notation)
  Relay: D5
  Left limit switch: D7
  Centre limit switch: D8
  Serial distance sensor: SoftwareSerial on D1 (RX), D2 (TX)

  IMPORTANT:
  - Confirm the distance sensor's baud rate and frame format before use.
  - Connect sensor TX -> ESP8266 D1 (RX). Connect sensor RX -> D2 (TX)
    only if the sensor requires a receive connection.
  - The relay logic below is active-LOW: LOW = motor ON, HIGH = motor OFF.
  - Test with the motor power disconnected before field operation.
*/

#include <SoftwareSerial.h>

// Pin assignments (NodeMCU ESP8266)
const uint8_t relayPin = D5;
const uint8_t leftLimitSwitch = D7;
const uint8_t centerLimitSwitch = D8;

// SoftwareSerial(RX, TX)
const uint8_t sensorRxPin = D1;
const uint8_t sensorTxPin = D2;
SoftwareSerial mySerial(sensorRxPin, sensorTxPin);

float distanceCm = 0.0;

bool readDistance(float &distance) {
  // Find the 0xFF frame header.
  while (mySerial.available() > 0) {
    int header = mySerial.read();

    if (header == 0xFF) {
      // Read the remaining three bytes: high byte, low byte, checksum.
      uint8_t data[4];
      data[0] = 0xFF;

      size_t bytesRead = mySerial.readBytes(&data[1], 3);
      if (bytesRead != 3) {
        return false; // Incomplete frame
      }

      uint8_t checksum = (data[0] + data[1] + data[2]) & 0xFF;

      if (checksum == data[3]) {
        uint16_t rawDistance = (static_cast<uint16_t>(data[1]) << 8) | data[2];
        distance = rawDistance / 10.0f;
        return true;
      }
    }
  }

  return false;
}

void motorOn() {
  digitalWrite(relayPin, LOW);   // Active-LOW relay: motor ON
}

void motorOff() {
  digitalWrite(relayPin, HIGH);  // Active-LOW relay: motor OFF
}

void setup() {
  Serial.begin(115200);
  mySerial.begin(9600);

  pinMode(relayPin, OUTPUT);
  pinMode(leftLimitSwitch, INPUT_PULLUP);
  pinMode(centerLimitSwitch, INPUT_PULLUP);

  motorOff(); // Keep motor OFF at startup
}

void loop() {
  // INPUT_PULLUP means an activated/pressed switch normally reads LOW.
  int left = digitalRead(leftLimitSwitch);
  int center = digitalRead(centerLimitSwitch);

  Serial.print("Left: ");
  Serial.println(left);
  Serial.print("Center: ");
  Serial.println(center);

  float measuredDistance;
  if (readDistance(measuredDistance)) {
    distanceCm = measuredDistance;

    Serial.print("Distance: ");
    Serial.print(distanceCm);
    Serial.println(" cm");

    /*
      Control logic transcribed from the provided pages:

      Motor ON:
        1) Centre LOW, Left HIGH, distance < 30 cm
        OR
        2) Centre HIGH, Left LOW, distance > 30 cm

      Motor OFF:
        3) Centre HIGH, Left LOW, distance < 30 cm
        OR
        4) Centre LOW, Left HIGH, distance > 30 cm

      At exactly 30 cm, neither condition changes the relay state.
    */

    if ((center == LOW && left == HIGH && distanceCm < 30.0f) ||
        (center == HIGH && left == LOW && distanceCm > 30.0f)) {
      // Conditions 1 and 4 in the original program: Motor ON
      motorOn();
    }
    else if ((center == HIGH && left == LOW && distanceCm < 30.0f) ||
             (center == LOW && left == HIGH && distanceCm > 30.0f)) {
      // Conditions 2 and 3 in the original program: Motor OFF
      motorOff();
    }
  }

  delay(100);
}
