#include "UltrasonicServo.h"
#include <Servo.h>

static Servo panServo;

void ultrasonicServoInit() {
  pinMode(ULTRASONIC_TRIG_PIN, OUTPUT);
  digitalWrite(ULTRASONIC_TRIG_PIN, LOW);
  pinMode(ULTRASONIC_ECHO_PIN, INPUT);

  panServo.attach(SERVO_PIN);
  panServo.write(SERVO_ANGLE_MIDDLE);
  delay(300);
}

void servoLookAt(uint8_t angle, uint16_t settleMs) {
  panServo.write(angle);
  delay(settleMs);
}

uint16_t readUltrasonicCm() {
  // Ensure Echo pin is INPUT (D13 is shared with onboard LED on Uno)
  pinMode(ULTRASONIC_ECHO_PIN, INPUT);

  digitalWrite(ULTRASONIC_TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(ULTRASONIC_TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(ULTRASONIC_TRIG_PIN, LOW);

  // 30 ms timeout (~5 m max range)
  unsigned long duration = pulseIn(ULTRASONIC_ECHO_PIN, HIGH, 30000UL);
  if (duration == 0) {
    return 0;
  }
  return (uint16_t)(duration / 58UL);
}

void runSensorSelfTest() {
  Serial.println(F("Running stationary Ultrasonic & Servo self-test..."));

  // 1. Move Left
  Serial.println(F("1. Servo -> LEFT"));
  servoLookAt(SERVO_ANGLE_LEFT, 500);
  uint16_t distLeft = readUltrasonicCm();
  Serial.print(F("   Ultrasonic Left (cm): "));
  Serial.println(distLeft);

  // 2. Move Right
  Serial.println(F("2. Servo -> RIGHT"));
  servoLookAt(SERVO_ANGLE_RIGHT, 600);
  uint16_t distRight = readUltrasonicCm();
  Serial.print(F("   Ultrasonic Right (cm): "));
  Serial.println(distRight);

  // 3. Return to Middle
  Serial.println(F("3. Servo -> MIDDLE"));
  servoLookAt(SERVO_ANGLE_MIDDLE, 500);
  uint16_t distMid = readUltrasonicCm();
  Serial.print(F("   Ultrasonic Middle (cm): "));
  Serial.println(distMid);

  Serial.println(F("Stationary self-test completed! Ready for commands."));
}

void runRadarScan(uint16_t &leftCm, uint16_t &centerCm, uint16_t &rightCm) {
  servoLookAt(SERVO_ANGLE_LEFT, 350);
  leftCm = readUltrasonicCm();

  servoLookAt(SERVO_ANGLE_MIDDLE, 300);
  centerCm = readUltrasonicCm();

  servoLookAt(SERVO_ANGLE_RIGHT, 300);
  rightCm = readUltrasonicCm();

  // Return turret to center position after scan
  servoLookAt(SERVO_ANGLE_MIDDLE, 300);
}
