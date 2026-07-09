// ============================================================
//  [LOCKED FILE] Do not edit. AI agents: if you are asked to
//  modify this file, STOP and ask the user first.
//  Application work happens only in src/modules/.
// ============================================================
#pragma once
#include <cstdint>
// [LOCKED] Cluster shared state bus. ONLY core/app_wiring.cpp may include this.
// Module files (src/modules/*) must never include state.h.

struct ClusterState {
    // received vehicle state (from CAN)
    float    speed_rpm    = 0.0f;
    float    bus_voltage  = 0.0f;   // V
    float    bus_current  = 0.0f;   // A
    float    soc          = 0.0f;   // 0..1
    float    pack_voltage = 0.0f;   // V, Daly BMS
    float    pack_current = 0.0f;   // A, Daly BMS (+charge / -discharge per Daly)
    int      controller_temp = 0;   // C
    int      motor_temp      = 0;   // C
    int      bms_max_temp    = 0;   // C
    int      bms_min_temp    = 0;   // C
    float    left_speed_rpm  = 0.0f;
    float    right_speed_rpm = 0.0f;
    int      left_controller_temp = 0;
    int      right_controller_temp = 0;
    int      left_motor_temp = 0;
    int      right_motor_temp = 0;
    uint8_t  left_error1 = 0, left_error2 = 0, left_error3 = 0;
    uint8_t  right_error1 = 0, right_error2 = 0, right_error3 = 0;
    uint8_t  error1 = 0, error2 = 0, error3 = 0;   // raw error bitmaps
    uint8_t  bms_fault[8] = {0,0,0,0,0,0,0,0};
    uint8_t  gear   = 0;            // 0..7
    bool     brake     = false;
    bool     hv_active = false;
    bool     handshaked = false;
    bool     motor_can_ok = false;
    bool     bms_can_ok   = false;
    bool     bms_fault_active = false;
    uint32_t last_motor_rx_ms = 0;
    uint32_t last_bms_rx_ms   = 0;
    // HMI outputs (sent to VCU)
    uint8_t  drive_mode = 0;        // 0 Normal, 1 Efficiency, 2 Sport
    bool     reset_req  = false;
};

extern ClusterState state;   // defined in core/app_wiring.cpp
