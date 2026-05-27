#include <Arduino.h>
#include <Wire.h>
#include <AS5600.h>

// Calibration: Hold pendulum upright, read serial monitor raw and enter value
// #define DOWN_OFFSET 2048 // Offset for free hang
#define VERTICAL_OFFSET 3200 // Offset for vertical position

// Coeff from c2d on matlab controller
double b[] = { 59.9289, 17.8472, -59.1687, -17.0870 };
double a[] = { 1.0, 0.3814, -0.8554, -0.5260 };

// Hardware Tuning
const int PWM_MIN_KICK = 1; // Min PWM to overcome friction
const int PWM_MAX = 255;
const float PWM_SCALING = 2; // Convert controller u to pwm
const int REVERSE_MOTOR = 1; // set to -1 to change spin direction

// Filtering
const int GLITCH_THRESHOLD = 1000;
int lastKnownGood = VERTICAL_OFFSET;

// Create encoder object
AS5600 as5600;

// Motor driver pins
const int ENA_PIN = 9;
const int IN1_PIN = 4;
const int IN2_PIN = 5;

// System Variables
double e_hist[4] = {0, 0, 0, 0};
double u_hist[4] = {0, 0, 0, 0};
unsigned long lastTime = 0;
const int dt = 10; // Sample time in ms


void setup() {
  // Start communication
  Serial.begin(115200);
  Wire.begin();

  // Initialize encoder
  as5600.begin(4);
  as5600.setDirection(AS5600_CLOCK_WISE);

  // Check encoder connection
  if (!as5600.isConnected()){
    Serial.println("Error: AS5600 not found");
  }

  // Initialize motor pins
  pinMode(ENA_PIN, OUTPUT);
  pinMode(IN1_PIN, OUTPUT);
  pinMode(IN2_PIN, OUTPUT);

  stopMotor();
  Serial.println("System Ready. Hold upright to start.");
}

void loop() {
  // Time keeping
  unsigned long now = millis();

  // Execute control loop every 10 ms
  if (now - lastTime >= dt){
    lastTime = now;

    // Step 1: Read angle
    // read raw encoder value
    // int rawValue = getCleanRawValue();
    int rawValue = as5600.readAngle();
    //Calculate deviation
    // long shifted = rawValue - (DOWN_OFFSET + 2048);
    long shifted = rawValue - VERTICAL_OFFSET;
    if (shifted < -2048) shifted += 4096;
    if (shifted > 2048) shifted -= 4096;
    double angle = (shifted / 4096.0) * 2.0 * PI;

    // Step 2: Safety check - kill motor for very large angles (greater than 0.35 rad or 20 deg)
    if (abs(angle) > 0.35) {
      stopMotor();
      resetHistory();
      // Comment out lower code after getting offset
      Serial.print("Raw: "); Serial.print(rawValue);
      Serial.print(" | Angle: "); Serial.print(angle);
      return;
    }

    // Step 3: Calc Control Signal
    double error = 0.0 - angle; // Vertical angle 0 is target

    // History shift
    e_hist[3] = e_hist[2];
    e_hist[2] = e_hist[1];
    e_hist[1] = e_hist[0];
    e_hist[0] = error;
    
    u_hist[3] = u_hist[2];
    u_hist[2] = u_hist[1];
    u_hist[1] = u_hist[0];

    double U = (b[0]*e_hist[0] + b[1]*e_hist[1] + b[2]*e_hist[2] + b[3]*e_hist[3]) - (a[1]*u_hist[1] + a[2]*u_hist[2] + a[3]*u_hist[3]);
    u_hist[0] = U;

    // Step 4: Drive motor
    int pwmOut = 0;
    if (U != 0){
      pwmOut = (int)(U * PWM_SCALING);
    }

    int direction = (pwmOut > 0) ? 1 : -1;
    pwmOut = abs(pwmOut);

    if (pwmOut > 0) {
      pwmOut += PWM_MIN_KICK;
    }

    if (pwmOut > PWM_MAX) pwmOut = PWM_MAX;

    setMotor(direction * REVERSE_MOTOR, pwmOut);
  }
}

// Helper Functions

void setMotor(int dir, int pwmVal){
  if (dir > 0){
    digitalWrite(IN1_PIN, HIGH);
    digitalWrite(IN2_PIN, LOW);
  } else{
    digitalWrite(IN1_PIN, LOW);
    digitalWrite(IN2_PIN, HIGH);
  }
  analogWrite(ENA_PIN, pwmVal);
}

void stopMotor(){
  digitalWrite(IN1_PIN, LOW);
  digitalWrite(IN2_PIN, LOW);
  analogWrite(ENA_PIN, 0);
}

void resetHistory(){
  for (int i=0; i<4; i++){
    e_hist[i] = 0;
    u_hist[i] = 0;
  }
}

int getCleanRawValue() {
  int raw = as5600.readAngle();

  // Calculate distance between current reading and vertical offset
  int dist = abs(raw - VERTICAL_OFFSET);

  // Handle wrap-around (e.g. if reading is 4090 and offset is 10)
  // This ensures the distance is always the shortest path
  if (dist > 2048) {
    dist = 4096 - dist;
  }

  // If the deviation is too huge (glitch), ignore it and use last good value
  if (dist > GLITCH_THRESHOLD) {
    // Optional: Print glitch for debugging
    // Serial.print("Glitch detected: "); Serial.println(raw); 
    return lastKnownGood;
  }

  // If valid, update history and return new value
  lastKnownGood = raw;
  return raw;
}