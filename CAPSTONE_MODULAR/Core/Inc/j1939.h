/* ================================================================
 * j1939.h - J1939 protocol utilities
 * ================================================================ */

#ifndef J1939_H
#define J1939_H

#include <stdint.h>

#define PGN_SPEED  0xFEFBUL

uint32_t J1939_ExtractPGN(uint32_t ext_id);
float J1939_DecodeSpeed(uint8_t *data);

#endif // J1939_H
