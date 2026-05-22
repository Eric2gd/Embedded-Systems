#ifndef UART_CONFIG_H
#define UART_CONFIG_H

#include "stm32f0xx.h"
#include <stdint.h>

/* Power mode enumeration for system states */
typedef enum {
    MODE_NORMAL = 0,   // Normal operation
    MODE_SLEEP,        // Sleep mode
    MODE_STOP,         // Stop mode
    MODE_STANDBY       // Standby mode (requires reset to wake)
} SystemPowerMode_t;

/* Global variable for requesting a power mode change */
extern volatile SystemPowerMode_t requested_mode;

/* Initialize the UART peripheral */
void UART_Init(void);

/* Send a single character over UART */
void UART_SendChar(char c);

/* Send a null-terminated string over UART */
void UART_SendString(const char *str);

/* Send an unsigned number over UART (as ASCII characters) */
void UART_SendNumber(uint32_t num);

/* Send formatted ADC and PWM status over UART */
void UART_ADC_Status(uint16_t ldr1, uint16_t ldr2,
                     uint16_t ldr3, uint16_t avg,
                     uint8_t pwm_percent);

/* Check for incoming UART commands and update system state if needed */
void UART_Request(void);

#endif
