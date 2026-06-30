#ifndef GPIO_CONFIG_H
#define GPIO_CONFIG_H

#include "stm32f0xx.h"

// Pin assignments
#define HEARTBEAT_LED_PIN    5    // PA5
#define HEALTH_BUTTON_PIN    13   // PC13

// GPIO setup and control functions
void GPIO_Init(void);                  // Initialize LED and button pins
void GPIO_Button_Interrupt_Init(void); // Set up button interrupt
void Heartbeat_Toggle(void);           // Toggle LED state
void Heartbeat_On(void);               // Turn LED on
void Heartbeat_Off(void);              // Turn LED off
uint8_t Health_Button(void);           // Read button state (1 = pressed)
void Button_Interrupt(void);           // Configure EXTI for button

#endif // GPIO_CONFIG_H
