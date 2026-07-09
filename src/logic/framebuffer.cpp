// ============================================================
//  [LOCKED FILE] Do not edit. AI agents: if you are asked to
//  modify this file, STOP and ask the user first.
//  Application work happens only in src/modules/.
// ============================================================
#include "framebuffer.h"

namespace {
constexpr Color PALETTE[] = {
    COLOR_BLACK,
    COLOR_WHITE,
    COLOR_RED,
    COLOR_GREEN,
    COLOR_BLUE,
    COLOR_YELLOW,
    COLOR_CYAN,
    COLOR_MAGENTA,
    COLOR_GRAY,
    COLOR_ORANGE,
    COLOR_NAVY,
};

uint8_t color_index(Color color) {
    for (uint8_t i = 0; i < sizeof(PALETTE) / sizeof(PALETTE[0]); ++i) {
        if (PALETTE[i] == color) return i;
    }
    return color == COLOR_BLACK ? 0 : 1;
}
}

void FrameBuffer::clear(Color color) {
    uint8_t idx = color_index(color);
    for (int i = 0; i < FB_W * FB_H; i++) pixels[i] = idx;
}

void FrameBuffer::pixel(int x, int y, Color color) {
    if (x < 0 || x >= FB_W || y < 0 || y >= FB_H) return;   // clip
    pixels[y * FB_W + x] = color_index(color);
}

void FrameBuffer::pixel(int x, int y, bool on) {
    pixel(x, y, on ? COLOR_WHITE : COLOR_BLACK);
}

Color FrameBuffer::get_color(int x, int y) const {
    if (x < 0 || x >= FB_W || y < 0 || y >= FB_H) return COLOR_BLACK;
    uint8_t idx = pixels[y * FB_W + x];
    if (idx >= sizeof(PALETTE) / sizeof(PALETTE[0])) return COLOR_WHITE;
    return PALETTE[idx];
}

bool FrameBuffer::get(int x, int y) const {
    return get_color(x, y) != COLOR_BLACK;
}

void fb_hline(FrameBuffer &fb, int x, int y, int w, Color color) {
    for (int i = 0; i < w; i++) fb.pixel(x + i, y, color);
}

void fb_vline(FrameBuffer &fb, int x, int y, int h, Color color) {
    for (int i = 0; i < h; i++) fb.pixel(x, y + i, color);
}

void fb_rect(FrameBuffer &fb, int x, int y, int w, int h, bool fill, Color color) {
    if (w <= 0 || h <= 0) return;
    if (fill) { for (int j = 0; j < h; j++) fb_hline(fb, x, y + j, w, color); }
    else {
        fb_hline(fb, x, y, w, color); fb_hline(fb, x, y + h - 1, w, color);
        fb_vline(fb, x, y, h, color); fb_vline(fb, x + w - 1, y, h, color);
    }
}

void fb_bar(FrameBuffer &fb, int x, int y, int w, int h, int pct,
            Color fill_color, Color outline_color) {
    if (pct < 0) pct = 0;
    if (pct > 100) pct = 100;
    fb_rect(fb, x, y, w, h, false, outline_color);
    int fillw = (w - 2) * pct / 100;
    if (fillw > 0) fb_rect(fb, x + 1, y + 1, fillw, h - 2, true, fill_color);
}

void fb_hline(FrameBuffer &fb, int x, int y, int w, bool on) {
    fb_hline(fb, x, y, w, on ? COLOR_WHITE : COLOR_BLACK);
}

void fb_vline(FrameBuffer &fb, int x, int y, int h, bool on) {
    fb_vline(fb, x, y, h, on ? COLOR_WHITE : COLOR_BLACK);
}

void fb_rect(FrameBuffer &fb, int x, int y, int w, int h, bool fill, bool on) {
    fb_rect(fb, x, y, w, h, fill, on ? COLOR_WHITE : COLOR_BLACK);
}

void fb_text(FrameBuffer &fb, int x, int y, const char *s, int scale, Color color) {
    if (scale < 1) scale = 1;
    int cx = x;
    for (const char *p = s; *p; ++p) {
        const uint8_t *g = font_glyph(*p);
        if (g) {
            for (int r = 0; r < 7; r++)
                for (int c = 0; c < 5; c++)
                    if (g[r] & (0x10 >> c))
                        fb_rect(fb, cx + c * scale, y + r * scale, scale, scale, true, color);
        }
        cx += 6 * scale;   // 5px glyph + 1px spacing
    }
}

void fb_number(FrameBuffer &fb, int x, int y, int value, int scale, Color color) {
    char rev[12]; int r = 0;
    bool neg = value < 0;
    unsigned v = neg ? (unsigned)(-(long)value) : (unsigned)value;
    if (v == 0) rev[r++] = '0';
    while (v > 0) { rev[r++] = (char)('0' + v % 10); v /= 10; }
    char buf[13]; int i = 0;
    if (neg) buf[i++] = '-';
    while (r > 0) buf[i++] = rev[--r];
    buf[i] = '\0';
    fb_text(fb, x, y, buf, scale, color);
}
