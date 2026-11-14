#include "RobotBluetooth.h"
#include "../motor/MotorControl.h"
#include "../display/MatrixDisplay.h"

static RobotBTState _btState = ROBOT_BT_DISCONNECTED;
static uint32_t _lastPacketTime = 0;
static bool _isMoving = false;

void bluetoothInit(unsigned long baud) {
  // Keyestudio KS0555 routes Bluetooth module to hardware Serial (pins 0/RX & 1/TX)
  Serial.begin(baud);
  _btState = ROBOT_BT_DISCONNECTED;
  _lastPacketTime = 0;
  _isMoving = false;

  Serial.println(F("[BT Robot] Bluetooth Interface Ready (9600 baud)"));
}

void bluetoothNotifyMoving(bool moving) {
  _isMoving = moving;
  if (moving) {
    _lastPacketTime = millis();
  }
}

void bluetoothUpdate() {
  uint32_t now = millis();

  // Safety Fail-Safe Watchdog:
  // If robot is currently moving and no Bluetooth packet was received within timeout,
  // automatically stop both motors to prevent runaway collisions!
  if (_isMoving && (now - _lastPacketTime > BT_SAFETY_TIMEOUT_MS)) {
    Serial.println(F("[BT Safety] Signal timeout while moving -> Auto-Stop!"));
    carStop();
    matrixDisplay(smile_happy);
    _isMoving = false;
  }

  // Update connection state (timeout after 5 seconds of total silence)
  if (_btState == ROBOT_BT_CONNECTED && (now - _lastPacketTime > 5000)) {
    _btState = ROBOT_BT_DISCONNECTED;
  }
}

char bluetoothReadCommand() {
  if (Serial.available() > 0) {
    char c = Serial.read();

    // Ignore carriage return / newline whitespace
    if (c == '\r' || c == '\n') {
      return 0;
    }

    _lastPacketTime = millis();
    _btState = ROBOT_BT_CONNECTED;

    // Built-in Handshake & Ping handlers
    if (c == '?' || c == 'h' || c == 'H') {
      bluetoothSend("[TANK] STATUS:OK,BAT:GOOD\n");
      return 0;
    }
    if (c == 'C') {
      bluetoothSend("[TANK] CONNECTED\n");
      matrixDisplay(smile_wink);
      delay(300);
      matrixDisplay(smile_happy);
      return 0;
    }

    return c;
  }
  return 0;
}

bool bluetoothReadPacket(char &singleCmd, int16_t &leftPwm, int16_t &rightPwm) {
  singleCmd = 0;
  if (Serial.available() <= 0) {
    return false;
  }

  char first = Serial.read();
  if (first == '\r' || first == '\n') {
    return false;
  }

  _lastPacketTime = millis();
  _btState = ROBOT_BT_CONNECTED;

  // Check if this is a proportional dual-track packet: L:<pwm>,R:<pwm>\n
  if (first == 'L') {
    // Wait briefly (up to 10ms) for ':' if it's still arriving over 9600 baud
    unsigned long waitStart = millis();
    while (Serial.available() == 0 && (millis() - waitStart < 10)) {
      delay(1);
    }

    if (Serial.available() > 0 && Serial.peek() == ':') {
      char lineBuf[32];
      size_t len = 0;
      unsigned long lineStart = millis();
      while (millis() - lineStart < 35 && len < sizeof(lineBuf) - 1) {
        if (Serial.available() > 0) {
          char ch = Serial.read();
          if (ch == '\n' || ch == '\r') {
            break;
          }
          lineBuf[len++] = ch;
        }
      }
      lineBuf[len] = '\0';

      // Expected format after 'L': ":180,R:-120"
      int lVal = 0, rVal = 0;
      if (sscanf(lineBuf, ":%d,R:%d", &lVal, &rVal) == 2) {
        leftPwm  = constrain(lVal, -255, 255);
        rightPwm = constrain(rVal, -255, 255);
        return true;
      }
      return false;
    }
  }

  // Built-in Handshake & Ping handlers
  if (first == '?' || first == 'h' || first == 'H') {
    bluetoothSend("[TANK] STATUS:OK,BAT:GOOD\n");
    return false;
  }
  if (first == 'C') {
    bluetoothSend("[TANK] CONNECTED\n");
    matrixDisplay(smile_wink);
    delay(300);
    matrixDisplay(smile_happy);
    return false;
  }

  singleCmd = first;
  return false;
}

void bluetoothSend(const char *message) {
  if (message) {
    Serial.print(message);
  }
}

bool bluetoothIsConnected() {
  return (_btState == ROBOT_BT_CONNECTED);
}
