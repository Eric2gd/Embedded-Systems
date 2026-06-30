#include "ADC.h"

// Stores the latest ADC conversion results (DMA writes here)
volatile uint16_t ADC_Values[ch_ADC_num] = {0, 0, 0};

// Average filters for each LDR channel
static Average_t filter_ldr1;
static Average_t filter_ldr2;
static Average_t filter_ldr3;

// Stores filtered values for easy access
static uint16_t ldr1_filtered = 0;
static uint16_t ldr2_filtered = 0;
static uint16_t ldr3_filtered = 0;

// Initialize ADC and DMA for 3 channels (PA0, PA1, PA4)
void ADC_Init(void) {
    // Enable clocks for GPIOA, DMA1, and ADC
    RCC->AHBENR |= (1<<17);  // GPIOA
    RCC->AHBENR |= (1<<0);   // DMA1
    RCC->APB2ENR |= (1<<9);  // ADC

    // Set PA0, PA1, PA4 to analog mode
    GPIOA->MODER |= (1<<0) | (1<<1);  // PA0
    GPIOA->MODER |= (1<<2) | (1<<3);  // PA1
    GPIOA->MODER |= (1<<8) | (1<<9);  // PA4

    // Configure DMA1 Channel 1 for circular ADC transfers
    DMA1_Channel1->CCR &= ~(1<<0);         // Disable DMA
    while(DMA1_Channel1->CCR & (1<<0));   // Wait until disabled
    DMA1_Channel1->CPAR = (uint32_t)(&(ADC1->DR));  // Peripheral address
    DMA1_Channel1->CMAR = (uint32_t)(ADC_Values);   // Memory address
    DMA1_Channel1->CNDTR = ch_ADC_num;                // Number of items
    DMA1_Channel1->CCR = 0;  // Clear previous config
    DMA1_Channel1->CCR |= (1<<7) | (1<<10) | (1<<8) | (1<<5); // Circular, 16-bit, memory increment
    DMA1_Channel1->CCR |= (1<<0);  // Enable DMA

    // Calibrate ADC
    if(ADC1->CR & (1<<0)) {  // If ADC enabled
        ADC1->CR |= (1<<1);  // Disable ADC
        while(ADC1->CR & (1<<0));
    }
    ADC1->CR |= (1<<31);  // Start calibration
    while(ADC1->CR & (1<<31));

    // Configure ADC: continuous mode, DMA enabled
    ADC1->CFGR2 &= ~((1<<30) | (1<<31));  // HSI14 clock
    ADC1->CFGR1 = 0;
    ADC1->CFGR1 |= (1<<0) | (1<<1) | (1<<13);

    // Select ADC channels to read
    ADC1->CHSELR = 0;
    ADC1->CHSELR |= (1<<ch_ldr1) | (1<<ch_ldr2) | (1<<ch_ldr3);

    // Set sample time (longer for stability)
    ADC1->SMPR |= (1<<0) | (1<<1) | (1<<2);

    // Enable ADC and wait for it to be ready
    ADC1->ISR |= (1<<0);  // Clear ADRDY
    ADC1->CR |= (1<<0);   // Enable ADC
    while(!(ADC1->ISR & (1<<0)));
}

// Start ADC conversions
void ADC_Start(void) {
    ADC1->CR |= (1<<2);  // Start conversion
}

// Return raw ADC values for each LDR
uint16_t LDR1_ADC(void) { return ADC_Values[0]; }
uint16_t LDR2_ADC(void) { return ADC_Values[1]; }
uint16_t LDR3_ADC(void) { return ADC_Values[2]; }

// Return average of all 3 raw ADC channels
uint16_t Average_ADC(void) {
    uint32_t sum = ADC_Values[0] + ADC_Values[1] + ADC_Values[2];
    return (uint16_t)(sum / 3);
}

// Initialize the smoothing filters for each LDR
void ADC_Filters_Init(void) {
    Average_Init(&filter_ldr1);
    Average_Init(&filter_ldr2);
    Average_Init(&filter_ldr3);
}

// Update filters with latest ADC readings
// Should be called periodically (e.g., every 100 ms)
void ADC_Update_Filters(void) {
    ldr1_filtered = Average_Update(&filter_ldr1, ADC_Values[0]);
    ldr2_filtered = Average_Update(&filter_ldr2, ADC_Values[1]);
    ldr3_filtered = Average_Update(&filter_ldr3, ADC_Values[2]);
}

// Return filtered values for each LDR
uint16_t LDR1_smooth_ADC(void) { return ldr1_filtered; }
uint16_t LDR2_smooth_ADC(void) { return ldr2_filtered; }
uint16_t LDR3_smooth_ADC(void) { return ldr3_filtered; }

// Return average of filtered LDR values
uint16_t Average_smooth_ADC(void) {
    uint32_t sum = ldr1_filtered + ldr2_filtered + ldr3_filtered;
    return (uint16_t)(sum / 3);
}
