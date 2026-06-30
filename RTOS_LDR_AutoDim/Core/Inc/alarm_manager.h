#ifndef ALARM_MANAGER_H
#define ALARM_MANAGER_H

#include "stm32f0xx.h"
#include "FreeRTOS.h"
#include "task.h"

/* Function prototypes */
void Alarm_Init(void);
void Alarm_Trigger(void);
void Alarm_BeepTwice(void);

#endif /* ALARM_MANAGER_H */
