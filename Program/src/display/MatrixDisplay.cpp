#include "MatrixDisplay.h"

static uint8_t _sdaPin = MATRIX_SDA_PIN;
static uint8_t _sclPin = MATRIX_SCL_PIN;

/*
 * ===================================================================
 * 8x16 Smiling Face Bitmap Data
 * ===================================================================
 * Visual orientation:
 *  - 16 columns (indices 0 to 15, left to right)
 *  - 8 rows (Bit 0 = row 0 [top], Bit 7 = row 7 [bottom])
 */

// 1. Classic Happy Smile:
// ................
// ..##........##..
// .####......####.
// .####......####.
// ................
// ..#..........#..
// ...#........#...
// ....########....
const unsigned char smile_happy[16] = {
  0x00, 0x0C, 0x2E, 0x4E, 0x8C, 0x80, 0x80, 0x80,
  0x80, 0x80, 0x80, 0x8C, 0x4E, 0x2E, 0x0C, 0x00
};

// 2. Anime Cheerful Smile (^ _ ^):
// ................
// ..##........##..
// .#..#......#..#.
// #....#....#....#
// ................
// ..#..........#..
// ...#........#...
// ....########....
const unsigned char smile_anime[16] = {
  0x08, 0x04, 0x22, 0x42, 0x84, 0x88, 0x80, 0x80,
  0x80, 0x80, 0x88, 0x84, 0x42, 0x22, 0x04, 0x08
};

// 3. Big Grin / Laughing (^ D ^):
// ................
// ..##........##..
// .#..#......#..#.
// ................
// .##############.
// ..#..........#..
// ...#........#...
// ....########....
const unsigned char smile_grin[16] = {
  0x00, 0x14, 0x32, 0x52, 0x94, 0x90, 0x90, 0x90,
  0x90, 0x90, 0x90, 0x94, 0x52, 0x32, 0x14, 0x00
};

// 4. Winking Smile (^ _ ~):
// ................
// ..##............
// .#..#......####.
// ................
// ..#..........#..
// ...#........#...
// ....########....
// ................
const unsigned char smile_wink[16] = {
  0x00, 0x04, 0x12, 0x22, 0x44, 0x40, 0x40, 0x40,
  0x40, 0x40, 0x40, 0x44, 0x24, 0x14, 0x04, 0x00
};

// 5. Heart-Eyes Smile (<3 <3):
// .##..##..##..##.
// #######..#######
// .#####....#####.
// ..###......###..
// ................
// ..#..........#..
// ...#........#...
// ....########....
const unsigned char smile_heart_eyes[16] = {
  0x02, 0x07, 0x2F, 0x4E, 0x8E, 0x87, 0x83, 0x80,
  0x80, 0x83, 0x87, 0x8E, 0x4E, 0x2F, 0x07, 0x02
};

// 6. Startup Greeting ("Hallo"):
// ................
// #.#.....#.#.....
// #.#.....#.#.....
// #.#..##.#.#..#..
// ###.#.#.#.#.#.#.
// #.#.#.#.#.#.#.#.
// #.#..##.#.#..#..
// ................
const unsigned char text_hallo[16] = {
  0x7E, 0x10, 0x7E, 0x00, 0x30, 0x48, 0x78, 0x00,
  0x7E, 0x00, 0x7E, 0x00, 0x30, 0x48, 0x30, 0x00
};

// Blank / Clear Display
static const unsigned char blank_face[16] = {
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
};

/*
 * ===================================================================
 * AiP1640 Software Two-Wire Bus Control
 * ===================================================================
 */

static void iicStart() {
  digitalWrite(_sclPin, HIGH);
  delayMicroseconds(3);
  digitalWrite(_sdaPin, HIGH);
  delayMicroseconds(3);
  digitalWrite(_sdaPin, LOW);
  delayMicroseconds(3);
}

static void iicSend(unsigned char data) {
  for (char i = 0; i < 8; i++) {
    digitalWrite(_sclPin, LOW);
    delayMicroseconds(3);

    if (data & 0x01) {
      digitalWrite(_sdaPin, HIGH);
    } else {
      digitalWrite(_sdaPin, LOW);
    }

    delayMicroseconds(3);
    digitalWrite(_sclPin, HIGH);
    delayMicroseconds(3);

    data >>= 1;
  }
}

static void iicEnd() {
  digitalWrite(_sclPin, LOW);
  delayMicroseconds(3);
  digitalWrite(_sdaPin, LOW);
  delayMicroseconds(3);
  digitalWrite(_sclPin, HIGH);
  delayMicroseconds(3);
  digitalWrite(_sdaPin, HIGH);
  delayMicroseconds(3);
}

void matrixInit(uint8_t sdaPin, uint8_t sclPin) {
  _sdaPin = sdaPin;
  _sclPin = sclPin;

  pinMode(_sclPin, OUTPUT);
  pinMode(_sdaPin, OUTPUT);

  digitalWrite(_sclPin, HIGH);
  digitalWrite(_sdaPin, HIGH);

  matrixClear();
}

void matrixDisplay(const unsigned char pattern[16], uint8_t brightness) {
  // 1. Set auto-increment address mode
  iicStart();
  iicSend(0x40);
  iicEnd();

  // 2. Transmit pattern data starting at address 0xC0
  iicStart();
  iicSend(0xC0);
  for (int i = 0; i < 16; i++) {
    iicSend(pattern[i]);
  }
  iicEnd();

  // 3. Display control (0x88 to 0x8F sets brightness, 0x80 turns off)
  iicStart();
  iicSend(brightness);
  iicEnd();
}

void matrixClear() {
  matrixDisplay(blank_face, 0x80);
}

void matrixPlaySmileAnimation(uint16_t frameDelayMs) {
  matrixDisplay(smile_happy);
  delay(frameDelayMs);

  matrixDisplay(smile_wink);
  delay(frameDelayMs / 2);

  matrixDisplay(smile_grin);
  delay(frameDelayMs);

  matrixDisplay(smile_anime);
  delay(frameDelayMs);

  matrixDisplay(smile_heart_eyes);
  delay(frameDelayMs);
}
