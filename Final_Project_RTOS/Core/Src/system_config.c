/* system_config.c - GPIO and system initialization
 * STM32F091RC - No HAL
 */

#include "system_config.h"

void GPIO_Init(void)
{
    /* Enable GPIO clocks */
    RCC->AHBENR |= RCC_AHBENR_GPIOAEN | RCC_AHBENR_GPIOBEN | RCC_AHBENR_GPIOCEN;

    /* Configure PA0, PA1, PA2 as analog inputs for LDR1, LDR2, LDR3 */
    GPIOA->MODER |= GPIO_MODER_MODER0 | GPIO_MODER_MODER1 | GPIO_MODER_MODER2;

    /* Configure PA6 (TIM3_CH1) as alternate function for PWM output (LED) */
    GPIOA->MODER &= ~GPIO_MODER_MODER6;
    GPIOA->MODER |= GPIO_MODER_MODER6_1; // Alternate function
    GPIOA->AFR[0] |= (1 << (6 * 4)); // AF1 for TIM3

    /* Configure PA8 as output for Heartbeat LED */
    GPIOA->MODER &= ~GPIO_MODER_MODER8;
    GPIOA->MODER |= GPIO_MODER_MODER8_0; // Output
    GPIOA->OTYPER &= ~GPIO_OTYPER_OT_8; // Push-pull
    GPIOA->OSPEEDR |= GPIO_OSPEEDR_OSPEEDR8; // High speed

    /* Configure PA9 (USART1_TX) and PA10 (USART1_RX) as alternate function */
    GPIOA->MODER &= ~(GPIO_MODER_MODER9 | GPIO_MODER_MODER10);
    GPIOA->MODER |= GPIO_MODER_MODER9_1 | GPIO_MODER_MODER10_1;
    GPIOA->AFR[1] |= (1 << (1 * 4)) | (1 << (2 * 4)); // AF1 for USART1

    /* Configure PB0 as output for Buzzer/Alarm */
    GPIOB->MODER &= ~GPIO_MODER_MODER0;
    GPIOB->MODER |= GPIO_MODER_MODER0_0; // Output
    GPIOB->OTYPER &= ~GPIO_OTYPER_OT_0; // Push-pull

    /* Configure PA15 as input with pull-up for System Health button */
    GPIOA->MODER &= ~GPIO_MODER_MODER15; // Input mode
    GPIOA->PUPDR &= ~GPIO_PUPDR_PUPDR15;
    GPIOA->PUPDR |= GPIO_PUPDR_PUPDR15_0; // Pull-up

    /* Configure PA14 as input with pull-up for Shutdown button */
    GPIOA->MODER &= ~GPIO_MODER_MODER14; // Input mode
    GPIOA->PUPDR &= ~GPIO_PUPDR_PUPDR14;
    GPIOA->PUPDR |= GPIO_PUPDR_PUPDR14_0; // Pull-up

    /* Enable SYSCFG clock for EXTI */
    RCC->APB2ENR |= RCC_APB2ENR_SYSCFGEN;

    /* Configure EXTI15 for PA15 (System Health button) */
    SYSCFG->EXTICR[3] &= ~SYSCFG_EXTICR4_EXTI15;
    SYSCFG->EXTICR[3] |= SYSCFG_EXTICR4_EXTI15_PA;
    EXTI->IMR |= EXTI_IMR_MR15; // Unmask interrupt
    EXTI->FTSR |= EXTI_FTSR_TR15; // Falling edge trigger

    /* Configure EXTI14 for PA14 (Shutdown button) */
    SYSCFG->EXTICR[3] &= ~SYSCFG_EXTICR4_EXTI14;
    SYSCFG->EXTICR[3] |= SYSCFG_EXTICR4_EXTI14_PA;
    EXTI->IMR |= EXTI_IMR_MR14; // Unmask interrupt
    EXTI->FTSR |= EXTI_FTSR_TR14; // Falling edge trigger

    /* Enable EXTI4_15 interrupt in NVIC */
    NVIC_EnableIRQ(EXTI4_15_IRQn);
    NVIC_SetPriority(EXTI4_15_IRQn, 5);
}
