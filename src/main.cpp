#include <Arduino.h>
#include "BodenSensor.h"
#include <config.h>
#include <Wire.h>

void requestEvent() {
  Serial.println("recievedRequest");
  const auto val1 = static_cast<int16_t>(BodenSensor::line.progress);
  const auto val2 = static_cast<int16_t>(BodenSensor::line.rot);

  uint8_t buffer[4];

  // Wert 1 (Low Byte, High Byte) - Little Endian
  buffer[0] = val1 & 0xFF;
  buffer[1] = (val1 >> 8) & 0xFF;

  // Wert 2 (Low Byte, High Byte)
  buffer[2] = val2 & 0xFF;
  buffer[3] = (val2 >> 8) & 0xFF;

  Wire.write(buffer, 4);
}

void setup() {
  delay(400);
  Serial.begin(115200);
  Wire.begin(I2C_ADDR, SDA_PIN, SCL_PIN, 100000);
  Wire.onRequest(requestEvent);

  BodenSensor::initSensor();

  // some random blinking to show that the program is running
  digitalWrite(2, HIGH);
  delay(500);
  digitalWrite(2, LOW);
  delay(500);
  digitalWrite(2, HIGH);
}

void loop() {
  BodenSensor::updateLine();

  /*
  Serial.println(BodenSensor::line.progress);
  Serial.println(BodenSensor::line.rot);
  */

  delay(1);
}