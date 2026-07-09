// ============================================================
//  [LOCKED FILE] Do not edit. AI agents: if you are asked to
//  modify this file, STOP and ask the user first.
//  Application work happens only in src/modules/.
// ============================================================
#include "core/can_bus.h"
#include <Arduino.h>
#include "driver/twai.h"
#include "can_protocol.h"
#include "state.h"

namespace can_bus {
namespace {
    constexpr uint32_t MOTOR_TIMEOUT_MS = 500;
    constexpr uint32_t BMS_TIMEOUT_MS = 2000;
    constexpr uint32_t DALY_REQUEST_PERIOD_MS = 250;

    uint32_t g_next_daly_request_ms = 0;
    uint8_t  g_daly_request_slot = 0;

    uint16_t u16_le(const uint8_t *d) {
        return (uint16_t)d[0] | ((uint16_t)d[1] << 8);
    }

    uint16_t u16_be(const uint8_t *d) {
        return ((uint16_t)d[0] << 8) | (uint16_t)d[1];
    }

    void update_motor_aggregate() {
        float l = state.left_speed_rpm;
        float r = state.right_speed_rpm;
        if (l < 0) l = -l;
        if (r < 0) r = -r;
        state.speed_rpm = (l > 0.1f && r > 0.1f) ? (l + r) * 0.5f : (l > 0.1f ? l : r);
        state.controller_temp = state.left_controller_temp > state.right_controller_temp
                                    ? state.left_controller_temp : state.right_controller_temp;
        state.motor_temp = state.left_motor_temp > state.right_motor_temp
                                    ? state.left_motor_temp : state.right_motor_temp;
        state.error1 = state.left_error1 | state.right_error1;
        state.error2 = state.left_error2 | state.right_error2;
        state.error3 = state.left_error3 | state.right_error3;
    }

    void mark_motor_rx() {
        state.motor_can_ok = true;
        state.last_motor_rx_ms = millis();
    }

    void parse_motor_part1(const twai_message_t &m, bool right, bool meter_frame) {
        float bus_v = raw_to_voltage(u16_le(&m.data[0]));
        float bus_i = raw_to_current(u16_le(&m.data[2]));
        int speed = meter_frame ? raw_to_meter_speed(u16_le(&m.data[6]))
                                : raw_to_speed(u16_le(&m.data[6]));
        if (right) state.right_speed_rpm = (float)speed;
        else       state.left_speed_rpm = (float)speed;
        state.bus_voltage = bus_v;
        state.bus_current = bus_i;
        mark_motor_rx();
        update_motor_aggregate();
    }

    void parse_motor_part2(const twai_message_t &m, bool right, bool meter_frame) {
        int controller_temp = raw_to_temp(m.data[0]);
        int motor_temp = raw_to_temp(m.data[1]);
        uint8_t status = meter_frame ? m.data[3] : m.data[2];
        uint8_t e1 = meter_frame ? m.data[4] : m.data[3];
        uint8_t e2 = meter_frame ? m.data[5] : m.data[4];
        uint8_t e3 = meter_frame ? m.data[6] : m.data[5];

        if (right) {
            state.right_controller_temp = controller_temp;
            state.right_motor_temp = motor_temp;
            state.right_error1 = e1; state.right_error2 = e2; state.right_error3 = e3;
        } else {
            state.left_controller_temp = controller_temp;
            state.left_motor_temp = motor_temp;
            state.left_error1 = e1; state.left_error2 = e2; state.left_error3 = e3;
        }

        if (meter_frame) {
            state.gear = status & 0x07;
            state.brake = (status & (1u << 3)) != 0;
            state.hv_active = (status & (1u << 7)) != 0;
        } else {
            state.hv_active = (status & 0x01) != 0;
        }

        mark_motor_rx();
        update_motor_aggregate();
    }

    void parse_daly_response(const twai_message_t &m) {
        if (m.identifier == daly_response_id(DALY_DATA_SOC_CURRENT_VOLTAGE)) {
            state.pack_voltage = daly_raw_to_voltage(u16_be(&m.data[0]));
            state.pack_current = daly_raw_to_current(u16_be(&m.data[4]));
            state.soc = daly_raw_to_soc(u16_be(&m.data[6]));
        } else if (m.identifier == daly_response_id(DALY_DATA_MIN_MAX_TEMP)) {
            state.bms_max_temp = daly_raw_to_temp(m.data[0]);
            state.bms_min_temp = daly_raw_to_temp(m.data[2]);
        } else if (m.identifier == daly_response_id(DALY_DATA_FAULT)) {
            state.bms_fault_active = false;
            for (int i = 0; i < 8; ++i) {
                state.bms_fault[i] = m.data[i];
                if (m.data[i] != 0) state.bms_fault_active = true;
            }
        } else {
            return;
        }
        state.bms_can_ok = true;
        state.last_bms_rx_ms = millis();
    }

    void send_daly_request(uint8_t data_id) {
        twai_message_t m = {};
        m.identifier = daly_request_id(data_id);
        m.extd = 1;
        m.data_length_code = 8;
        twai_transmit(&m, pdMS_TO_TICKS(5));
    }

    void service_daly_requests() {
        uint32_t now = millis();
        if ((int32_t)(now - g_next_daly_request_ms) < 0) return;
        const uint8_t ids[] = {
            DALY_DATA_SOC_CURRENT_VOLTAGE,
            DALY_DATA_MIN_MAX_TEMP,
            DALY_DATA_FAULT,
        };
        send_daly_request(ids[g_daly_request_slot]);
        g_daly_request_slot = (uint8_t)((g_daly_request_slot + 1) % (sizeof(ids) / sizeof(ids[0])));
        g_next_daly_request_ms = now + DALY_REQUEST_PERIOD_MS;
    }

    void service_timeouts() {
        uint32_t now = millis();
        if (state.last_motor_rx_ms == 0 || now - state.last_motor_rx_ms > MOTOR_TIMEOUT_MS) {
            state.motor_can_ok = false;
        }
        if (state.last_bms_rx_ms == 0 || now - state.last_bms_rx_ms > BMS_TIMEOUT_MS) {
            state.bms_can_ok = false;
        }
    }
}

void begin() {
    twai_general_config_t g = TWAI_GENERAL_CONFIG_DEFAULT(GPIO_NUM_5, GPIO_NUM_4, TWAI_MODE_NORMAL);
    twai_timing_config_t  t = TWAI_TIMING_CONFIG_250KBITS();
    twai_filter_config_t  f = TWAI_FILTER_CONFIG_ACCEPT_ALL();
    twai_driver_install(&g, &t, &f);
    twai_start();
}

void poll_rx() {
    service_daly_requests();
    twai_message_t m;
    while (twai_receive(&m, 0) == ESP_OK) {
        if (!m.extd || m.data_length_code < 8) continue;
        switch (m.identifier) {
            case CAN_ID_FB1_L:     parse_motor_part1(m, false, false); break;
            case CAN_ID_FB1_R:     parse_motor_part1(m, true,  false); break;
            case CAN_ID_FB2_L:     parse_motor_part2(m, false, false); break;
            case CAN_ID_FB2_R:     parse_motor_part2(m, true,  false); break;
            case CAN_ID_METER1_L:  parse_motor_part1(m, false, true); break;
            case CAN_ID_METER1_R:  parse_motor_part1(m, true,  true); break;
            case CAN_ID_METER2_L:  parse_motor_part2(m, false, true); break;
            case CAN_ID_METER2_R:  parse_motor_part2(m, true,  true); break;
            default:               parse_daly_response(m); break;
        }
    }
    service_timeouts();
}

void send_command(const ClusterCommand &cmd) {
    twai_message_t m = {};
    m.identifier = CAN_ID_CLUSTER_CMD; m.extd = 1; m.data_length_code = 8;
    encode_cluster_command(cmd, m.data);
    twai_transmit(&m, pdMS_TO_TICKS(5));
}

} // namespace can_bus
