// ============================================================
//  [LOCKED FILE] Do not edit. AI agents: if you are asked to
//  modify this file, STOP and ask the user first.
//  Application work happens only in src/modules/.
// ============================================================
#pragma once
#include <cstdint>
// RGB565 framebuffer + pure drawing helpers. Widgets draw into this;
// display_blit pushes it to the physical panel.

constexpr int FB_W = 320;
constexpr int FB_H = 240;

using Color = uint16_t;

constexpr Color COLOR_BLACK   = 0x0000;
constexpr Color COLOR_WHITE   = 0xFFFF;
constexpr Color COLOR_RED     = 0xF800;
constexpr Color COLOR_GREEN   = 0x07E0;
constexpr Color COLOR_BLUE    = 0x001F;
constexpr Color COLOR_YELLOW  = 0xFFE0;
constexpr Color COLOR_CYAN    = 0x07FF;
constexpr Color COLOR_MAGENTA = 0xF81F;
constexpr Color COLOR_GRAY    = 0x8410;
constexpr Color COLOR_ORANGE  = 0xFD20;
constexpr Color COLOR_NAVY    = 0x0010;

struct FrameBuffer {
    uint8_t pixels[FB_W * FB_H]; // palette index, converted to RGB565 by get_color()
    void clear(Color color = COLOR_BLACK);
    void pixel(int x, int y, Color color);
    void pixel(int x, int y, bool on);
    Color get_color(int x, int y) const;
    bool get(int x, int y) const;
};

// Primitives (implemented in framebuffer.cpp)
void fb_hline(FrameBuffer &fb, int x, int y, int w, Color color);
void fb_vline(FrameBuffer &fb, int x, int y, int h, Color color);
void fb_rect(FrameBuffer &fb, int x, int y, int w, int h, bool fill, Color color);
void fb_bar(FrameBuffer &fb, int x, int y, int w, int h, int pct,
            Color fill_color = COLOR_GREEN, Color outline_color = COLOR_WHITE);

// Backwards-compatible monochrome helpers for existing tests/callers.
void fb_hline(FrameBuffer &fb, int x, int y, int w, bool on);
void fb_vline(FrameBuffer &fb, int x, int y, int h, bool on);
void fb_rect(FrameBuffer &fb, int x, int y, int w, int h, bool fill, bool on);

// Text (font5x7.cpp + framebuffer.cpp; implemented in Task 2)
const uint8_t *font_glyph(char c);   // 7 rows, low 5 bits (bit4 = leftmost col), or nullptr
void fb_text(FrameBuffer &fb, int x, int y, const char *s, int scale,
             Color color = COLOR_WHITE);
void fb_number(FrameBuffer &fb, int x, int y, int value, int scale,
               Color color = COLOR_WHITE);
