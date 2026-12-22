#include <Adafruit_NeoPixel.h>

#define PIN 3
#define NUM_PIXELS 64  // 8x8 LED matica
#define BRIGHTNESS 50  // Nastavenie jasu

Adafruit_NeoPixel matrix = Adafruit_NeoPixel(NUM_PIXELS, PIN, NEO_GRB + NEO_KHZ800);

// Bitmapy pre čísla 1-6 a písmená "R" a "N"
const uint8_t roundCharacters[8][8] = {
  { /* 1 */   B00001100,B00011100,B00001100,B00001100,B00001100,B00001100,B00011110,B00000000 },
  { /* 2 */   B00011110,B00100110,B00000110,B00001100,B00011000,B00110000,B00111110,B00000000 },
  { /* 3 */   B00011110,B00100110,B00000110,B00011100,B00000110,B00100110,B00011110,B00000000 },
  { /* 4 */   B00000110,B00001110,B00010110,B00100110,B00111110,B00000110,B00000110,B00000000 },
  { /* 5 */   B00111110,B00110000,B00111100,B00000110,B00000110,B00100110,B00011110,B00000000 },
  { /* 6 */   B00011110,B00100110,B00110000,B00111110,B00100110,B00100110,B00011110,B00000000 },
  { /* R */   B00111100,B00100110,B00100110,B00111100,B00110000,B00101100,B00100110,B00000000 },
  { /* N */   B00100110,B00110110,B00111110,B00101110,B00100110,B00100110,B00100110,B00000000 }
};
const uint8_t squareCharacters[8][8] = {
  { /* 1 */   B00001100,B00001100,B00001100,B00001100,B00001100,B00001100,B00001100,B00000000 },
  { /* 2 */   B00111111,B00000011,B00000011,B00111111,B00110000,B00110000,B00111111,B00000000 },
  { /* 3 */   B00111111,B00000011,B00000011,B00011111,B00000011,B00000011,B00111111,B00000000 },
  { /* 4 */   B00110011,B00110011,B00110011,B00111111,B00000011,B00000011,B00000011,B00000000 },
  { /* 5 */   B00111111,B00110000,B00110000,B00111111,B00000011,B00000011,B00111111,B00000000 },
  { /* 6 */   B00111111,B00110000,B00110000,B00111111,B00110011,B00110011,B00111111,B00000000 },
  { /* R */   B00111110,B00110011,B00110011,B00111110,B00110011,B00110011,B00110011,B00000000 },
  { /* N */   B00110011,B00111011,B00111111,B00110111,B00110011,B00110011,B00110011,B00000000 } 
};

int bargraphLevel = 0;
int currentGearIndex = 0;
char gears[] = {'1', '2', '3', '4', '5', '6', 'N', 'R'};

// Funkcia na vykreslenie bargraphu
void drawBargraph() {
  for (int y = 0; y < bargraphLevel; y++) {
    int brightness = map(y, 0, 7, 0, 255);
    uint32_t color = matrix.Color(brightness, 255 - brightness, 0);
    matrix.setPixelColor((7 - y) * 8, color);
  }
}

// Funkcia na vykreslenie čísla/písmena
void showCharacter(char c) {
  matrix.clear();

  int index = -1;
  uint32_t color = matrix.Color(255, 0, 0);
  bool showBargraph = true;

  if (c >= '1' && c <= '6') {
    index = c - '1';
  } else if (c == 'N') {
    index = 7;
    color = matrix.Color(0, 255, 0);
    showBargraph = false;
    delay(500);
  } else if (c == 'R') {
    index = 6;
    color = matrix.Color(0, 0, 255);
    showBargraph = false;
    delay(500);
 }

  if (index == -1) return;

  for (int y = 0; y < 7; y++) {
    for (int x = 0; x < 7; x++) {
      if (squareCharacters[index][y] & (1 << (6 - x))) {
        matrix.setPixelColor((y + 1) * 8 + (x + 1), color);
      }
    }
  }

  if (showBargraph) {
    drawBargraph();
  }

  matrix.show();
}

void setup() {
  matrix.begin();
  matrix.setBrightness(BRIGHTNESS);
}

void loop() {
  if (bargraphLevel < 8) {
    bargraphLevel++;
  } else {
    currentGearIndex = (currentGearIndex + 1) % 8;
    if (currentGearIndex !=0) {
      bargraphLevel = 3;
    } else {
      bargraphLevel = 1;
    }
  }
  
  showCharacter(gears[currentGearIndex]);
  delay(200);
}
