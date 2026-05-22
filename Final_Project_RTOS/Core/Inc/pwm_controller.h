#ifndef PWM_CONTROLLER_H
#define PWM_CONTROLLER_H

#include "stm32f0xx.h"
#include <stdint.h>

/* Function prototypes */
void PWM_Controller_Init(void);
void PWM_SetDutyCycle(uint8_t duty_percent);

#endif /* PWM_CONTROLLER_H */
