#ifndef ULTRASONIC_H
#define ULTRASONIC_H

#include "stm32f0xx.h"
#include <stdint.h>

void Ultrasonic_Init(void);
float Ultrasonic_Read(void);

#endif
