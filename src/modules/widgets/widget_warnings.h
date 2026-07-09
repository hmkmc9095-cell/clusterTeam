#pragma once
#include "framebuffer.h"
struct WarningInput {
    uint8_t error1 = 0, error2 = 0, error3 = 0;
    uint8_t left_error1 = 0, left_error2 = 0, left_error3 = 0;
    uint8_t right_error1 = 0, right_error2 = 0, right_error3 = 0;
    const uint8_t *bms_fault = nullptr;   // 8 bytes when present
    bool hv_active = false;
    bool motor_can_ok = true;
    bool bms_can_ok = true;
    bool bms_fault_active = false;
    int soc_pct = 100;
    float pack_voltage = 0.0f;
};

// Backwards-compatible generic warning call.
void widget_warnings_draw(FrameBuffer &fb, int x, int y, bool fault, bool hv);
void widget_warnings_draw(FrameBuffer &fb, int x, int y, const WarningInput &in);
