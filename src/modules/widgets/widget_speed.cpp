// [FILL-IN] Edit this file. Draw your widget into the framebuffer.
#include "modules/widgets/widget_speed.h"

void widget_speed_draw(FrameBuffer &fb, int x, int y, int speed) {
    if (speed < 0) speed = 0;
    if (speed > 9999) speed = 9999;
    fb_text(fb, x, y, "RPM", 1, COLOR_CYAN);
    fb_number(fb, x, y + 14, speed, 5, COLOR_WHITE);
}
