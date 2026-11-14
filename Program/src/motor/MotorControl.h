#pragma once

#include <Arduino.h>

// Pin Definitions for Keyestudio Tank Robot v3.0 (KS0555)
#define ML_Ctrl 4  // Left motor direction
#define ML_PWM  6  // Left motor PWM speed
#define MR_Ctrl 2  // Right motor direction
#define MR_PWM  5  // Right motor PWM speed
#define LED_PIN 13 // Onboard status LED

// Function prototypes
void motorInit();
void setSpeed(uint8_t leftSpeed, uint8_t rightSpeed);
void setTrackPWM(int16_t leftPwm, int16_t rightPwm);
void carFront();
void carBack();
void carLeft();
void carRight();
void carStop();
void runSelfTest();
