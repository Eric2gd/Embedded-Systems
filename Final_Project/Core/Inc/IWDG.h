#ifndef IWDG_CONFIG_H
#define IWDG_CONFIG_H

#include "stm32f0xx.h"

// IWDG key codes
#define IWDG_KEY_RELOAD    0xAAAA  // Reload the watchdog counter
#define IWDG_KEY_ENABLE    0xCCCC  // Start the watchdog
#define IWDG_KEY_WRITE     0x5555  // Allow writing to prescaler/reload

// Initialize the independent watchdog
void IWDG_Init(void);

// Refresh (kick) the watchdog to prevent reset
void IWDG_Refresh(void);

#endif // IWDG_CONFIG_H
