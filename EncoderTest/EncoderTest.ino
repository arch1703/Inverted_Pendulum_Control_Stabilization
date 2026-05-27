#include <Wire.h>
#include <AS5600.h>

AS5600 as5600;

void setup() {
  Serial.begin(115200);
  Wire.begin();          // Mega uses pins 20/21 automatically

  as5600.begin(4);
  as5600.setDirection(AS5600_CLOCK_WISE);

  if (!as5600.isConnected()) {
    Serial.println("AS5600 NOT detected");
    while (1);
  }

  Serial.println("AS5600 connected");
}

void loop() {
  int raw = as5600.readAngle();
  Serial.println(raw);
  delay(50);
}
