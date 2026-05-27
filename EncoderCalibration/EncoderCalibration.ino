#include <Arduino.h>
#include <Wire.h>
#include <AS5600.h>

AS5600 as5600;

void setup() {
  Serial.begin(115200);
  Wire.begin();

  // Initialize encoder
  as5600.begin(4); // AS5600 direction pin (if used)
  as5600.setDirection(AS5600_CLOCK_WISE);

  if (!as5600.isConnected()){
    Serial.println("Error: AS5600 not found. Check wiring!");
    while(1);
  }

  Serial.println("--- AS5600 Vertical Calibration ---");
  Serial.println("1. Hold the pendulum perfectly upright.");
  Serial.println("2. Read the 'Raw Value' from the serial monitor.");
  Serial.println("3. Copy that value into #define VERTICAL_OFFSET in your main code.");
  delay(2000);
}

void loop() {
  // Read the raw 12-bit value (0-4095)
  int rawValue = as5600.readAngle();

  Serial.print("Current Raw Value: ");
  Serial.println(rawValue);

  delay(3000); // Slow down output for readability
}