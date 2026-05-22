#ifndef MAIN_H
#define MAIN_H

#include "stm32f0xx.h"

#define MASK(x) (1UL << (x))

// Simple delay
static inline void delay_ms(int t_ms)
{
    for (int i = 0; i < t_ms; i++)
        for (int j = 0; j < 1600; j++);
}

#endif
