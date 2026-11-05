/*
 * Keyestudio Mini Caterpillar Tank Robot v3.0 (KS0555)
 * Main Control Program
 */

#include "MotorControl.h"

void setup() {
  // Initialize Serial Monitor
  Serial.begin(9600);

  // Initialize motor hardware pins
  motorInit();

  Serial.println("============================================");
  Serial.println(" Keyestudio Mini Tank Robot v3.0 Started!   ");
  Serial.println("============================================");

  // Run the initial self-test movement
  runSelfTest();

  Serial.println("Controls: 'w'=Forward | 's'=Backward | 'a'=Left | 'd'=Right | ' '=Stop");
  Serial.println("--------------------------------------------");
}

void loop() {
  // Listen for commands from Serial Monitor or Bluetooth
  if (Serial.available() > 0) {
    char cmd = Serial.read();

    switch (cmd) {
      case 'w':
      case 'W':
      case 'F':
        Serial.println("Command: FORWARD");
        carFront();
        break;

      case 's':
      case 'S':
      case 'B':
        Serial.println("Command: BACKWARD");
        carBack();
        break;

      case 'a':
      case 'A':
      case 'L':
        Serial.println("Command: TURN LEFT");
        carLeft();
        break;

      case 'd':
      case 'D':
      case 'R':
        Serial.println("Command: TURN RIGHT");
        carRight();
        break;

      case ' ':
      case 'x':
      case 'X':
        Serial.println("Command: STOP");
        carStop();
        break;

      case '\r':
      case '\n':
        // Ignore newline characters
        break;

      default:
        Serial.print("Unknown key: ");
        Serial.println(cmd);
        break;
    }
  }
}
