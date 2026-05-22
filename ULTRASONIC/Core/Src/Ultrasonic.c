#include "ultrasonic.h"
#include <stdio.h>

volatile uint16_t capture_rising = 0;
volatile uint16_t capture_falling = 0;
volatile uint8_t capture_complete = 0;

void Ultrasonic_Init(void) {
    /* Enable peripheral clocks */
    RCC->AHBENR |= RCC_AHBENR_GPIOBEN;
    RCC->APB1ENR |= RCC_APB1ENR_TIM3EN;

    /* ---------- Configure PB4 (TIM3_CH1) as Output Compare for TRIG ---------- */
    GPIOB->MODER &= ~(GPIO_MODER_MODER4);      // clear both bits
    GPIOB->MODER |= GPIO_MODER_MODER4_1;       // Alternate function mode
    GPIOB->AFR[0] &= ~(GPIO_AFRL_AFRL4_Msk);
    GPIOB->AFR[0] |= (1 << GPIO_AFRL_AFRL4_Pos); // AF1 = TIM3_CH1

    /* ---------- Configure PB5 (TIM3_CH2) as Input Capture for ECHO ---------- */
    GPIOB->MODER &= ~(GPIO_MODER_MODER5);
    GPIOB->MODER |= GPIO_MODER_MODER5_1;       // Alternate function mode
    GPIOB->AFR[0] &= ~(GPIO_AFRL_AFRL5_Msk);
    GPIOB->AFR[0] |= (1 << GPIO_AFRL_AFRL5_Pos); // AF1 = TIM3_CH2

    /* ---------- Configure TIM3 ---------- */
    TIM3->PSC = 8 - 1;        // 8 MHz / 8 = 1 MHz → 1 µs per tick
    TIM3->ARR = 0xFFFF;       // Max range (for long pulses)

    /* --- Channel 1: Output Compare (Toggle mode) --- */
    TIM3->CCMR1 &= ~TIM_CCMR1_OC1M;
    TIM3->CCMR1 |= (TIM_CCMR1_OC1M_1 | TIM_CCMR1_OC1M_0); // toggle output
    TIM3->CCMR1 &= ~TIM_CCMR1_CC1S;                       // CC1 as output
    TIM3->CCER |= TIM_CCER_CC1E;                          // enable CH1 output
    TIM3->CCR1 = 10;                                      // trigger at 10 µs

    /* --- Channel 2: Input Capture --- */
    TIM3->CCMR1 &= ~TIM_CCMR1_CC2S;
    TIM3->CCMR1 |= TIM_CCMR1_CC2S_0;      // CC2 maps to TI2
    TIM3->CCMR1 &= ~TIM_CCMR1_IC2F;       // no input filter
    TIM3->CCER &= ~(TIM_CCER_CC2P | TIM_CCER_CC2NP); // rising edge
    TIM3->CCER |= TIM_CCER_CC2E;          // enable capture

    /* Enable interrupt for capture */
    TIM3->DIER |= TIM_DIER_CC2IE;
    NVIC_EnableIRQ(TIM3_IRQn);

    /* Enable timer */
    TIM3->CR1 |= TIM_CR1_CEN;
}

void TIM3_IRQHandler(void) {
    if (TIM3->SR & TIM_SR_CC2IF) {
        static uint8_t rising_captured = 0;

        if (!rising_captured) {
            capture_rising = TIM3->CCR2;
            TIM3->CCER |= TIM_CCER_CC2P;     // next capture: falling edge
            rising_captured = 1;
        } else {
            capture_falling = TIM3->CCR2;
            TIM3->CCER &= ~TIM_CCER_CC2P;    // back to rising edge next time
            capture_complete = 1;
            rising_captured = 0;
        }

        TIM3->SR &= ~TIM_SR_CC2IF;           // clear interrupt flag
    }
}

float Ultrasonic_Read(void) {
    uint32_t duration;

    capture_complete = 0;

    /* Generate 10 µs TRIG pulse using OC toggle */
    TIM3->CNT = 0;
    TIM3->CCR1 = 10;  // toggle after 10 µs
    TIM3->EGR |= TIM_EGR_CC1G;  // force output compare event

    /* Wait for echo pulse capture to complete */
    while (!capture_complete);

    if (capture_falling >= capture_rising)
        duration = capture_falling - capture_rising;
    else
        duration = (0xFFFF - capture_rising) + capture_falling;

    /* Convert time (µs) → distance (cm) */
    return duration * 0.0343f / 2.0f;
}
