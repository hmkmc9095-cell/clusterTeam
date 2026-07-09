// [FILL-IN] Edit this file. Draw your widget into the framebuffer.
#include "modules/widgets/widget_battery.h"

void widget_battery_draw(FrameBuffer &fb, int x, int y, int soc_pct,
                         float pack_voltage, float pack_current, bool bms_ok) {
    if (soc_pct < 0) soc_pct = 0;
    if (soc_pct > 100) soc_pct = 100;

    Color fill = COLOR_GREEN;
    if (!bms_ok) fill = COLOR_GRAY;
    else if (soc_pct < 20 || pack_voltage < 42.0f) fill = COLOR_RED;
    else if (soc_pct < 35 || pack_voltage < 46.0f) fill = COLOR_YELLOW;

    fb_text(fb, x, y, "BAT", 1, bms_ok ? COLOR_WHITE : COLOR_RED);
    fb_bar(fb, x, y + 10, 112, 18, soc_pct, fill, COLOR_WHITE);
    fb_rect(fb, x + 112, y + 14, 4, 10, true, COLOR_WHITE);

    fb_number(fb, x + 124, y + 10, soc_pct, 2, COLOR_WHITE);
    fb_text(fb, x + 124 + (soc_pct >= 100 ? 36 : soc_pct >= 10 ? 24 : 12),
            y + 18, "%", 1, COLOR_WHITE);

    if (pack_voltage > 0.1f) {
        fb_number(fb, x, y + 34, (int)(pack_voltage + 0.5f), 1, COLOR_CYAN);
        fb_text(fb, x + 18, y + 34, "V", 1, COLOR_CYAN);
    }
    if (pack_current < -0.1f || pack_current > 0.1f) {
        fb_number(fb, x + 42, y + 34, (int)(pack_current + (pack_current >= 0 ? 0.5f : -0.5f)), 1,
                  pack_current < 0 ? COLOR_ORANGE : COLOR_GREEN);
        fb_text(fb, x + 72, y + 34, "A", 1, pack_current < 0 ? COLOR_ORANGE : COLOR_GREEN);
    }
}
