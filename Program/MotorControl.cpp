#include "MotorControl.h"

// Internal motor speeds (0 - 255)
static uint8_t speed_L = 200;
static uint8_t speed_R = 200;

void motorInit() {
  pinMode(ML_Ctrl, OUTPUT);
  pinMode(ML_PWM, OUTPUT);
  pinMode(MR_Ctrl, OUTPUT);
  pinMode(MR_PWM, OUTPUT);
  pinMode(LED_PIN, OUTPUT);
  
  carStop();
}

void setSpeed(uint8_t leftSpeed, uint8_t rightSpeed) {
  speed_L = leftSpeed;
  speed_R = rightSpeed;
}

void carFront() {
  digitalWrite(LED_PIN, HIGH);
  digitalWrite(MR_Ctrl, HIGH);
  analogWrite(MR_PWM, 255 - speed_R);
  digitalWrite(ML_Ctrl, HIGH);
  analogWrite(ML_PWM, 255 - speed_L);
}

void carBack() {
  digitalWrite(LED_PIN, HIGH);
  digitalWrite(MR_Ctrl, LOW);
  analogWrite(MR_PWM, speed_R);
  digitalWrite(ML_Ctrl, LOW);
  analogWrite(ML_PWM, speed_L);
}

void carLeft() {
  digitalWrite(LED_PIN, HIGH);
  digitalWrite(MR_Ctrl, HIGH);
  analogWrite(MR_PWM, 255 - speed_R);
  digitalWrite(ML_Ctrl, LOW);
  analogWrite(ML_PWM, speed_L);
}

void carRight() {
  digitalWrite(LED_PIN, HIGH);
  digitalWrite(MR_Ctrl, LOW);
  analogWrite(MR_PWM, speed_R);
  digitalWrite(ML_Ctrl, HIGH);
  analogWrite(ML_PWM, 255 - speed_L);
}

void carStop() {
  digitalWrite(LED_PIN, LOW);
  digitalWrite(MR_Ctrl, LOW);
  analogWrite(MR_PWM, 0);
  digitalWrite(ML_Ctrl, LOW);
  analogWrite(ML_PWM, 0);
}

void runSelfTest() {
  Serial.println("Running 3-second self-test routine...");

  // Quick 3-blink warning
  for (int i = 0; i < 3; i++) {
    digitalWrite(LED_PIN, HIGH);
    delay(200);
    digitalWrite(LED_PIN, LOW);
    delay(200);
  }

  Serial.println("1. Moving Forward (1s)");
  carFront();
  delay(1000);

  Serial.println("2. Stopping (0.5s)");
  carStop();
  delay(500);

  Serial.println("3. Moving Backward (1s)");
  carBack();
  delay(1000);

  Serial.println("4. Stopping (0.5s)");
  carStop();
  delay(500);

  Serial.println("5. Turning Left (0.8s)");
  carLeft();
  delay(800);

  Serial.println("6. Turning Right (0.8s)");
  carRight();
  delay(800);

  carStop();
  Serial.println("Self-test completed! Ready for commands.");
}
