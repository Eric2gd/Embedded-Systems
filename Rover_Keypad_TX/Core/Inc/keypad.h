#ifndef KEYPAD_H
#define KEYPAD_H

#include "stm32f0xx.h"

void keypad_init(void);
char keypad_getkey(void);

#endif
