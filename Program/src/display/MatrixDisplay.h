#pragma once

#include <Arduino.h>

// Default pins for Keyestudio Tank Robot v3.0 (KS0555) 8x16 LED Matrix
#define MATRIX_SDA_PIN A4
#define MATRIX_SCL_PIN A5

// 8x16 Smiling Face Bitmap Patterns (16 columns x 8 rows)
// Each byte represents 1 vertical column (Bit 0 = Top row, Bit 7 = Bottom row)

// 1. Classic Happy Smile: Bright round eyes + curved smile
extern const unsigned char smile_happy[16];

// 2. Anime Cheerful Smile: Arch eyes (^ _ ^) + joyful curved smile
extern const unsigned char smile_anime[16];

// 3. Big Grin / Laughing: Cheerful squinting eyes + big open laughing mouth
extern const unsigned char smile_grin[16];

// 4. Winking Smile: One open eye + one wink (^ _ ~) + playful smile
extern const unsigned char smile_wink[16];

// 5. Heart-Eyes Smile: Loving heart eyes + joyful smile
extern const unsigned char smile_heart_eyes[16];

// 6. Startup Greeting: "Hallo" text across 8x16 matrix
extern const unsigned char text_hallo[16];

// Hardware control functions
void matrixInit(uint8_t sdaPin = MATRIX_SDA_PIN, uint8_t sclPin = MATRIX_SCL_PIN);
void matrixDisplay(const unsigned char pattern[16], uint8_t brightness = 0x8A);
void matrixClear();

// Animation helper: displays a dynamic smiling sequence
void matrixPlaySmileAnimation(uint16_t frameDelayMs = 1500);
