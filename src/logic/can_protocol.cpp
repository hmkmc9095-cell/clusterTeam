// ============================================================
//  [LOCKED FILE] Do not edit. AI agents: if you are asked to
//  modify this file, STOP and ask the user first.
//  Application work happens only in src/modules/.
// ============================================================
#include "can_protocol.h"

uint16_t torque_to_raw(float amps) {
    return (uint16_t)((amps + 3200.0f) * 10.0f + 0.5f);
}

float raw_to_torque(uint16_t raw) {
    return (float)raw / 10.0f - 3200.0f;
}

float raw_to_voltage(uint16_t raw) { return (float)raw * 0.1f; }
float raw_to_current(uint16_t raw) { return (float)raw * 0.1f - 3200.0f; }
int   raw_to_temp(uint8_t raw)     { return (int)raw - 40; }
int   raw_to_speed(uint16_t raw)   { return (int)raw - 32000; }
int   raw_to_meter_speed(uint16_t raw) { return (int)(((float)raw - 32000.0f) * 0.1f); }

uint32_t daly_request_id(uint8_t data_id) {
    return 0x18000000UL | ((uint32_t)data_id << 16) |
           ((uint32_t)SA_DALY_BMS << 8) | SA_DALY_HOST;
}

uint32_t daly_response_id(uint8_t data_id) {
    return 0x18000000UL | ((uint32_t)data_id << 16) |
           ((uint32_t)SA_DALY_HOST << 8) | SA_DALY_BMS;
}

float daly_raw_to_voltage(uint16_t raw) { return (float)raw * 0.1f; }
float daly_raw_to_current(uint16_t raw) { return ((float)raw - 30000.0f) * 0.1f; }
float daly_raw_to_soc(uint16_t raw)     { return (float)raw * 0.001f; }
int   daly_raw_to_temp(uint8_t raw)     { return (int)raw - 40; }

void encode_cluster_command(const ClusterCommand &cmd, uint8_t out[8]) {
    for (int i = 0; i < 8; i++) out[i] = 0;
    out[0] = (uint8_t)cmd.gear;         // 0=N,1=R,2=D
    out[1] = cmd.drive_mode;
    out[2] = cmd.paddock ? 0x01 : 0x00;
}
