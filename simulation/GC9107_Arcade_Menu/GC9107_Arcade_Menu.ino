/*
 * ============================================================================
 * ESP32 + WAVESHARE 0.85" (GC9107) ULTIMATE ARCADE SYSTEM (6-IN-1)
 * ============================================================================
 * 
 * Includes 6 Full Apps & Games:
 *  1. 🐤 FLAPPY BIRD       - Authentic physics, tilt, pipe lips, medals, flash
 *  2. 🦖 CHROME DINO RUNNER- Authentic Chromium T-Rex, guaranteed jump gaps,
 *                            pterodactyls, day/night cycle, hitboxes
 *  3. 🏎️ NEON RACER        - 3-Lane high-speed cyberpunk car dodging & turbo
 *  4. 👾 SPACE DEFENDER    - Alien invaders, tap to flip & fire, explosions
 *  5. 🕺 RICKROLL PARTY    - Dancing 8-bit Rick Astley, lyrics & disco visualizer
 *  6. 📊 ESP32 LIVE STATS  - Real-time Free Heap RAM gauge, CPU MHz, WiFi Scanner
 * 
 * CONTROLS (Uses onboard BOOT button on GPIO 0, or any external button):
 *  - IN-GAME : TAP IS 100% INSTANT 0ms GAMEPLAY (Jump, Flap, Turn, Fire)
 *  - IN-GAME : HOLD 0.8s returns to Main Arcade Hub
 *  - IN-MENU : TAP = Cycle game | HOLD = Launch selected game
 * 
 * ============================================================================
 * YOUR WORKING PIN CONFIGURATION:
 *  DIN=13 | CLK=14 | CS=15 | DC=25 | RST=5 | BL=26 | BTN=0 (BOOT)
 * ============================================================================
 */

#include <SPI.h>
#include <WiFi.h>

#define LCD_WIDTH   128
#define LCD_HEIGHT  128

// Hardware Pins
#define PIN_DIN   13  // MOSI
#define PIN_CLK   14  // SCK
#define PIN_CS    15  // CS
#define PIN_DC    25  // DC
#define PIN_RST    5  // Reset
#define PIN_BL    26  // Backlight
#define PIN_BTN    0  // Onboard BOOT button

// Offsets for Waveshare 0.85" GC9107
#define OFFSET_X   2
#define OFFSET_Y   1

SPISettings spiSettings(40000000, MSBFIRST, SPI_MODE3);

// Structs at top for Arduino preprocessor compatibility
struct ButtonEvent {
  bool justPressed;
  bool held;
  int clicks;
};

struct Pipe {
  float x;
  int gapY;
  int gapH;
  bool scored;
};

struct CactusObj {
  float x;
  int type; // 0=single, 1=double, 2=triple
  int w;
  int h;
};

struct PteroObj {
  float x;
  float y;
  int frame;
};

struct TrafficCar {
  int lane; // 0, 1, 2
  float y;
  float speed;
  uint16_t color;
};

struct Alien {
  float x;
  float y;
  bool alive;
  int type;
};

struct Laser {
  float x;
  float y;
  bool active;
};

struct Particle {
  float x;
  float y;
  float vx;
  float vy;
  uint16_t color;
  int life;
};

// ----------------------------------------------------------------------------
// 32KB RAM FRAMEBUFFER
// ----------------------------------------------------------------------------
uint16_t fb[LCD_WIDTH * LCD_HEIGHT];

inline uint16_t rgb(uint8_t r, uint8_t g, uint8_t b) {
  uint16_t c = ((r & 0xF8) << 8) | ((g & 0xFC) << 3) | (b >> 3);
  return (c >> 8) | (c << 8); // Pre-swapped for direct SPI stream
}

#define C_BLACK   rgb(0, 0, 0)
#define C_WHITE   rgb(255, 255, 255)
#define C_RED     rgb(255, 40, 40)
#define C_GREEN   rgb(115, 191, 46)
#define C_PIPEHL  rgb(140, 230, 60)
#define C_PIPESH  rgb(80, 135, 30)
#define C_PIPEDK  rgb(40, 80, 15)
#define C_BLUE    rgb(30, 140, 255)
#define C_SKY     rgb(112, 197, 206)
#define C_CYAN    rgb(0, 255, 255)
#define C_MAGENTA rgb(255, 0, 255)
#define C_YELLOW  rgb(250, 210, 0)
#define C_ORANGE  rgb(250, 120, 20)
#define C_DARK    rgb(18, 18, 28)
#define C_GRAY    rgb(110, 110, 110)
#define C_DINO    rgb(83, 83, 83)
#define C_SKIN    rgb(255, 205, 160)
#define C_HAIR    rgb(180, 80, 20)
#define C_GRND1   rgb(222, 215, 150)
#define C_GRND2   rgb(185, 175, 110)
#define C_GOLD    rgb(255, 215, 0)
#define C_SILVER  rgb(192, 192, 192)
#define C_BRONZE  rgb(205, 127, 50)
#define C_ROAD    rgb(40, 40, 50)

// ----------------------------------------------------------------------------
// GC9107 DRIVER
// ----------------------------------------------------------------------------
void writeCmd(uint8_t cmd) {
  digitalWrite(PIN_DC, LOW); digitalWrite(PIN_CS, LOW);
  SPI.transfer(cmd); digitalWrite(PIN_CS, HIGH);
}

void writeByte(uint8_t data) {
  digitalWrite(PIN_DC, HIGH); digitalWrite(PIN_CS, LOW);
  SPI.transfer(data); digitalWrite(PIN_CS, HIGH);
}

void initGC9107() {
  pinMode(PIN_CS, OUTPUT); pinMode(PIN_DC, OUTPUT);
  pinMode(PIN_RST, OUTPUT); pinMode(PIN_BL, OUTPUT);
  pinMode(PIN_BTN, INPUT_PULLUP);
  digitalWrite(PIN_BL, HIGH);

  digitalWrite(PIN_CS, LOW); delay(10);
  digitalWrite(PIN_RST, LOW); delay(30);
  digitalWrite(PIN_RST, HIGH); delay(120);

  writeCmd(0x11); delay(120);
  writeCmd(0xB1); writeByte(0x05); writeByte(0x3C); writeByte(0x3C);
  writeCmd(0xB2); writeByte(0x05); writeByte(0x3C); writeByte(0x3C);
  writeCmd(0xB3); writeByte(0x05); writeByte(0x3C); writeByte(0x3C);
                  writeByte(0x05); writeByte(0x3C); writeByte(0x3C);
  writeCmd(0xB4); writeByte(0x03);
  writeCmd(0xC0); writeByte(0xA4); writeByte(0x04); writeByte(0x84);
  writeCmd(0xC1); writeByte(0xC8);
  writeCmd(0xC2); writeByte(0x0D); writeByte(0x00);
  writeCmd(0xC3); writeByte(0x8D); writeByte(0x2A);
  writeCmd(0xC4); writeByte(0x8D); writeByte(0xEE);
  writeCmd(0xC5); writeByte(0x1D);
  writeCmd(0xE0);
  writeByte(0x0C); writeByte(0x0A); writeByte(0x06); writeByte(0x00);
  writeByte(0x1A); writeByte(0x11); writeByte(0x0B); writeByte(0x0A);
  writeByte(0x0B); writeByte(0x0C); writeByte(0x19); writeByte(0x33);
  writeByte(0x00); writeByte(0x06); writeByte(0x02); writeByte(0x10);
  writeCmd(0xE1);
  writeByte(0x0D); writeByte(0x0F); writeByte(0x03); writeByte(0x00);
  writeByte(0x11); writeByte(0x0A); writeByte(0x06); writeByte(0x08);
  writeByte(0x09); writeByte(0x0D); writeByte(0x1C); writeByte(0x3A);
  writeByte(0x00); writeByte(0x09); writeByte(0x07); writeByte(0x10);
  writeCmd(0x35); writeByte(0x00);
  writeCmd(0x3A); writeByte(0x05);
  writeCmd(0x21);
  writeCmd(0x36); writeByte(0xC8);
  writeCmd(0x29);
  delay(50);

  writeCmd(0x2A); writeByte(0); writeByte(0); writeByte(0); writeByte(127);
  writeCmd(0x2B); writeByte(0); writeByte(0); writeByte(0); writeByte(159);
  writeCmd(0x2C);
  digitalWrite(PIN_DC, HIGH); digitalWrite(PIN_CS, LOW);
  for (int i = 0; i < 128 * 160; i++) { SPI.transfer(0x00); SPI.transfer(0x00); }
  digitalWrite(PIN_CS, HIGH);
}

void flush() {
  writeCmd(0x2A);
  writeByte(0x00); writeByte(OFFSET_X);
  writeByte(0x00); writeByte(OFFSET_X + LCD_WIDTH - 1);
  writeCmd(0x2B);
  writeByte(0x00); writeByte(OFFSET_Y);
  writeByte(0x00); writeByte(OFFSET_Y + LCD_HEIGHT - 1);
  writeCmd(0x2C);
  digitalWrite(PIN_DC, HIGH); digitalWrite(PIN_CS, LOW);
  SPI.writeBytes((uint8_t*)fb, sizeof(fb));
  digitalWrite(PIN_CS, HIGH);
}

inline void setPixel(int x, int y, uint16_t color) {
  if (x >= 0 && x < LCD_WIDTH && y >= 0 && y < LCD_HEIGHT) fb[y * LCD_WIDTH + x] = color;
}

void clear(uint16_t color) {
  for (int i = 0; i < LCD_WIDTH * LCD_HEIGHT; i++) fb[i] = color;
}

void drawLine(int x0, int y0, int x1, int y1, uint16_t color) {
  int dx = abs(x1 - x0), sx = x0 < x1 ? 1 : -1;
  int dy = -abs(y1 - y0), sy = y0 < y1 ? 1 : -1;
  int err = dx + dy;
  while (true) {
    setPixel(x0, y0, color);
    if (x0 == x1 && y0 == y1) break;
    int e2 = 2 * err;
    if (e2 >= dy) { err += dy; x0 += sx; }
    if (e2 <= dx) { err += dx; y0 += sy; }
  }
}

void fillRect(int x, int y, int w, int h, uint16_t color) {
  if (x < 0) { w += x; x = 0; }
  if (y < 0) { h += y; y = 0; }
  if (x >= LCD_WIDTH || y >= LCD_HEIGHT || w <= 0 || h <= 0) return;
  if (x + w > LCD_WIDTH)  w = LCD_WIDTH - x;
  if (y + h > LCD_HEIGHT) h = LCD_HEIGHT - y;
  for (int j = y; j < y + h; j++) {
    for (int i = x; i < x + w; i++) fb[j * LCD_WIDTH + i] = color;
  }
}

void drawRect(int x, int y, int w, int h, uint16_t color) {
  for (int i = x; i < x + w; i++) { setPixel(i, y, color); setPixel(i, y + h - 1, color); }
  for (int j = y; j < y + h; j++) { setPixel(x, j, color); setPixel(x + w - 1, j, color); }
}

void drawCircle(int xc, int yc, int r, uint16_t color) {
  int x = 0, y = r;
  int d = 3 - 2 * r;
  while (y >= x) {
    setPixel(xc + x, yc + y, color); setPixel(xc - x, yc + y, color);
    setPixel(xc + x, yc - y, color); setPixel(xc - x, yc - y, color);
    setPixel(xc + y, yc + x, color); setPixel(xc - y, yc + x, color);
    setPixel(xc + y, yc - y, color); setPixel(xc - y, yc - y, color);
    x++;
    if (d > 0) { y--; d = d + 4 * (x - y) + 10; }
    else d = d + 4 * x + 6;
  }
}

const uint8_t PROGMEM ascii5x7[][5] = {
  {0x00, 0x00, 0x00, 0x00, 0x00}, // Space
  {0x00, 0x00, 0x5F, 0x00, 0x00}, // !
  {0x00, 0x07, 0x00, 0x07, 0x00}, // "
  {0x14, 0x7F, 0x14, 0x7F, 0x14}, // #
  {0x24, 0x2A, 0x7F, 0x2A, 0x12}, // $
  {0x23, 0x13, 0x08, 0x64, 0x62}, // %
  {0x36, 0x49, 0x55, 0x22, 0x50}, // &
  {0x00, 0x05, 0x03, 0x00, 0x00}, // '
  {0x00, 0x1C, 0x22, 0x41, 0x00}, // (
  {0x00, 0x41, 0x22, 0x1C, 0x00}, // )
  {0x14, 0x08, 0x3E, 0x08, 0x14}, // *
  {0x08, 0x08, 0x3E, 0x08, 0x08}, // +
  {0x00, 0x50, 0x30, 0x00, 0x00}, // ,
  {0x08, 0x08, 0x08, 0x08, 0x08}, // -
  {0x00, 0x60, 0x60, 0x00, 0x00}, // .
  {0x20, 0x10, 0x08, 0x04, 0x02}, // /
  {0x3E, 0x51, 0x49, 0x45, 0x3E}, // 0
  {0x00, 0x42, 0x7F, 0x40, 0x00}, // 1
  {0x42, 0x61, 0x51, 0x49, 0x46}, // 2
  {0x21, 0x41, 0x45, 0x4B, 0x31}, // 3
  {0x18, 0x14, 0x12, 0x7F, 0x10}, // 4
  {0x27, 0x45, 0x45, 0x45, 0x39}, // 5
  {0x3C, 0x4A, 0x49, 0x49, 0x30}, // 6
  {0x01, 0x71, 0x09, 0x05, 0x03}, // 7
  {0x36, 0x49, 0x49, 0x49, 0x36}, // 8
  {0x06, 0x49, 0x49, 0x29, 0x1E}, // 9
  {0x00, 0x36, 0x36, 0x00, 0x00}, // :
  {0x00, 0x56, 0x36, 0x00, 0x00}, // ;
  {0x08, 0x14, 0x22, 0x41, 0x00}, // <
  {0x14, 0x14, 0x14, 0x14, 0x14}, // =
  {0x00, 0x41, 0x22, 0x14, 0x08}, // >
  {0x02, 0x01, 0x51, 0x09, 0x06}, // ?
  {0x32, 0x49, 0x79, 0x41, 0x3E}, // @
  {0x7E, 0x11, 0x11, 0x11, 0x7E}, // A
  {0x7F, 0x49, 0x49, 0x49, 0x36}, // B
  {0x3E, 0x41, 0x41, 0x41, 0x22}, // C
  {0x7F, 0x41, 0x41, 0x22, 0x1C}, // D
  {0x7F, 0x49, 0x49, 0x49, 0x41}, // E
  {0x7F, 0x09, 0x09, 0x09, 0x01}, // F
  {0x3E, 0x41, 0x49, 0x49, 0x7A}, // G
  {0x7F, 0x08, 0x08, 0x08, 0x7F}, // H
  {0x00, 0x41, 0x7F, 0x41, 0x00}, // I
  {0x20, 0x40, 0x41, 0x3F, 0x01}, // J
  {0x7F, 0x08, 0x14, 0x22, 0x41}, // K
  {0x7F, 0x40, 0x40, 0x40, 0x40}, // L
  {0x7F, 0x02, 0x0C, 0x02, 0x7F}, // M
  {0x7F, 0x04, 0x08, 0x10, 0x7F}, // N
  {0x3E, 0x41, 0x41, 0x41, 0x3E}, // O
  {0x7F, 0x09, 0x09, 0x09, 0x06}, // P
  {0x3E, 0x41, 0x51, 0x21, 0x5E}, // Q
  {0x7F, 0x09, 0x19, 0x29, 0x46}, // R
  {0x46, 0x49, 0x49, 0x49, 0x31}, // S
  {0x01, 0x01, 0x7F, 0x01, 0x01}, // T
  {0x3F, 0x40, 0x40, 0x40, 0x3F}, // U
  {0x1F, 0x20, 0x40, 0x20, 0x1F}, // V
  {0x3F, 0x40, 0x38, 0x40, 0x3F}, // W
  {0x63, 0x14, 0x08, 0x14, 0x63}, // X
  {0x07, 0x08, 0x70, 0x08, 0x07}, // Y
  {0x61, 0x51, 0x49, 0x45, 0x43}  // Z
};

void drawChar(int x, int y, char c, int scale, uint16_t color) {
  if (c >= 'a' && c <= 'z') c -= 32;
  if (c < 32 || c > 'Z') return;
  int idx = c - 32;
  for (int col = 0; col < 5; col++) {
    uint8_t line = pgm_read_byte(&ascii5x7[idx][col]);
    for (int row = 0; row < 7; row++) {
      if (line & (1 << row)) fillRect(x + col * scale, y + row * scale, scale, scale, color);
    }
  }
}

void printText(int x, int y, const char* str, int scale, uint16_t color) {
  int curX = x;
  while (*str) {
    drawChar(curX, y, *str, scale, color);
    curX += 6 * scale;
    str++;
  }
}

// ----------------------------------------------------------------------------
// ZERO-LATENCY INPUT
// ----------------------------------------------------------------------------
ButtonEvent readButton() {
  ButtonEvent ev = { false, false, 0 };
  static bool lastState = HIGH;
  static unsigned long pressStart = 0;
  static unsigned long releaseTime = 0;
  static int pendingClicks = 0;
  static bool holdFired = false;

  bool currState = digitalRead(PIN_BTN);
  unsigned long now = millis();

  // Instant falling edge (0ms lag for all gameplay!)
  if (currState == LOW && lastState == HIGH) {
    pressStart = now;
    holdFired = false;
    ev.justPressed = true;
  }

  // Hold 750ms to return to menu
  if (currState == LOW && !holdFired && (now - pressStart > 750)) {
    holdFired = true;
    ev.held = true;
    pendingClicks = 0;
  }

  if (currState == HIGH && lastState == LOW) {
    if (!holdFired) {
      pendingClicks++;
      releaseTime = now;
    }
  }

  if (currState == HIGH && pendingClicks > 0 && (now - releaseTime > 200)) {
    ev.clicks = pendingClicks;
    pendingClicks = 0;
  }

  lastState = currState;
  return ev;
}

enum AppMode {
  MODE_MENU,
  MODE_FLAPPY,
  MODE_DINO,
  MODE_RACER,
  MODE_SPACE,
  MODE_RICKROLL,
  MODE_STATS
};

AppMode currentMode = MODE_MENU;
int menuSelection = 0;

// ============================================================================
// 1. AUTHENTIC FLAPPY BIRD
// ============================================================================
float birdY = 50;
float birdVY = 0;
int flappyScore = 0;
int flappyHighScore = 0;
bool flappyDead = false;
unsigned long flappyDeathTime = 0;
bool flappyFlash = false;
int flappyWingFrame = 0;
unsigned long lastWingTime = 0;

Pipe fPipes[2];

void resetFlappy() {
  birdY = 50;
  birdVY = 0;
  flappyScore = 0;
  flappyDead = false;
  flappyFlash = false;
  // Guaranteed fair pipe spacing (85px apart)
  fPipes[0] = { 135, 52, 42, false };
  fPipes[1] = { 220, 65, 42, false };
}

void drawFlappyBird(int x, int y, float vy) {
  int tilt = (vy < -1.0) ? -2 : ((vy > 2.0) ? 2 : 0);

  // Body & Outline
  fillRect(x + 2, y + tilt, 8, 8, C_YELLOW);
  fillRect(x + 1, y + 2 + tilt, 10, 5, C_YELLOW);
  drawRect(x + 1, y + tilt, 10, 8, C_BLACK);
  fillRect(x + 2, y + 4 + tilt, 4, 3, C_WHITE); // Belly

  // Eye
  fillRect(x + 7, y + 1 + tilt, 4, 4, C_WHITE);
  drawRect(x + 7, y + 1 + tilt, 4, 4, C_BLACK);
  setPixel(x + 8, y + 2 + tilt, C_BLACK);

  // Beak
  fillRect(x + 9, y + 4 + tilt, 5, 3, C_ORANGE);
  drawRect(x + 9, y + 4 + tilt, 5, 3, C_BLACK);
  drawLine(x + 9, y + 5 + tilt, x + 13, y + 5 + tilt, C_BLACK);

  if (millis() - lastWingTime > 90) {
    flappyWingFrame = (flappyWingFrame + 1) % 3;
    lastWingTime = millis();
  }

  if (vy < 0 || flappyWingFrame == 0) {
    fillRect(x + 1, y - 2 + tilt, 5, 3, C_WHITE);
    drawRect(x + 1, y - 2 + tilt, 5, 3, C_BLACK);
  } else if (flappyWingFrame == 1) {
    fillRect(x + 1, y + 2 + tilt, 5, 3, C_WHITE);
    drawRect(x + 1, y + 2 + tilt, 5, 3, C_BLACK);
  } else {
    fillRect(x + 2, y + 4 + tilt, 4, 3, C_WHITE);
    drawRect(x + 2, y + 4 + tilt, 4, 3, C_BLACK);
  }
}

void drawPipe(Pipe p) {
  int px = (int)p.x;
  int topH = p.gapY - (p.gapH / 2);
  int botY = p.gapY + (p.gapH / 2);
  int botH = 112 - botY;

  if (topH > 0) {
    fillRect(px + 2, 0, 16, topH, C_GREEN);
    drawLine(px + 4, 0, px + 4, topH - 1, C_PIPEHL);
    drawLine(px + 15, 0, px + 15, topH - 1, C_PIPESH);
    drawRect(px + 2, -1, 16, topH + 1, C_BLACK);

    fillRect(px, topH - 6, 20, 6, C_GREEN);
    drawLine(px + 2, topH - 6, px + 2, topH - 1, C_PIPEHL);
    drawLine(px + 17, topH - 6, px + 17, topH - 1, C_PIPESH);
    drawRect(px, topH - 6, 20, 6, C_BLACK);
  }

  if (botH > 0) {
    fillRect(px, botY, 20, 6, C_GREEN);
    drawLine(px + 2, botY, px + 2, botY + 5, C_PIPEHL);
    drawLine(px + 17, botY, px + 17, botY + 5, C_PIPESH);
    drawRect(px, botY, 20, 6, C_BLACK);

    fillRect(px + 2, botY + 6, 16, botH - 6, C_GREEN);
    drawLine(px + 4, botY + 6, px + 4, 112, C_PIPEHL);
    drawLine(px + 15, botY + 6, px + 15, 112, C_PIPESH);
    drawRect(px + 2, botY + 5, 16, botH - 5, C_BLACK);
  }
}

void runFlappy(bool tap) {
  if (flappyDead) {
    if (tap && (millis() - flappyDeathTime > 400)) {
      resetFlappy();
    }
  } else {
    if (tap) birdVY = -3.8; // Authentic flap impulse
    birdY += birdVY;
    birdVY += 0.32; // Smooth gravity
    if (birdVY > 4.5) birdVY = 4.5; // Terminal velocity

    if (birdY < 2) { birdY = 2; birdVY = 0; }
    if (birdY > 103) {
      birdY = 103;
      flappyDead = true;
      flappyFlash = true;
      flappyDeathTime = millis();
    }

    for (int i = 0; i < 2; i++) {
      fPipes[i].x -= 1.6;

      if (!fPipes[i].scored && fPipes[i].x < 24) {
        flappyScore++;
        fPipes[i].scored = true;
        if (flappyScore > flappyHighScore) flappyHighScore = flappyScore;
      }

      if (fPipes[i].x < -24) {
        int other = (i == 0) ? 1 : 0;
        fPipes[i].x = fPipes[other].x + 85; // Guaranteed fair distance!
        fPipes[i].gapY = random(32, 78);
        fPipes[i].scored = false;
      }

      // Forgiving hitbox (2px internal margin)
      int bx = 24, by = (int)birdY + 2, bw = 8, bh = 5;
      int px = (int)fPipes[i].x;
      int topH = fPipes[i].gapY - (fPipes[i].gapH / 2);
      int botY = fPipes[i].gapY + (fPipes[i].gapH / 2);

      if (bx + bw > px && bx < px + 20) {
        if (by < topH || by + bh > botY) {
          flappyDead = true;
          flappyFlash = true;
          flappyDeathTime = millis();
        }
      }
    }
  }

  // Render
  if (flappyFlash) {
    clear(C_WHITE);
    flappyFlash = false;
    return;
  }

  clear(C_SKY);

  // Clouds
  for (int c = 0; c < 3; c++) {
    int cx = (c * 50 - (int)(millis() * 0.02)) % 160 - 20;
    fillRect(cx, 22 + c * 10, 24, 8, C_WHITE);
  }

  drawPipe(fPipes[0]);
  drawPipe(fPipes[1]);

  // Striped Ground
  fillRect(0, 112, 128, 3, C_GREEN);
  fillRect(0, 115, 128, 13, C_GRND1);
  for (int g = 0; g < 140; g += 12) {
    int gx = (g - (int)(millis() * 0.12)) % 140 - 10;
    drawLine(gx, 115, gx - 4, 127, C_GRND2);
  }
  drawLine(0, 112, 127, 112, C_BLACK);

  drawFlappyBird(22, (int)birdY, birdVY);

  char sbuf[16];
  sprintf(sbuf, "%d", flappyScore);
  printText(60, 12, sbuf, 2, C_WHITE);

  if (flappyDead) {
    fillRect(14, 30, 100, 56, C_GRND1);
    drawRect(14, 30, 100, 56, C_BLACK);
    drawRect(16, 32, 96, 52, C_GRND2);

    printText(28, 36, "GAME OVER", 1, C_RED);
    sprintf(sbuf, "SCORE: %d", flappyScore);
    printText(24, 48, sbuf, 1, C_BLACK);
    sprintf(sbuf, "BEST:  %d", flappyHighScore);
    printText(24, 58, sbuf, 1, C_BLACK);

    uint16_t medalCol = (flappyScore >= 15) ? C_GOLD : ((flappyScore >= 7) ? C_SILVER : C_BRONZE);
    drawCircle(88, 54, 8, medalCol);
    drawCircle(88, 54, 6, C_WHITE);
    printText(24, 72, "TAP: RETRY", 1, C_RED);
  }
}

// ============================================================================
// 2. AUTHENTIC CHROME T-REX DINO RUNNER
// ============================================================================
float dinoY = 88;
float dinoVY = 0;
bool isGrounded = true;
int dinoScore = 0;
int dinoHighScore = 0;
bool dinoDead = false;
unsigned long dinoDeathTime = 0;
float dinoSpeed = 2.6;
int dinoLeg = 0;
unsigned long lastDinoLeg = 0;

CactusObj dCacti[2];
PteroObj dPtero = { -50, 68, 0 };

void resetDino() {
  dinoY = 88;
  dinoVY = 0;
  isGrounded = true;
  dinoScore = 0;
  dinoSpeed = 2.6;
  dinoDead = false;
  dCacti[0] = { 135, 0, 8, 14 };
  dCacti[1] = { 235, 1, 14, 16 }; // Guaranteed 100px gap!
  dPtero.x = -50;
}

void drawAuthenticDino(int x, int y, int leg, bool dead) {
  fillRect(x + 6, y, 10, 8, C_DINO);
  fillRect(x + 12, y + 2, 6, 4, C_DINO);
  fillRect(x + 10, y + 6, 8, 2, C_DINO);
  fillRect(x + 11, y + 5, 5, 1, C_WHITE);

  if (dead) {
    setPixel(x + 9, y + 2, C_WHITE); setPixel(x + 11, y + 2, C_WHITE);
    setPixel(x + 10, y + 3, C_WHITE);
    setPixel(x + 9, y + 4, C_WHITE); setPixel(x + 11, y + 4, C_WHITE);
  } else {
    fillRect(x + 9, y + 2, 2, 2, C_WHITE);
    setPixel(x + 10, y + 2, C_BLACK);
  }

  fillRect(x + 3, y + 7, 9, 9, C_DINO);
  fillRect(x + 1, y + 9, 3, 5, C_DINO);
  fillRect(x, y + 10, 2, 3, C_DINO);
  fillRect(x + 12, y + 10, 3, 2, C_DINO);

  if (!isGrounded) {
    fillRect(x + 4, y + 16, 2, 3, C_DINO);
    fillRect(x + 8, y + 16, 2, 3, C_DINO);
  } else if (leg == 0) {
    fillRect(x + 4, y + 16, 2, 6, C_DINO);
    fillRect(x + 4, y + 21, 3, 1, C_DINO);
    fillRect(x + 9, y + 16, 2, 3, C_DINO);
  } else {
    fillRect(x + 4, y + 16, 2, 3, C_DINO);
    fillRect(x + 9, y + 16, 2, 6, C_DINO);
    fillRect(x + 9, y + 21, 3, 1, C_DINO);
  }
}

void drawCactus(float x, int type) {
  int cx = (int)x;
  int baseY = 108;
  if (type == 0) {
    fillRect(cx + 2, baseY - 14, 4, 14, C_DINO);
    fillRect(cx, baseY - 10, 2, 5, C_DINO);
    fillRect(cx + 6, baseY - 8, 2, 5, C_DINO);
  } else if (type == 1) {
    fillRect(cx + 2, baseY - 16, 4, 16, C_DINO);
    fillRect(cx, baseY - 11, 2, 5, C_DINO);
    fillRect(cx + 8, baseY - 12, 3, 12, C_DINO);
  } else {
    fillRect(cx + 2, baseY - 17, 4, 17, C_DINO);
    fillRect(cx, baseY - 12, 2, 6, C_DINO);
    fillRect(cx + 7, baseY - 15, 3, 15, C_DINO);
    fillRect(cx + 12, baseY - 10, 3, 10, C_DINO);
  }
}

void drawPtero(float x, float y, int frame) {
  int px = (int)x, py = (int)y;
  fillRect(px + 4, py + 2, 8, 3, C_DINO);
  fillRect(px + 10, py, 6, 2, C_DINO);
  setPixel(px + 9, py + 1, C_WHITE);
  if (frame == 0) {
    fillRect(px + 4, py - 4, 3, 6, C_DINO);
    fillRect(px + 2, py - 3, 2, 4, C_DINO);
  } else {
    fillRect(px + 4, py + 4, 3, 6, C_DINO);
    fillRect(px + 2, py + 3, 2, 4, C_DINO);
  }
}

void runDino(bool tap) {
  if (dinoDead) {
    if (tap && (millis() - dinoDeathTime > 400)) {
      resetDino();
    }
  } else {
    // Instant Crisp Jump
    if (tap && isGrounded) {
      dinoVY = -6.8;
      isGrounded = false;
    }

    dinoY += dinoVY;
    dinoVY += 0.44; // Authentic gravity arc

    if (dinoY >= 86) {
      dinoY = 86;
      dinoVY = 0;
      isGrounded = true;
    }

    if (millis() - lastDinoLeg > 80) {
      dinoLeg = !dinoLeg;
      lastDinoLeg = millis();
    }

    // Move Obstacles with GUARANTEED spacing
    for (int i = 0; i < 2; i++) {
      dCacti[i].x -= dinoSpeed;
      if (dCacti[i].x < -20) {
        int other = (i == 0) ? 1 : 0;
        dCacti[i].x = max((float)(dCacti[other].x + 95 + random(0, 40)), 135.0f);
        dCacti[i].type = random(0, 3);
        dCacti[i].w = (dCacti[i].type == 0) ? 8 : ((dCacti[i].type == 1) ? 12 : 16);
        dCacti[i].h = (dCacti[i].type == 0) ? 14 : ((dCacti[i].type == 1) ? 16 : 17);
      }
    }

    if (dinoScore > 180) {
      dPtero.x -= (dinoSpeed + 0.8);
      if (dPtero.x < -30) {
        if (random(0, 100) < 35) {
          dPtero.x = max((float)(dCacti[1].x + 60), 160.0f);
          dPtero.y = (random(0, 2) == 0) ? 68 : 82;
        }
      }
      if (millis() % 240 < 120) dPtero.frame = 1; else dPtero.frame = 0;
    }

    dinoScore++;
    if (dinoScore > dinoHighScore) dinoHighScore = dinoScore;
    if (dinoScore % 150 == 0 && dinoSpeed < 5.2) dinoSpeed += 0.2;

    // Forgiving Hitboxes (3px padding on Dino)
    int dx = 18, dy = (int)dinoY + 3, dw = 10, dh = 18;
    for (int i = 0; i < 2; i++) {
      int cy = 108 - dCacti[i].h;
      if (dx < dCacti[i].x + dCacti[i].w - 2 && dx + dw > dCacti[i].x + 2 &&
          dy + dh > cy + 2) {
        dinoDead = true;
        dinoDeathTime = millis();
      }
    }

    if (dPtero.x > 0 && dPtero.x < 128) {
      if (dx < dPtero.x + 14 && dx + dw > dPtero.x + 2 &&
          dy < dPtero.y + 8 && dy + dh > dPtero.y + 2) {
        dinoDead = true;
        dinoDeathTime = millis();
      }
    }
  }

  // Render Frame
  bool night = (dinoScore / 400) % 2 == 1;
  clear(night ? C_DARK : C_WHITE);
  uint16_t txtCol = night ? C_WHITE : C_DINO;

  drawLine(0, 108, 127, 108, txtCol);
  for (int g = 0; g < 140; g += 16) {
    int gx = (g - (int)(millis() * 0.15)) % 140;
    if (gx >= 0 && gx < 128) {
      setPixel(gx, 111, txtCol);
      setPixel(gx + 3, 113, txtCol);
    }
  }

  int cloudX = (160 - (int)(millis() * 0.03)) % 180 - 30;
  fillRect(cloudX, 22, 22, 6, night ? rgb(60, 60, 80) : rgb(220, 220, 220));

  drawCactus(dCacti[0].x, dCacti[0].type);
  drawCactus(dCacti[1].x, dCacti[1].type);

  if (dPtero.x > -20 && dPtero.x < 140) drawPtero(dPtero.x, dPtero.y, dPtero.frame);

  drawAuthenticDino(16, (int)dinoY, dinoLeg, dinoDead);

  char sbuf[20];
  sprintf(sbuf, "HI %04d  %04d", dinoHighScore / 4, dinoScore / 4);
  printText(12, 8, sbuf, 1, txtCol);

  if (dinoDead) {
    fillRect(18, 38, 92, 36, night ? rgb(40, 15, 15) : rgb(240, 225, 225));
    drawRect(18, 38, 92, 36, C_RED);
    printText(32, 44, "GAME OVER", 1, C_RED);
    printText(26, 56, "CLICK: RETRY", 1, txtCol);
  }
}

// ============================================================================
// 3. NEON RACER (3-Lane Highway Turbo Dodge)
// ============================================================================
int playerLane = 1; // 0=Left, 1=Center, 2=Right
int racerScore = 0;
int racerHighScore = 0;
bool racerDead = false;
unsigned long racerDeathTime = 0;
float laneXPos[] = { 30, 64, 98 };
float curCarX = 64;
TrafficCar traffic[3];

void resetRacer() {
  playerLane = 1;
  curCarX = 64;
  racerScore = 0;
  racerDead = false;
  traffic[0] = { 0, -20, 1.8, C_CYAN };
  traffic[1] = { 1, -70, 2.2, C_YELLOW };
  traffic[2] = { 2, -120, 1.5, C_MAGENTA };
}

void drawCar(int x, int y, uint16_t col, bool isPlayer) {
  fillRect(x - 6, y - 10, 12, 20, col);
  fillRect(x - 5, y - 6, 10, 12, C_DARK); // Roof
  fillRect(x - 4, y - 4, 8, 4, C_CYAN);  // Windshield
  // Wheels
  fillRect(x - 8, y - 8, 2, 4, C_BLACK);
  fillRect(x + 6, y - 8, 2, 4, C_BLACK);
  fillRect(x - 8, y + 4, 2, 4, C_BLACK);
  fillRect(x + 6, y + 4, 2, 4, C_BLACK);
  // Headlights or Taillights
  if (isPlayer) {
    setPixel(x - 5, y - 10, C_WHITE); setPixel(x + 4, y - 10, C_WHITE);
    setPixel(x - 5, y + 9, C_RED);   setPixel(x + 4, y + 9, C_RED);
  } else {
    setPixel(x - 5, y + 9, C_WHITE); setPixel(x + 4, y + 9, C_WHITE);
    setPixel(x - 5, y - 10, C_RED);  setPixel(x + 4, y - 10, C_RED);
  }
}

void runRacer(bool tap) {
  if (racerDead) {
    if (tap && (millis() - racerDeathTime > 400)) resetRacer();
  } else {
    if (tap) {
      playerLane = (playerLane + 1) % 3; // Shift lane: Left -> Mid -> Right -> Left
    }

    // Smooth car slide towards target lane
    float targetX = laneXPos[playerLane];
    curCarX += (targetX - curCarX) * 0.35;

    racerScore++;
    if (racerScore > racerHighScore) racerHighScore = racerScore;

    for (int i = 0; i < 3; i++) {
      traffic[i].y += traffic[i].speed;
      if (traffic[i].y > 140) {
        traffic[i].y = -20 - random(10, 40);
        traffic[i].lane = random(0, 3);
        traffic[i].speed = 1.6 + random(0, 15) * 0.1;
      }

      // Hitbox
      float tx = laneXPos[traffic[i].lane];
      if (abs(curCarX - tx) < 12 && abs(105 - traffic[i].y) < 18) {
        racerDead = true;
        racerDeathTime = millis();
      }
    }
  }

  // Highway Render
  clear(C_DARK);
  fillRect(14, 0, 100, 128, C_ROAD);
  drawLine(14, 0, 14, 127, C_MAGENTA);
  drawLine(114, 0, 114, 127, C_MAGENTA);

  // Moving lane dashes
  int dashOffset = (int)(millis() * 0.25) % 24;
  for (int y = -24 + dashOffset; y < 128; y += 24) {
    drawLine(47, y, 47, y + 10, C_YELLOW);
    drawLine(81, y, 81, y + 10, C_YELLOW);
  }

  // Draw Traffic
  for (int i = 0; i < 3; i++) {
    drawCar(laneXPos[traffic[i].lane], (int)traffic[i].y, traffic[i].color, false);
  }

  // Draw Player Car
  drawCar((int)curCarX, 105, C_RED, true);

  // Score HUD
  char sbuf[16];
  sprintf(sbuf, "%04d", racerScore / 3);
  printText(6, 6, sbuf, 1, C_CYAN);

  if (racerDead) {
    fillRect(18, 40, 92, 34, C_DARK);
    drawRect(18, 40, 92, 34, C_RED);
    printText(32, 46, "CRASHED!", 1, C_RED);
    printText(26, 58, "TAP: RETRY", 1, C_YELLOW);
  }
}

// ============================================================================
// 4. SPACE DEFENDER (Galactic Alien Invaders)
// ============================================================================
float shipX = 64;
float shipDir = 1.8;
int spaceScore = 0;
int spaceHighScore = 0;
bool spaceDead = false;
unsigned long spaceDeathTime = 0;
Laser lasers[3];
Alien aliens[6];
Particle parts[16];

void resetSpace() {
  shipX = 64;
  shipDir = 1.8;
  spaceScore = 0;
  spaceDead = false;
  for (int i = 0; i < 3; i++) lasers[i].active = false;
  for (int i = 0; i < 6; i++) {
    aliens[i] = { (float)(20 + (i % 3) * 38), (float)(20 + (i / 3) * 22), true, i % 2 };
  }
  for (int i = 0; i < 16; i++) parts[i].life = 0;
}

void fireLaser() {
  for (int i = 0; i < 3; i++) {
    if (!lasers[i].active) {
      lasers[i] = { shipX, 110, true };
      break;
    }
  }
}

void spawnExplosion(float x, float y) {
  for (int i = 0; i < 16; i++) {
    parts[i] = { x, y, (float)(random(-15, 15) * 0.1), (float)(random(-15, 15) * 0.1),
                 (random(0, 2) == 0 ? C_YELLOW : C_ORANGE), random(8, 16) };
  }
}

void runSpace(bool tap) {
  if (spaceDead) {
    if (tap && (millis() - spaceDeathTime > 400)) resetSpace();
  } else {
    if (tap) {
      shipDir = -shipDir; // Flip direction & Fire!
      fireLaser();
    }

    shipX += shipDir;
    if (shipX < 12) { shipX = 12; shipDir = -shipDir; }
    if (shipX > 116) { shipX = 116; shipDir = -shipDir; }

    // Update Lasers
    for (int i = 0; i < 3; i++) {
      if (lasers[i].active) {
        lasers[i].y -= 4.0;
        if (lasers[i].y < 0) lasers[i].active = false;

        for (int a = 0; a < 6; a++) {
          if (aliens[a].alive && abs(lasers[i].x - aliens[a].x) < 8 && abs(lasers[i].y - aliens[a].y) < 6) {
            aliens[a].alive = false;
            lasers[i].active = false;
            spawnExplosion(aliens[a].x, aliens[a].y);
            spaceScore += 10;
            if (spaceScore > spaceHighScore) spaceHighScore = spaceScore;
          }
        }
      }
    }

    // Move Aliens
    bool allDead = true;
    for (int a = 0; a < 6; a++) {
      if (aliens[a].alive) {
        allDead = false;
        aliens[a].y += 0.25;
        if (aliens[a].y > 108) {
          spaceDead = true;
          spaceDeathTime = millis();
        }
      }
    }

    if (allDead) {
      // Respawn faster wave
      for (int i = 0; i < 6; i++) {
        aliens[i] = { (float)(20 + (i % 3) * 38), (float)(15 + (i / 3) * 22), true, i % 2 };
      }
    }
  }

  // Render Space
  clear(C_BLACK);

  // Moving Starfield
  for (int s = 0; s < 25; s++) {
    int sx = (s * 31) % 128;
    int sy = (s * 19 + (int)(millis() * 0.1)) % 128;
    setPixel(sx, sy, C_WHITE);
  }

  // Draw Lasers
  for (int i = 0; i < 3; i++) {
    if (lasers[i].active) fillRect((int)lasers[i].x - 1, (int)lasers[i].y, 2, 6, C_CYAN);
  }

  // Draw Aliens
  for (int a = 0; a < 6; a++) {
    if (aliens[a].alive) {
      int ax = (int)aliens[a].x, ay = (int)aliens[a].y;
      uint16_t acol = (aliens[a].type == 0) ? C_GREEN : C_MAGENTA;
      fillRect(ax - 5, ay - 4, 10, 8, acol);
      setPixel(ax - 2, ay - 1, C_WHITE); setPixel(ax + 2, ay - 1, C_WHITE);
      drawLine(ax - 6, ay + 4, ax - 4, ay + 1, acol);
      drawLine(ax + 6, ay + 4, ax + 4, ay + 1, acol);
    }
  }

  // Particles
  for (int p = 0; p < 16; p++) {
    if (parts[p].life > 0) {
      parts[p].x += parts[p].vx;
      parts[p].y += parts[p].vy;
      parts[p].life--;
      setPixel((int)parts[p].x, (int)parts[p].y, parts[p].color);
    }
  }

  // Draw Starfighter Ship
  int sx = (int)shipX;
  fillRect(sx - 7, 118, 14, 5, C_BLUE);
  fillRect(sx - 3, 114, 6, 8, C_WHITE);
  setPixel(sx, 112, C_CYAN);
  fillRect(sx - 1, 123, 3, 3, C_ORANGE); // Engine flame

  char sbuf[16];
  sprintf(sbuf, "%04d", spaceScore);
  printText(6, 6, sbuf, 1, C_YELLOW);

  if (spaceDead) {
    fillRect(18, 40, 92, 34, C_DARK);
    drawRect(18, 40, 92, 34, C_RED);
    printText(28, 46, "BASE LOST!", 1, C_RED);
    printText(26, 58, "TAP: RETRY", 1, C_CYAN);
  }
}

// ============================================================================
// 5. RICKROLL PARTY
// ============================================================================
int rickDanceFrame = 0;
int lyricIndex = 0;
unsigned long lastRickTime = 0;

const char* rickLyrics[] = {
  "NEVER GONNA", "GIVE YOU UP!", "NEVER GONNA", "LET YOU DOWN!",
  "NEVER GONNA", "RUN AROUND",  "AND DESERT",  "YOU!"
};

void drawRick(int cx, int cy, int frame) {
  fillRect(cx - 5, cy - 24, 10, 5, C_HAIR);
  fillRect(cx - 4, cy - 27, 8, 4, C_HAIR);
  fillRect(cx - 4, cy - 20, 8, 8, C_SKIN);
  setPixel(cx - 2, cy - 17, C_BLACK); setPixel(cx + 2, cy - 17, C_BLACK);

  fillRect(cx - 6, cy - 12, 12, 14, C_WHITE);
  fillRect(cx - 7, cy - 12, 3, 14, C_GRAY);
  fillRect(cx + 4, cy - 12, 3, 14, C_GRAY);

  if (frame == 0) {
    drawLine(cx - 6, cy - 10, cx - 12, cy - 2, C_GRAY);
    drawLine(cx + 6, cy - 10, cx + 10, cy - 16, C_GRAY);
    drawCircle(cx + 10, cy - 17, 2, C_WHITE);
  } else if (frame == 1) {
    drawLine(cx - 6, cy - 10, cx - 10, cy - 16, C_GRAY);
    drawLine(cx + 6, cy - 10, cx + 12, cy - 2, C_GRAY);
    drawCircle(cx - 10, cy - 17, 2, C_WHITE);
  } else {
    drawLine(cx - 6, cy - 10, cx - 12, cy - 8, C_GRAY);
    drawLine(cx + 6, cy - 10, cx + 12, cy - 12, C_GRAY);
    drawCircle(cx + 12, cy - 13, 2, C_WHITE);
  }

  int legShift = (frame % 2 == 0) ? -2 : 2;
  fillRect(cx - 5 + legShift, cy + 2, 4, 12, C_DARK);
  fillRect(cx + 1 - legShift, cy + 2, 4, 12, C_DARK);
  fillRect(cx - 6 + legShift, cy + 14, 5, 3, C_BLACK);
  fillRect(cx + 1 - legShift, cy + 14, 5, 3, C_BLACK);
}

void runRickroll() {
  clear(C_BLACK);
  for (int x = 0; x < 128; x += 16) {
    uint16_t tileCol = ((x / 16 + millis() / 200) % 2 == 0) ? rgb(40, 0, 60) : rgb(0, 40, 60);
    fillRect(x, 100, 15, 28, tileCol);
  }

  for (int b = 0; b < 8; b++) {
    int barH = (int)(abs(sin(millis() * 0.006 + b)) * 25) + 4;
    fillRect(10 + b * 14, 98 - barH, 10, barH, (b % 2 == 0) ? C_CYAN : C_MAGENTA);
  }

  if (millis() - lastRickTime > 220) {
    rickDanceFrame = (rickDanceFrame + 1) % 3;
    if (rickDanceFrame == 0) lyricIndex = (lyricIndex + 1) % 8;
    lastRickTime = millis();
  }

  drawRick(64, 68, rickDanceFrame);

  fillRect(0, 0, 128, 22, C_DARK);
  drawRect(0, 0, 128, 22, C_YELLOW);
  printText(14, 6, rickLyrics[lyricIndex], 1, C_YELLOW);
  printText(36, 118, "HOLD: MENU", 1, C_WHITE);
}

// ============================================================================
// 6. ESP32 LIVE STATS & WIFI SPECTRUM SCANNER
// ============================================================================
int wifiCount = -1;
unsigned long lastWifiScan = 0;

void runStats() {
  clear(C_DARK);
  fillRect(0, 0, 128, 18, C_BLUE);
  printText(16, 5, "ESP32 SYSTEM", 1, C_WHITE);

  // CPU Speed
  char buf[32];
  sprintf(buf, "CPU: %d MHz", getCpuFrequencyMhz());
  printText(8, 26, buf, 1, C_CYAN);

  // Free RAM Gauge
  uint32_t freeHeap = ESP.getFreeHeap();
  uint32_t totalHeap = ESP.getHeapSize();
  int pctFree = (freeHeap * 100) / totalHeap;
  sprintf(buf, "RAM: %d%% FREE", pctFree);
  printText(8, 40, buf, 1, C_GREEN);

  drawRect(8, 52, 112, 10, C_GRAY);
  fillRect(10, 54, (108 * pctFree) / 100, 6, C_GREEN);

  sprintf(buf, "%d KB / %d KB", freeHeap / 1024, totalHeap / 1024);
  printText(8, 66, buf, 1, C_GRAY);

  // Live WiFi Scanner (Non-blocking scan)
  if (wifiCount == -1 || (millis() - lastWifiScan > 8000)) {
    wifiCount = WiFi.scanNetworks(true); // Async scan
    lastWifiScan = millis();
  }

  int n = WiFi.scanComplete();
  if (n >= 0) {
    sprintf(buf, "WIFI: %d FOUND", n);
    printText(8, 82, buf, 1, C_YELLOW);
    for (int i = 0; i < min(n, 2); i++) {
      String ssid = WiFi.SSID(i).substring(0, 14);
      printText(8, 94 + i * 11, ssid.c_str(), 1, C_WHITE);
    }
  } else {
    printText(8, 82, "SCANNING AIR...", 1, C_YELLOW);
  }

  printText(28, 118, "HOLD: MENU", 1, C_YELLOW);
}

// ============================================================================
// ARCADE HUB MENU
// ============================================================================
void renderMenu(ButtonEvent ev) {
  if (ev.clicks == 1) {
    menuSelection = (menuSelection + 1) % 6;
  } else if (ev.held) {
    if (menuSelection == 0) { resetFlappy(); currentMode = MODE_FLAPPY; }
    else if (menuSelection == 1) { resetDino(); currentMode = MODE_DINO; }
    else if (menuSelection == 2) { resetRacer(); currentMode = MODE_RACER; }
    else if (menuSelection == 3) { resetSpace(); currentMode = MODE_SPACE; }
    else if (menuSelection == 4) { currentMode = MODE_RICKROLL; }
    else if (menuSelection == 5) { currentMode = MODE_STATS; }
    return;
  }

  clear(C_DARK);

  fillRect(0, 0, 128, 18, C_BLUE);
  printText(24, 5, "ARCADE HUB", 1, C_WHITE);
  drawRect(0, 0, 128, 128, C_BLUE);

  const char* names[] = {
    "1. FLAPPY BIRD",
    "2. CHROME DINO",
    "3. NEON RACER",
    "4. SPACE DEFEND",
    "5. RICKROLL",
    "6. ESP32 STATS"
  };
  uint16_t cols[] = { C_YELLOW, C_WHITE, C_RED, C_CYAN, C_MAGENTA, C_GREEN };

  for (int i = 0; i < 6; i++) {
    int y = 22 + i * 15;
    bool sel = (menuSelection == i);
    if (sel) {
      fillRect(4, y, 120, 14, rgb(40, 50, 85));
      drawRect(4, y, 120, 14, C_CYAN);
      printText(7, y + 3, ">", 1, C_YELLOW);
    }
    printText(16, y + 3, names[i], 1, cols[i]);
  }

  printText(8, 116, "CLICK:NEXT  HOLD:PLAY", 1, C_YELLOW);
}

// ============================================================================
// MAIN SETUP & DISPATCHER
// ============================================================================
void setup() {
  Serial.begin(115200);
  delay(200);

  SPI.begin(PIN_CLK, -1, PIN_DIN, PIN_CS);
  SPI.beginTransaction(spiSettings);

  initGC9107();
  resetFlappy();
  resetDino();
  resetRacer();
  resetSpace();

  WiFi.mode(WIFI_STA);
  WiFi.disconnect();

  clear(C_BLACK);
  flush();

  Serial.println("6-in-1 Arcade Hub Online!");
}

void loop() {
  ButtonEvent ev = readButton();

  // Holding button for 750ms returns to Menu from ANY game
  if (ev.held && currentMode != MODE_MENU) {
    currentMode = MODE_MENU;
    ev.justPressed = false;
  }

  switch (currentMode) {
    case MODE_MENU:     renderMenu(ev); break;
    case MODE_FLAPPY:   runFlappy(ev.justPressed); break;
    case MODE_DINO:     runDino(ev.justPressed); break;
    case MODE_RACER:    runRacer(ev.justPressed); break;
    case MODE_SPACE:    runSpace(ev.justPressed); break;
    case MODE_RICKROLL: runRickroll(); break;
    case MODE_STATS:    runStats(); break;
  }

  flush();
  delay(16); // ~60 FPS
}
