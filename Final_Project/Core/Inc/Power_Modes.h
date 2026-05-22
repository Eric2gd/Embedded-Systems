#ifndef POWER_MODES_H
#define POWER_MODES_H

#include "stm32f0xx.h"

// Put the MCU into low-power Sleep mode
// Wakes up from external interrupt (e.g., button)
void Sleep_Mode(void);

// Put the MCU into Stop mode for deeper power savings
// Requires reinitialization of clocks and peripherals after wake
void Stop_Mode(void);

// Put the MCU into Standby mode (lowest power)
// MCU resets on wake-up, all state lost
void Standby_Mode(void);

#endif // POWER_MODES_H
