#ifndef INTERRUPT_HANDLERS_H
#define INTERRUPT_HANDLERS_H

#include "stm32f0xx.h"

// Handler for button press interrupt (PC13)
void Button_EXTI_Handler(void);

#endif // INTERRUPT_HANDLERS_H
