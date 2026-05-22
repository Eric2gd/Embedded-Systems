#ifndef SEVENSEG_H
#define SEVENSEG_H

#include "stm32f0xx.h"
#include <stdint.h>

void sevenseg_setup(void);
void sevenseg_display_char(char c);

#endif
