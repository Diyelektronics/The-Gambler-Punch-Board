
#include <Arduino.h>
#include <SPI.h>
#include <TFT_eSPI.h>
#include <XPT2046_Touchscreen.h>

// =============================================
// THE GAMBLER PUNCH BOARD
// Created by DIY Elektronics
// =============================================

// Display
TFT_eSPI tft = TFT_eSPI();

// Touchscreen
#define TOUCH_CS  33
#define TOUCH_IRQ 36

XPT2046_Touchscreen touch(TOUCH_CS, TOUCH_IRQ);

// Touch SPI pins
#define TOUCH_CLK  25
#define TOUCH_MISO 39
#define TOUCH_MOSI 32

// Touch calibration
#define TS_MINX 341
#define TS_MAXX 3660
#define TS_MINY 395
#define TS_MAXY 3437

// Colors
#define BG_COLOR       0x8A04
#define BOARD_COLOR    0xD5A5
#define HOLE_COLOR     0x4208
#define GOLD_COLOR     0xFEA0
#define CREAM_COLOR    0xFFDF
#define RED_COLOR      0xC800
#define GREEN_COLOR    0x2E64
#define BLACK_COLOR    TFT_BLACK
#define WHITE_COLOR    TFT_WHITE

// Game
const int TOTAL_HOLES = 10;

bool punched[TOTAL_HOLES];
int jackpotHole = 0;
bool gameOver = false;

// Hole positions
int holeX[TOTAL_HOLES] = {
    38, 99, 160, 221, 282,
    38, 99, 160, 221, 282
};

int holeY[TOTAL_HOLES] = {
    105, 105, 105, 105, 105,
    165, 165, 165, 165, 165
};

const int HOLE_RADIUS = 22;

unsigned long lastTouch = 0;

// =============================================
// DRAW TITLE
// =============================================

void drawTitle() {
    tft.fillScreen(BG_COLOR);

    tft.fillRect(0, 0, 320, 38, BLACK_COLOR);

    tft.setTextColor(GOLD_COLOR, BLACK_COLOR);
    tft.setTextDatum(MC_DATUM);
    tft.drawString("THE GAMBLER", 160, 13, 4);

    tft.setTextColor(CREAM_COLOR, BLACK_COLOR);
    tft.drawString("PUNCH BOARD", 160, 29, 2);

    tft.drawFastHLine(8, 41, 304, GOLD_COLOR);
}

// =============================================
// DRAW ONE HOLE
// =============================================

void drawHole(int i) {
    int x = holeX[i];
    int y = holeY[i];

    if (punched[i]) {
        tft.fillCircle(x, y, HOLE_RADIUS, BLACK_COLOR);
        tft.drawCircle(x, y, HOLE_RADIUS, GOLD_COLOR);

        tft.setTextDatum(MC_DATUM);
        tft.setTextColor(RED_COLOR, BLACK_COLOR);
        tft.drawString("X", x, y, 4);
    }
    else {
        tft.fillCircle(x, y, HOLE_RADIUS, HOLE_COLOR);
        tft.drawCircle(x, y, HOLE_RADIUS, GOLD_COLOR);

        tft.fillCircle(x, y, HOLE_RADIUS - 4, BOARD_COLOR);

        tft.setTextDatum(MC_DATUM);
        tft.setTextColor(BLACK_COLOR, BOARD_COLOR);

        char number[4];
        sprintf(number, "%d", i + 1);

        tft.drawString(number, x, y, 4);
    }
}

// =============================================
// DRAW BOARD
// =============================================

void drawBoard() {
    drawTitle();

    tft.fillRoundRect(5, 48, 310, 157, 10, BOARD_COLOR);
    tft.drawRoundRect(5, 48, 310, 157, 10, GOLD_COLOR);

    tft.setTextDatum(MC_DATUM);
    tft.setTextColor(BLACK_COLOR, BOARD_COLOR);
    tft.drawString("PICK A HOLE - FIND THE JACKPOT!", 160, 61, 2);

    for (int i = 0; i < TOTAL_HOLES; i++) {
        drawHole(i);
    }

    tft.fillRect(0, 211, 320, 29, BLACK_COLOR);

    tft.setTextDatum(MC_DATUM);
    tft.setTextColor(GOLD_COLOR, BLACK_COLOR);
    tft.drawString("DIY ELEKTRONICS", 160, 226, 2);
}

// =============================================
// SORRY MESSAGE
// =============================================

void showSorry() {
    tft.fillRoundRect(48, 78, 224, 65, 8, RED_COLOR);
    tft.drawRoundRect(48, 78, 224, 65, 8, GOLD_COLOR);

    tft.setTextDatum(MC_DATUM);
    tft.setTextColor(WHITE_COLOR, RED_COLOR);

    tft.drawString("SORRY!", 160, 99, 4);
    tft.drawString("TRY AGAIN!", 160, 123, 2);

    delay(1200);

    drawBoard();
}

// =============================================
// JACKPOT MESSAGE
// =============================================

void showJackpot() {
    tft.fillScreen(BLACK_COLOR);

    tft.drawRoundRect(8, 8, 304, 224, 12, GOLD_COLOR);

    tft.setTextDatum(MC_DATUM);

    tft.setTextColor(GOLD_COLOR, BLACK_COLOR);
    tft.drawString("JACKPOT!", 160, 45, 4);

    tft.setTextColor(TFT_YELLOW, BLACK_COLOR);
    tft.drawString("YOU WON!", 160, 91, 4);

    tft.setTextColor(WHITE_COLOR, BLACK_COLOR);
    tft.drawString("CONGRATULATIONS!", 160, 126, 2);

    tft.fillRoundRect(65, 166, 190, 48, 8, GREEN_COLOR);
    tft.drawRoundRect(65, 166, 190, 48, 8, GOLD_COLOR);

    tft.setTextColor(WHITE_COLOR, GREEN_COLOR);
    tft.drawString("NEW GAME", 160, 190, 4);
}

// =============================================
// START NEW GAME
// =============================================

void newGame() {
    for (int i = 0; i < TOTAL_HOLES; i++) {
        punched[i] = false;
    }

    jackpotHole = random(TOTAL_HOLES);
    gameOver = false;

    drawBoard();
}

// =============================================
// CHECK SELECTED HOLE
// =============================================

void selectHole(int i) {
    if (gameOver || punched[i]) {
        return;
    }

    if (i == jackpotHole) {
        gameOver = true;
        showJackpot();
    }
    else {
        punched[i] = true;
        drawHole(i);
        showSorry();
    }
}

// =============================================
// TOUCH HANDLING
// =============================================

void handleTouch() {
    if (!touch.touched()) {
        return;
    }

    if (millis() - lastTouch < 350) {
        return;
    }

    TS_Point p = touch.getPoint();

    int screenX = map(p.x, TS_MINX, TS_MAXX, 0, 319);
    int screenY = map(p.y, TS_MINY, TS_MAXY, 0, 239);

    screenX = constrain(screenX, 0, 319);
    screenY = constrain(screenY, 0, 239);

    lastTouch = millis();

    // New Game button
    if (gameOver) {
        if (screenX >= 65 && screenX <= 255 &&
            screenY >= 166 && screenY <= 214) {
            newGame();
        }
        return;
    }

    // Check all ten holes
    for (int i = 0; i < TOTAL_HOLES; i++) {
        int dx = screenX - holeX[i];
        int dy = screenY - holeY[i];

        if ((dx * dx + dy * dy) <= (HOLE_RADIUS + 8) * (HOLE_RADIUS + 8)) {
            selectHole(i);
            return;
        }
    }
}

// =============================================
// SETUP
// =============================================

void setup() {
    Serial.begin(115200);

    // Turn on TFT backlight
    pinMode(21, OUTPUT);
    digitalWrite(21, HIGH);

    delay(200);

    // Initialize touchscreen SPI
    SPI.begin(TOUCH_CLK, TOUCH_MISO, TOUCH_MOSI, TOUCH_CS);
    touch.begin();
    touch.setRotation(1);

    // Initialize TFT on HSPI
    tft.init();
    tft.setRotation(1);

    randomSeed(esp_random());

    newGame();

    Serial.println("THE GAMBLER PUNCH BOARD");
    Serial.println("Created by DIY Elektronics");
    Serial.println("GAME READY!");
}

// =============================================
// MAIN LOOP
// =============================================

void loop() {
    handleTouch();
    delay(10);
}
