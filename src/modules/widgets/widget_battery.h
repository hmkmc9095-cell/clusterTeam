#pragma once
#include "framebuffer.h"
// [FILL-IN] Draws a SOC bar + percentage at (x,y). Pure.

void widget_battery_draw(FrameBuffer &fb, int x, int y, int soc_pct,
                         float pack_voltage = 0.0f,
                         float pack_current = 0.0f,
                         bool bms_ok = true);
