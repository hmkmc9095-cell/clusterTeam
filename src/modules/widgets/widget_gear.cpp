// [FILL-IN] Edit this file. Draw your widget into the framebuffer.
#include "modules/widgets/widget_gear.h"

void widget_gear_draw(FrameBuffer &fb, int x, int y, int gear) {
    const char *label;
    switch (gear) {
        case 0: label = "N"; break;
        case 1: label = "R"; break;
        case 2: label = "D"; break;
        default: return;   // unknown -> blank
    }
    Color color = gear == 1 ? COLOR_ORANGE : gear == 2 ? COLOR_GREEN : COLOR_WHITE;
    fb_rect(fb, x, y, 48, 48, false, color);
    fb_text(fb, x + 15, y + 12, label, 3, color);
}
