#include "heartbeat.h"

#define MASK(x) (1UL << (x))
#define LED1_PIN 4   // PA4
#define LED2_PIN 5   // PA5

static volatile uint16_t tick = 0;  // counts in 100 ms steps

void heartbeat_timer_setup(void) {
    // --- Enable GPIOA clock ---
    RCC->AHBENR |= RCC_AHBENR_GPIOAEN;

    // --- Configure PA4 and PA5 as outputs ---
    GPIOA->MODER &= ~(3UL << (2 * LED1_PIN));
    GPIOA->MODER &= ~(3UL << (2 * LED2_PIN));
    GPIOA->MODER |=  (1UL << (2 * LED1_PIN));  // output
    GPIOA->MODER |=  (1UL << (2 * LED2_PIN));  // output

    // --- Configure TIM3 for 100 ms tick ---
    RCC->APB1ENR |= RCC_APB1ENR_TIM3EN;
    TIM3->PSC = 8000 - 1;   // 8 MHz / 8000 = 1 kHz
    TIM3->ARR = 100 - 1;    // 1 kHz / 100 = 10 Hz → 100 ms period
    TIM3->DIER |= TIM_DIER_UIE;
    TIM3->CR1  |= TIM_CR1_CEN;

    NVIC_EnableIRQ(TIM3_IRQn);
}

void TIM3_IRQHandler(void) {
    if (TIM3->SR & TIM_SR_UIF) {
        TIM3->SR &= ~TIM_SR_UIF;

        tick++;

        // LED1 (PA4) toggles every 300 ms → every 3 * 100 ms
        if (tick % 3 == 0)
            GPIOA->ODR ^= MASK(LED1_PIN);

        // LED2 (PA5) toggles every 700 ms → every 7 * 100 ms
        if (tick % 7 == 0)
            GPIOA->ODR ^= MASK(LED2_PIN);

    }
}
