#ifndef FILTER_H
#define FILTER_H

#include <stdint.h>

#define FILTER_SIZE 8  // 8-sample moving average

/* Function prototypes */
void Filter_Init(void);
uint16_t Filter_Update(uint8_t channel, uint16_t new_value);

#endif /* FILTER_H */
