#ifndef ADC_MANAGER_H
#define ADC_MANAGER_H

#include "stm32f0xx.h"
#include <stdint.h>

/* ADC channel definitions */
#define ADC_CHANNEL_0  0  // PA0 - LDR1
#define ADC_CHANNEL_1  1  // PA1 - LDR2
#define ADC_CHANNEL_2  2  // PA2 - LDR3

/* Function prototypes */
void ADC_Manager_Init(void);
uint16_t ADC_ReadChannel(uint8_t channel);

#endif /* ADC_MANAGER_H */
