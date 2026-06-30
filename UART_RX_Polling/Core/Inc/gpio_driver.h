#ifndef GPIO_DRIVER_H
#define GPIO_DRIVER_H

#include "main.h"

#define R_GPIO_MODE_INPUT  0
#define R_GPIO_MODE_OUTPUT 1

void GPIO_Config(GPIO_TypeDef *port, uint8_t pin, uint8_t mode);
void GPIO_Write(GPIO_TypeDef *port, uint8_t pin, uint8_t value);
uint8_t GPIO_Read(GPIO_TypeDef *port, uint8_t pin);

#endif
