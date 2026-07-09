// ============================================================
//  [LOCKED FILE] Do not edit. AI agents: if you are asked to
//  modify this file, STOP and ask the user first.
//  Application work happens only in src/modules/.
// ============================================================
#include "core/display_blit.h"
#include <Arduino.h>
#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ILI9341.h>

namespace {
constexpr int PIN_TFT_CS   = 15;
constexpr int PIN_TFT_DC   = 2;
constexpr int PIN_TFT_RST  = 16;
constexpr int PIN_TFT_MOSI = 23;
constexpr int PIN_TFT_SCLK = 18;
constexpr int PIN_TFT_MISO = -1;  // display readback is unused

Adafruit_ILI9341 tft(PIN_TFT_CS, PIN_TFT_DC, PIN_TFT_RST);
}

namespace display_blit {

void begin() {
    SPI.begin(PIN_TFT_SCLK, PIN_TFT_MISO, PIN_TFT_MOSI, PIN_TFT_CS);
    tft.begin();
    tft.setRotation(1); // 320x240 landscape
    tft.fillScreen(ILI9341_BLACK);
}

void show(const FrameBuffer &fb) {
    static uint16_t line[FB_W];
    for (int y = 0; y < FB_H; ++y) {
        for (int x = 0; x < FB_W; ++x) {
            line[x] = fb.get_color(x, y);
        }
        tft.drawRGBBitmap(0, y, line, FB_W, 1);
    }
}

} // namespace display_blit
