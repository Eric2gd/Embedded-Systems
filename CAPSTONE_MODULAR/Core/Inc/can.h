/* ================================================================
 * can.h - CAN driver header
 * ================================================================ */

#ifndef CAN_H
#define CAN_H

#include <stdint.h>

typedef struct {
    uint32_t id;
    uint8_t  data[8];
    uint8_t  dlc;
} CAN_RxMessage;

void CAN_Init(void);
void CAN_Transmit(uint32_t ext_id, uint8_t *data, uint8_t len);
uint8_t CAN_Receive(CAN_RxMessage *msg);

#endif // CAN_H
