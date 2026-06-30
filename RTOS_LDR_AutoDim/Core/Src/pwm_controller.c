#include "pwm_controller.h"

#define PWM_FREQ 1000  // 1kHz PWM frequency
#define PWM_PERIOD ((SystemCoreClock / PWM_FREQ) - 1)

void PWM_Controller_Init(void)
{
    /* Enable TIM3 clock */
    RCC->APB1ENR |= RCC_APB1ENR_TIM3EN;

    /* Configure TIM3 for PWM */
    TIM3->PSC = 0; // No prescaler for max resolution
    TIM3->ARR = PWM_PERIOD; // Set period for 1kHz

    /* Configure channel 1 in PWM mode 1 */
    TIM3->CCMR1 &= ~TIM_CCMR1_OC1M;
    TIM3->CCMR1 |= TIM_CCMR1_OC1M_1 | TIM_CCMR1_OC1M_2; // PWM mode 1
    TIM3->CCMR1 |= TIM_CCMR1_OC1PE; // Preload enable

    /* Enable channel 1 output */
    TIM3->CCER |= TIM_CCER_CC1E;

    /* Set initial duty cycle to 0 */
    TIM3->CCR1 = 0;

    /* Enable auto-reload preload */
    TIM3->CR1 |= TIM_CR1_ARPE;

    /* Start timer */
    TIM3->CR1 |= TIM_CR1_CEN;
}

void PWM_SetDutyCycle(uint8_t duty_percent)
{
    /* Limit duty cycle to 0-100% */
    if (duty_percent > 100)
        duty_percent = 100;

    /* Calculate and set CCR value */
    uint32_t ccr_value = (PWM_PERIOD * duty_percent) / 100;
    TIM3->CCR1 = ccr_value;
}
