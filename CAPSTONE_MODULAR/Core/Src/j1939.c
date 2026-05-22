/* ================================================================
 * j1939.c - J1939 protocol utilities implementation
 * ================================================================ */

#include "j1939.h"

uint32_t J1939_ExtractPGN(uint32_t ext_id) {
    return (ext_id >> 8) & 0x3FFFFUL;
}

float J1939_DecodeSpeed(uint8_t *data) {
    /* Speed is in bytes 2 and 3, resolution 1/256 km/h */
    uint16_t raw = ((uint16_t)data[3] << 8) | data[2];
    return (float)raw * 0.00390625f;  // 1/256
}
