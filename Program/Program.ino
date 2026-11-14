/*
 * Keyestudio Mini Caterpillar Tank Robot v3.0 (KS0555)
 * Main Control Program with Bluetooth & 8x16 Facial Matrix
 */

#include "MotorControl.h"
#include "MatrixDisplay.h"
#include "RobotBluetooth.h"
#include "UltrasonicServo.h"

void setup() {
  // Initialize Bluetooth & Serial interface (9600 baud)
  bluetoothInit(9600);

  // Initialize motor hardware pins (keeps tracks stopped)
  motorInit();

  // Initialize 8x16 LED dot matrix display (SDA on A4, SCL on A5)
  matrixInit();

  // Display "Hallo" greeting on startup
  matrixDisplay(text_hallo);

  // Initialize ultrasonic sensor (D12/D13) & pan servo (D10)
  ultrasonicServoInit();

  Serial.println(F("============================================"));
  Serial.println(F(" Keyestudio Mini Tank Robot v3.0 Started!   "));
  Serial.println(F("============================================"));

  // Run stationary initial check: pan servo Left -> Right -> Middle with ultrasonic readings
  runSensorSelfTest();

  // Switch LED matrix to smiling face after initial check
  matrixDisplay(smile_happy);

  Serial.println(F("Bluetooth: Listening for ESP32 or App commands..."));
  Serial.println(F("Drive: 'w'=Forward | 's'=Backward | 'a'=Left | 'd'=Right | ' '=Stop"));
  Serial.println(F("Sonar: 'u'=Radar Scan | 'q'=Look Left | 'c'=Center | 'e'=Look Right"));
  Serial.println(F("Faces: '1'=Happy | '2'=Anime | '3'=Grin | '4'=Wink | '5'=Hearts | 'm'=Anim"));
  Serial.println(F("--------------------------------------------"));
}

static unsigned long lastSonarMs = 0;
static uint16_t lastSentDistCm = 0;

static void sendDistanceTelemetry(uint16_t distCm) {
  char buf[24];
  snprintf(buf, sizeof(buf), "[DIST] %u\n", distCm);
  bluetoothSend(buf);
}

void loop() {
  // Process Bluetooth background watchdog & fail-safe auto-stop
  bluetoothUpdate();

  // Continuously monitor ultrasonic sensor (every 250 ms) and transfer distance to Bluetooth
  unsigned long now = millis();
  if (now - lastSonarMs >= 250) {
    lastSonarMs = now;
    uint16_t dist = readUltrasonicCm();
    if (dist > 0 && dist != lastSentDistCm) {
      lastSentDistCm = dist;
      sendDistanceTelemetry(dist);
    }
  }

  // Read incoming command from Bluetooth or Serial Monitor
  char cmd = bluetoothReadCommand();

  if (cmd != 0) {
    switch (cmd) {
      // Movement controls
      case 'w':
      case 'W':
      case 'F':
        Serial.println(F("Command: FORWARD"));
        bluetoothNotifyMoving(true);
        bluetoothSend("[ACK] FWD\n");
        matrixDisplay(smile_anime);
        carFront();
        break;

      case 's':
      case 'S':
      case 'B':
        Serial.println(F("Command: BACKWARD"));
        bluetoothNotifyMoving(true);
        bluetoothSend("[ACK] REV\n");
        carBack();
        break;

      case 'a':
      case 'A':
      case 'L':
        Serial.println(F("Command: TURN LEFT"));
        bluetoothNotifyMoving(true);
        bluetoothSend("[ACK] LFT\n");
        carLeft();
        break;

      case 'd':
      case 'D':
      case 'R':
        Serial.println(F("Command: TURN RIGHT"));
        bluetoothNotifyMoving(true);
        bluetoothSend("[ACK] RGT\n");
        carRight();
        break;

      case ' ':
      case 'x':
      case 'X':
        Serial.println(F("Command: STOP"));
        bluetoothNotifyMoving(false);
        bluetoothSend("[ACK] STOP\n");
        matrixDisplay(smile_happy);
        carStop();
        break;

      // Facial expression controls
      case '1':
        Serial.println(F("Face: Classic Happy Smile"));
        bluetoothSend("[FACE] 1\n");
        matrixDisplay(smile_happy);
        break;

      case '2':
        Serial.println(F("Face: Anime Cheerful Smile (^ _ ^)"));
        bluetoothSend("[FACE] 2\n");
        matrixDisplay(smile_anime);
        break;

      case '3':
        Serial.println(F("Face: Big Laughing Grin"));
        bluetoothSend("[FACE] 3\n");
        matrixDisplay(smile_grin);
        break;

      case '4':
        Serial.println(F("Face: Playful Wink"));
        bluetoothSend("[FACE] 4\n");
        matrixDisplay(smile_wink);
        break;

      case '5':
        Serial.println(F("Face: Heart-Eyes Smile"));
        bluetoothSend("[FACE] 5\n");
        matrixDisplay(smile_heart_eyes);
        break;

      case 'm':
      case 'M':
        Serial.println(F("Face: Smile Animation Sequence"));
        bluetoothSend("[FACE] ANIM\n");
        matrixPlaySmileAnimation(800);
        matrixDisplay(smile_happy);
        break;

      // Ultrasonic & Pan Servo controls
      case 'u':
      case 'U': {
        uint16_t lCm = 0, cCm = 0, rCm = 0;
        runRadarScan(lCm, cCm, rCm);
        char buf[40];
        snprintf(buf, sizeof(buf), "[SCAN] R:%u,C:%u,L:%u\n", rCm, cCm, lCm);
        bluetoothSend(buf);
        Serial.print(F("Radar: "));
        Serial.print(buf);
        break;
      }

      case 'q':
      case 'Q':
        servoLookAt(SERVO_ANGLE_LEFT, 350);
        sendDistanceTelemetry(readUltrasonicCm());
        break;

      case 'c':
      case 'C':
        servoLookAt(SERVO_ANGLE_MIDDLE, 350);
        sendDistanceTelemetry(readUltrasonicCm());
        break;

      case 'e':
      case 'E':
        servoLookAt(SERVO_ANGLE_RIGHT, 350);
        sendDistanceTelemetry(readUltrasonicCm());
        break;

      default:
        Serial.print(F("Unknown key: "));
        Serial.println(cmd);
        break;
    }
  }
}
