/*
 * Keyestudio Mini Caterpillar Tank Robot v3.0 (KS0555)
 * Motor Control & Serial Interactive Test Program
 *
 * Pin Mapping:
 *   Left Motor Direction:  D4 (ML_Ctrl)
 *   Left Motor Speed(PWM): D6 (ML_PWM)
 *   Right Motor Direction: D2 (MR_Ctrl)
 *   Right Motor Speed(PWM):D5 (MR_PWM)
 *   Status LED:            D13
 *
 * Instructions:
 * 1. UNPLUG the Bluetooth module before uploading this code.
 * 2. Select Board: "Arduino Uno", Port: Your COM Port.
 * 3. Upload the sketch.
 * 4. Turn ON the battery switch on the tank.
 * 5. Open the Arduino Serial Monitor (9600 baud) to control manually:
 *      'w' -> Forward
 *      's' -> Backward
 *      'a' -> Spin Left
 *      'd' -> Spin Right
 *      ' ' (space) -> Stop
 */

// Pin definitions
#define ML_Ctrl 4  // Left motor direction
#define ML_PWM  6  // Left motor PWM speed
#define MR_Ctrl 2  // Right motor direction
#define MR_PWM  5  // Right motor PWM speed
#define LED_PIN 13 // Onboard status LED

// Default speed (0 - 255)
byte speed_L = 200;
byte speed_R = 200;

// Movement functions
void Car_front() {
  digitalWrite(LED_PIN, HIGH);
  digitalWrite(MR_Ctrl, HIGH);
  analogWrite(MR_PWM, 255 - speed_R);
  digitalWrite(ML_Ctrl, HIGH);
  analogWrite(ML_PWM, 255 - speed_L);
}

void Car_back() {
  digitalWrite(LED_PIN, HIGH);
  digitalWrite(MR_Ctrl, LOW);
  analogWrite(MR_PWM, speed_R);
  digitalWrite(ML_Ctrl, LOW);
  analogWrite(ML_PWM, speed_L);
}

void Car_left() {
  digitalWrite(LED_PIN, HIGH);
  digitalWrite(MR_Ctrl, HIGH);
  analogWrite(MR_PWM, 255 - speed_R);
  digitalWrite(ML_Ctrl, LOW);
  analogWrite(ML_PWM, speed_L);
}

void Car_right() {
  digitalWrite(LED_PIN, HIGH);
  digitalWrite(MR_Ctrl, LOW);
  analogWrite(MR_PWM, speed_R);
  digitalWrite(ML_Ctrl, HIGH);
  analogWrite(ML_PWM, 255 - speed_L);
}

void Car_Stop() {
  digitalWrite(LED_PIN, LOW);
  digitalWrite(MR_Ctrl, LOW);
  analogWrite(MR_PWM, 0);
  digitalWrite(ML_Ctrl, LOW);
  analogWrite(ML_PWM, 0);
}

void setup() {
  // Initialize Serial Monitor
  Serial.begin(9600);

  // Set motor pins as OUTPUT
  pinMode(ML_Ctrl, OUTPUT);
  pinMode(ML_PWM, OUTPUT);
  pinMode(MR_Ctrl, OUTPUT);
  pinMode(MR_PWM, OUTPUT);
  pinMode(LED_PIN, OUTPUT);

  // Ensure motors are initially stopped
  Car_Stop();

  Serial.println("============================================");
  Serial.println(" Keyestudio Mini Tank Robot v3.0 Started!   ");
  Serial.println("============================================");
  Serial.println("Running 3-second self-test routine...");

  // Quick 3-blink warning before starting movement
  for (int i = 0; i < 3; i++) {
    digitalWrite(LED_PIN, HIGH);
    delay(200);
    digitalWrite(LED_PIN, LOW);
    delay(200);
  }

  // Self-test movement sequence
  Serial.println("1. Moving Forward (1s)");
  Car_front();
  delay(1000);

  Serial.println("2. Stopping (0.5s)");
  Car_Stop();
  delay(500);

  Serial.println("3. Moving Backward (1s)");
  Car_back();
  delay(1000);

  Serial.println("4. Stopping (0.5s)");
  Car_Stop();
  delay(500);

  Serial.println("5. Turning Left (0.8s)");
  Car_left();
  delay(800);

  Serial.println("6. Turning Right (0.8s)");
  Car_right();
  delay(800);

  Car_Stop();
  Serial.println("Self-test completed! Ready for commands.");
  Serial.println("Controls: 'w'=Forward | 's'=Backward | 'a'=Left | 'd'=Right | ' '=Stop");
  Serial.println("--------------------------------------------");
}

void loop() {
  // Check if a command is sent from Serial Monitor
  if (Serial.available() > 0) {
    char cmd = Serial.read();

    switch (cmd) {
      case 'w':
      case 'W':
      case 'F':
        Serial.println("Command: FORWARD");
        Car_front();
        break;

      case 's':
      case 'S':
      case 'B':
        Serial.println("Command: BACKWARD");
        Car_back();
        break;

      case 'a':
      case 'A':
      case 'L':
        Serial.println("Command: TURN LEFT");
        Car_left();
        break;

      case 'd':
      case 'D':
      case 'R':
        Serial.println("Command: TURN RIGHT");
        Car_right();
        break;

      case ' ':
      case 'x':
      case 'X':
        Serial.println("Command: STOP");
        Car_Stop();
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
