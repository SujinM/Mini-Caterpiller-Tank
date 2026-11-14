#pragma once

#include <Arduino.h>

// Pin Definitions for Keyestudio Tank Robot v3.0 (KS0555)
// Ultrasonic Sensor (HC-SR04) & Pan Servo
#define SERVO_PIN           10  // Pan servo PWM signal (D10)
#define ULTRASONIC_TRIG_PIN 12  // Ultrasonic Trigger (D12)
#define ULTRASONIC_ECHO_PIN 13  // Ultrasonic Echo (D13)

// Pan Servo Angles (0-180 degrees; smaller = left, larger = right)
// Calibrated for this servo's mounting (~45 deg offset: 135 deg = straight ahead)
#define SERVO_ANGLE_LEFT    85
#define SERVO_ANGLE_MIDDLE  120
#define SERVO_ANGLE_RIGHT   175

// Initialize ultrasonic pins and center the pan servo
void ultrasonicServoInit();

// Move the pan servo to a target angle and wait for it to settle
void servoLookAt(uint8_t angle, uint16_t settleMs = 450);

// Measure distance in centimeters (returns 0 on timeout)
uint16_t readUltrasonicCm();

// Non-moving initial self-test: pans Left -> Right -> Middle and checks ultrasonic distance
void runSensorSelfTest();

// Sweep Left -> Middle -> Right (and return to Middle), returning distances in cm
void runRadarScan(uint16_t &leftCm, uint16_t &centerCm, uint16_t &rightCm);
