#pragma once

#include <Arduino.h>

// Timeout in milliseconds to auto-stop motors if Bluetooth signal drops while moving
#define BT_SAFETY_TIMEOUT_MS 1200

// Bluetooth communication baud rate (Keyestudio HM-10 / BT24 default: 9600)
#define BT_BAUD_RATE 9600

// Connection state
enum RobotBTState {
  ROBOT_BT_DISCONNECTED,
  ROBOT_BT_CONNECTED
};

// Initialize the Bluetooth hardware/serial interface
void bluetoothInit(unsigned long baud = BT_BAUD_RATE);

// Process background Bluetooth tasks & safety watchdog (call inside loop())
void bluetoothUpdate();

// Read next incoming command from Bluetooth (returns 0 if no command available)
char bluetoothReadCommand();

// Poll Bluetooth for either a proportional track packet (L:<pwm>,R:<pwm>\n) or a single-char command.
// Returns true if a proportional track packet was parsed; otherwise sets singleCmd (0 if none).
bool bluetoothReadPacket(char &singleCmd, int16_t &leftPwm, int16_t &rightPwm);

// Send an acknowledgment / telemetry string back over Bluetooth
void bluetoothSend(const char *message);

// Check if Bluetooth has received a signal recently
bool bluetoothIsConnected();

// Notify the Bluetooth module that movement started (arms the watchdog)
void bluetoothNotifyMoving(bool moving);
