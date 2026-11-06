/*
 * Keyestudio Mini Caterpillar Tank Robot v3.0 (KS0555)
 * Main Control Program
 */

#include "MotorControl.h"
#include "MatrixDisplay.h"

void setup() {
  // Initialize Serial Monitor
  Serial.begin(9600);

  // Initialize motor hardware pins
  motorInit();

  // Initialize 8x16 LED dot matrix display (SDA on A4, SCL on A5)
  matrixInit();

  // Display default smiling face on startup
  matrixDisplay(smile_happy);

  Serial.println("============================================");
  Serial.println(" Keyestudio Mini Tank Robot v3.0 Started!   ");
  Serial.println("============================================");

  // Run the initial self-test movement
  runSelfTest();

  Serial.println("Drive: 'w'=Forward | 's'=Backward | 'a'=Left | 'd'=Right | 'x'=Stop");
  Serial.println("Faces: '1'=Happy | '2'=Anime | '3'=Grin | '4'=Wink | '5'=Hearts | 'm'=Anim");
  Serial.println("--------------------------------------------");
}

void loop() {
  // Listen for commands from Serial Monitor or Bluetooth
  if (Serial.available() > 0) {
    char cmd = Serial.read();

    switch (cmd) {
      // Movement controls
      case 'w':
      case 'W':
      case 'F':
        Serial.println("Command: FORWARD");
        matrixDisplay(smile_anime);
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
        matrixDisplay(smile_happy);
        carStop();
        break;

      // Facial expression controls
      case '1':
        Serial.println("Face: Classic Happy Smile");
        matrixDisplay(smile_happy);
        break;

      case '2':
        Serial.println("Face: Anime Cheerful Smile (^ _ ^)");
        matrixDisplay(smile_anime);
        break;

      case '3':
        Serial.println("Face: Big Laughing Grin");
        matrixDisplay(smile_grin);
        break;

      case '4':
        Serial.println("Face: Playful Wink");
        matrixDisplay(smile_wink);
        break;

      case '5':
        Serial.println("Face: Heart-Eyes Smile");
        matrixDisplay(smile_heart_eyes);
        break;

      case 'm':
      case 'M':
        Serial.println("Face: Smile Animation Sequence");
        matrixPlaySmileAnimation(800);
        matrixDisplay(smile_happy);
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
