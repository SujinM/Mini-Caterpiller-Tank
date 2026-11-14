#include "MotorControl.h"

// Internal motor speeds (0 - 255)
static uint8_t speed_L = 200;
static uint8_t speed_R = 200;

void motorInit() {
  pinMode(ML_Ctrl, OUTPUT);
  pinMode(ML_PWM, OUTPUT);
  pinMode(MR_Ctrl, OUTPUT);
  pinMode(MR_PWM, OUTPUT);
  
  carStop();
}

void setSpeed(uint8_t leftSpeed, uint8_t rightSpeed) {
  speed_L = leftSpeed;
  speed_R = rightSpeed;
}

void carFront() {
  digitalWrite(MR_Ctrl, HIGH);
  analogWrite(MR_PWM, 255 - speed_R);
  digitalWrite(ML_Ctrl, HIGH);
  analogWrite(ML_PWM, 255 - speed_L);
}

void carBack() {
  digitalWrite(MR_Ctrl, LOW);
  analogWrite(MR_PWM, speed_R);
  digitalWrite(ML_Ctrl, LOW);
  analogWrite(ML_PWM, speed_L);
}

void carLeft() {
  digitalWrite(MR_Ctrl, HIGH);
  analogWrite(MR_PWM, 255 - speed_R);
  digitalWrite(ML_Ctrl, LOW);
  analogWrite(ML_PWM, speed_L);
}

void carRight() {
  digitalWrite(MR_Ctrl, LOW);
  analogWrite(MR_PWM, speed_R);
  digitalWrite(ML_Ctrl, HIGH);
  analogWrite(ML_PWM, 255 - speed_L);
}

void carStop() {
  digitalWrite(MR_Ctrl, LOW);
  analogWrite(MR_PWM, 0);
  digitalWrite(ML_Ctrl, LOW);
  analogWrite(ML_PWM, 0);
}

void runSelfTest() {
  carStop();
  Serial.println("Track movement self-test skipped (stationary mode).");
}
