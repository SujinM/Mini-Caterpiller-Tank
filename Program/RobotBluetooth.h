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

// Send an acknowledgment / telemetry string back over Bluetooth
void bluetoothSend(const char *message);

// Check if Bluetooth has received a signal recently
bool bluetoothIsConnected();

// Notify the Bluetooth module that movement started (arms the watchdog)
void bluetoothNotifyMoving(bool moving);
