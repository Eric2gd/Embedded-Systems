#ifndef HEARTBEAT_H
#define HEARTBEAT_H

#include "stm32f0xx.h"
#include "FreeRTOS.h"
#include "task.h"

/* Function prototypes */
void Heartbeat_Init(void);
void Heartbeat_DoBeat(void);

#endif /* HEARTBEAT_H */
