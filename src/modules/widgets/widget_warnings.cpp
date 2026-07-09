// [FILL-IN] Edit this file. Draw your widget into the framebuffer.
#include "modules/widgets/widget_warnings.h"

void widget_warnings_draw(FrameBuffer &fb, int x, int y, bool fault, bool hv) {
    if (fault) fb_rect(fb, x,      y, 16, 16, true,  COLOR_RED);
    if (hv)    fb_rect(fb, x + 20, y, 16, 16, false, COLOR_GREEN);
}

namespace {
int text_width(const char *label) {
    int n = 0;
    while (label[n]) ++n;
    return n * 6;
}

int draw_label(FrameBuffer &fb, int x, int y, const char *label, Color color) {
    int w = text_width(label) + 6;
    if (w < 42) w = 42;
    fb_rect(fb, x, y, w, 12, true, color);
    fb_text(fb, x + 3, y + 3, label, 1, COLOR_BLACK);
    return y + 15;
}
}

void widget_warnings_draw(FrameBuffer &fb, int x, int y, const WarningInput &in) {
    int cy = y;
    if (in.hv_active) cy = draw_label(fb, x, cy, "HV ON", COLOR_GREEN);
    if (!in.motor_can_ok) cy = draw_label(fb, x, cy, "MOTOR CAN LOST", COLOR_RED);
    if (!in.bms_can_ok) cy = draw_label(fb, x, cy, "BMS CAN LOST", COLOR_RED);

    const bool over_voltage = (in.error1 & (1u << 2)) || in.pack_voltage > 58.8f;
    const bool under_voltage = (in.error1 & (1u << 3)) ||
                               (in.pack_voltage > 0.1f && in.pack_voltage < 42.0f);
    const bool controller_overheat = in.error1 & (1u << 4);
    const bool motor_overheat = in.error1 & (1u << 5);
    const bool controller_can_error = in.error3 & (1u << 4);
    const bool low_soc = in.soc_pct < 20;
    const bool left_fault = in.left_error1 || in.left_error2 || in.left_error3;
    const bool right_fault = in.right_error1 || in.right_error2 || in.right_error3;

    if (over_voltage) cy = draw_label(fb, x, cy, "OVER VOLT", COLOR_RED);
    if (under_voltage) cy = draw_label(fb, x, cy, "LOW VOLT", COLOR_RED);
    if (low_soc) cy = draw_label(fb, x, cy, "LOW BAT", COLOR_YELLOW);
    if (controller_overheat) cy = draw_label(fb, x, cy, "CTRL HOT", COLOR_RED);
    if (motor_overheat) cy = draw_label(fb, x, cy, "MOTOR HOT", COLOR_RED);
    if (controller_can_error) cy = draw_label(fb, x, cy, "MOTOR CAN ERR", COLOR_RED);
    if (left_fault) cy = draw_label(fb, x, cy, "LEFT FAULT", COLOR_ORANGE);
    if (right_fault) cy = draw_label(fb, x, cy, "RIGHT FAULT", COLOR_ORANGE);
    if (in.bms_fault_active) cy = draw_label(fb, x, cy, "BMS FAULT", COLOR_RED);
}
