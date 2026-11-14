/*
 * Keyestudio Mini Caterpillar Tank Robot v3.0 (KS0555)
 * Main Control Program with Bluetooth & 8x16 Facial Matrix
 */

#include "src/motor/MotorControl.h"
#include "src/display/MatrixDisplay.h"
#include "src/comms/RobotBluetooth.h"
#include "src/sensors/UltrasonicServo.h"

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
  Serial.println(F("Speed: '6'=Slow | '7'=Med | '8'=Norm | '9'=Fast | '+'=Faster | '-'=Slower"));
  Serial.println(F("Sonar: 'u'=Radar Scan | 'q'=Look Left | 'c'=Center | 'e'=Look Right"));
  Serial.println(F("Faces: '1'=Happy | '2'=Anime | '3'=Grin | '4'=Wink | '5'=Hearts | 'm'=Anim"));
  Serial.println(F("--------------------------------------------"));
}

static unsigned long lastSonarMs = 0;
static uint16_t lastSentDistCm = 0;
static char currentMoveCmd = ' ';
static uint8_t currentSpeed = 200;

static void applyCurrentMotion() {
  switch (currentMoveCmd) {
    case 'w': carFront(); break;
    case 's': carBack();  break;
    case 'a': carLeft();  break;
    case 'd': carRight(); break;
    default:  carStop();  break;
  }
}

static void updateSpeed(uint8_t newSpeed) {
  currentSpeed = newSpeed;
  setSpeed(currentSpeed, currentSpeed);
  if (currentMoveCmd != ' ') {
    applyCurrentMotion();
  }
  char buf[20];
  snprintf(buf, sizeof(buf), "[SPD] %u\n", currentSpeed);
  bluetoothSend(buf);
}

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
        currentMoveCmd = 'w';
        carFront();
        break;

      case 's':
      case 'S':
      case 'B':
        Serial.println(F("Command: BACKWARD"));
        bluetoothNotifyMoving(true);
        bluetoothSend("[ACK] REV\n");
        currentMoveCmd = 's';
        carBack();
        break;

      case 'a':
      case 'A':
      case 'L':
        Serial.println(F("Command: TURN LEFT"));
        bluetoothNotifyMoving(true);
        bluetoothSend("[ACK] LFT\n");
        currentMoveCmd = 'a';
        carLeft();
        break;

      case 'd':
      case 'D':
      case 'R':
        Serial.println(F("Command: TURN RIGHT"));
        bluetoothNotifyMoving(true);
        bluetoothSend("[ACK] RGT\n");
        currentMoveCmd = 'd';
        carRight();
        break;

      case ' ':
      case 'x':
      case 'X':
        Serial.println(F("Command: STOP"));
        bluetoothNotifyMoving(false);
        bluetoothSend("[ACK] STOP\n");
        matrixDisplay(smile_happy);
        currentMoveCmd = ' ';
        carStop();
        break;

      // Speed controls (PWM 80..255)
      case '6': updateSpeed(110); break;
      case '7': updateSpeed(160); break;
      case '8': updateSpeed(200); break;
      case '9': updateSpeed(255); break;
      case '+':
        updateSpeed((currentSpeed <= 230) ? (currentSpeed + 25) : 255);
        break;
      case '-':
        updateSpeed((currentSpeed >= 105) ? (currentSpeed - 25) : 80);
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
