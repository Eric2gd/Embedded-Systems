#ifndef ADC_H
#define ADC_H

#include "stm32f0xx.h"
#include "Average.h"

// ADC channels assigned to the LDR sensors
#define ch_ldr1    0    // LDR1 connected to PA0
#define ch_ldr2    1    // LDR2 connected to PA1
#define ch_ldr3    4    // LDR3 connected to PA4

#define ch_ADC_num  3   // Number of channels used

// DMA-updated ADC readings
extern volatile uint16_t ADC_Values[ch_ADC_num];

// Setup and start the ADC
void ADC_Init(void);
void ADC_Start(void);

// Get the latest raw values
uint16_t LDR1_ADC(void);
uint16_t LDR2_ADC(void);
uint16_t LDR3_ADC(void);
uint16_t Average_ADC(void);

// Setup moving average filters
void ADC_Filters_Init(void);
void ADC_Update_Filters(void);

// Access the filtered values
uint16_t LDR1_smooth_ADC(void);
uint16_t LDR2_smooth_ADC(void);
uint16_t LDR3_smooth_ADC(void);
uint16_t Average_smooth_ADC(void);

#endif // ADC_H
