#ifndef PWM_CONFIG_H
#define PWM_CONFIG_H

#include "stm32f0xx.h"

// Pin assignments for PWM outputs
#define LED_PWM_PIN      8    // PA8, TIM1_CH1, used for LED brightness control
#define BUZZER_PWM_PIN   6    // PA6, TIM3_CH1, used for buzzer output (was PA9)

// PWM frequency settings
#define PWM_FREQUENCY    1000   // LED PWM frequency: 1 kHz (smooth brightness)
#define BUZZER_FREQ      2000   // Buzzer tone frequency: 2 kHz

// Initialize PWM peripherals for LED and buzzer
void PWM_Init(void);

// Set LED brightness as a percentage (0-100%)
void PWM_LED(uint8_t percent);

// Turn the buzzer on continuously
void Buzzer_On(void);

// Turn the buzzer off
void Buzzer_Off(void);

// Generate a short buzzer beep (duration in ms)
void Buzzer_Beep(uint16_t duration_ms);

#endif // PWM_CONFIG_H
