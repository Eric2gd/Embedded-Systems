#ifndef SYSTEM_CONFIG_H
#define SYSTEM_CONFIG_H

#include "stm32f0xx.h"
#include <stdint.h>

/* System states */
typedef enum {
    SYSTEM_ACTIVE,
    SYSTEM_STANDBY
} SystemState_t;

/* Function prototypes */
void GPIO_Init(void);

#endif /* SYSTEM_CONFIG_H */
