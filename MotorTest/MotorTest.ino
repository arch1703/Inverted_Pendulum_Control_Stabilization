#include <Arduino.h>

// Motor driver pins
const int ENA_PIN = 9;
const int IN1_PIN = 4;
const int IN2_PIN = 5;

const int TEST_PWM = 80;   // adjust if motor does not move
const int RUN_TIME = 3000;

void setup() {
  pinMode(ENA_PIN, OUTPUT);
  pinMode(IN1_PIN, OUTPUT);
  pinMode(IN2_PIN, OUTPUT);
}

void loop() {
  // Forward
  digitalWrite(IN1_PIN, HIGH);
  digitalWrite(IN2_PIN, LOW);
  analogWrite(ENA_PIN, TEST_PWM);
  delay(RUN_TIME);

  // Stop
  analogWrite(ENA_PIN, 0);
  delay(1000);

  // Reverse
  digitalWrite(IN1_PIN, LOW);
  digitalWrite(IN2_PIN, HIGH);
  analogWrite(ENA_PIN, TEST_PWM);
  delay(RUN_TIME);

  // Stop
  analogWrite(ENA_PIN, 0);
  delay(3000);
}
