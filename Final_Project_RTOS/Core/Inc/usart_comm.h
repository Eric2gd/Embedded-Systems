#ifndef USART_COMM_H
#define USART_COMM_H

#include "stm32f0xx.h"
#include <stdint.h>
#include <stdio.h>

/* Function prototypes */
void USART_Init(void);
void USART_SendChar(char ch);
void USART_SendString(const char *str);

#endif /* USART_COMM_H */
