/*
 * RC_midB.c
 *
 *  Created on: Nov 3, 2025
 *      Author: hp
 */

# include "main.h"

void initialize_onboard_LED(void) {
    // LD2 on PA5 (onboard LED)
    RCC->AHBENR |= RCC_AHBENR_GPIOAEN;

    GPIOA->MODER |= GPIO_MODER_MODER5_0;
    GPIOA->MODER &= ~GPIO_MODER_MODER5_1;
    GPIOA->OTYPER &= ~GPIO_OTYPER_OT_5;
    GPIOA->OSPEEDR &= ~GPIO_OSPEEDR_OSPEEDR5_0;
    GPIOA->PUPDR &= ~GPIO_PUPDR_PUPDR5;
}

void blink_onboard_LED(int num, int duration) {
    for (int i = 0; i < num; i++) {
        GPIOA->BSRR |= GPIO_BSRR_BS_5;
        delay(duration);
        GPIOA->BSRR |= GPIO_BSRR_BR_5;
        delay(duration);
    }
}

void initialise_timer_interrupt(){
	 RCC->APB1ENR |= RCC_APB1ENR_TIM14EN;
	 TIM14->PSC = 8000 - 1;         // 1ms tick
	 TIM14->ARR = 500 - 1;          // 200ms period
	 TIM14->DIER |= TIM_DIER_UIE;   // enable update interrupt
	 TIM14->CR1 |= TIM_CR1_CEN;     // start timer
	 NVIC_SetPriority(TIM14_IRQn, 2);
	 NVIC_EnableIRQ(TIM14_IRQn);
}

void TIM14_IRQHandler(void) {
    if (TIM14->SR & TIM_SR_UIF) {
        TIM14->SR &= ~TIM_SR_UIF;   // clear interrupt flag
        GPIOA->ODR ^= (1 << 5);     // toggle PA5 LED
    }
}
