#ifndef AVERAGE_H
#define AVERAGE_H

#include "stm32f0xx.h"

// Moving average settings
#define FILTER_SIZE  8  // Number of samples

// Moving average filter structure
typedef struct {
    uint16_t buffer[FILTER_SIZE];  // Sample storage
    uint8_t index;                 // Current position
    uint32_t sum;                  // Running total
    uint8_t filled;                // True if buffer is full once
} Average_t;

// Filter functions
void Average_Init(Average_t* filter);           // Reset filter
uint16_t Average_Update(Average_t* filter, uint16_t new_value); // Add new sample
void Average_Reset(Average_t* filter);         // Alias for init

#endif // AVERAGE_H
