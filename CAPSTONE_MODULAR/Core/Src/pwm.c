#include "stm32f407xx.h"
#include "pwm.h"

#define PWM_PERIOD  999

void PWM_Init(void)
{
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;
    RCC->APB1ENR |= RCC_APB1ENR_TIM3EN;
    (void)RCC->APB1ENR;

    /* PA6 → AF2 (TIM3_CH1) */
    GPIOA->MODER  &= ~GPIO_MODER_MODER6;
    GPIOA->MODER  |=  (2UL << 12);
    GPIOA->AFR[0] &= ~(0xFUL << 24);
    GPIOA->AFR[0] |=  (2UL   << 24);
    GPIOA->OSPEEDR |= (3UL << 12);
    GPIOA->PUPDR  &= ~GPIO_PUPDR_PUPDR6;

    /* ── Timer for 1kHz PWM @ 16MHz ──
     * PSC=15 → 16MHz/16 = 1MHz tick
     * ARR=999 → 1MHz/1000 = 1kHz PWM */
    TIM3->PSC   = 15;       /* 16MHz/(15+1) = 1MHz  */
    TIM3->ARR   = PWM_PERIOD;
    TIM3->CCR1  = 0;

    /* PWM mode 1, preload enable */
    TIM3->CCMR1 &= ~TIM_CCMR1_OC1M;
    TIM3->CCMR1 |=  (6UL << 4);
    TIM3->CCMR1 |=  TIM_CCMR1_OC1PE;

    TIM3->CCER |= TIM_CCER_CC1E;
    TIM3->CR1  |= TIM_CR1_ARPE;
    TIM3->CR1  |= TIM_CR1_CEN;
}

void PWM_SetDuty(float duty)
{
    if (duty < 0.0f) duty = 0.0f;
    if (duty > 1.0f) duty = 1.0f;
    TIM3->CCR1 = (uint32_t)(duty * (float)PWM_PERIOD);
}
