/* ================================================================
 * gpio.c - GPIO driver implementation (register level)
 * Pin: PB0 (Status LED)
 * ================================================================ */

#include "stm32f407xx.h"
#include "gpio.h"

void LED_Init(void) {
    /* Enable GPIOB clock */
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOBEN;

    /* Configure PB0 as output */
    GPIOB->MODER &= ~GPIO_MODER_MODER0;
    GPIOB->MODER |= (1 << 0);  // Output mode

    /* Push-pull output */
    GPIOB->OTYPER &= ~GPIO_OTYPER_OT_0;

    /* Low speed */
    GPIOB->OSPEEDR &= ~GPIO_OSPEEDER_OSPEEDR0;

    /* No pull-up/pull-down */
    GPIOB->PUPDR &= ~GPIO_PUPDR_PUPDR0;

    /* Start with LED off */
    GPIOB->ODR &= ~GPIO_ODR_ODR_0;
}

void LED_On(void) {
    GPIOB->BSRR = GPIO_BSRR_BS_0;
}

void LED_Off(void) {
    GPIOB->BSRR = GPIO_BSRR_BR_0;
}

void LED_Toggle(void) {
    GPIOB->ODR ^= GPIO_ODR_ODR_0;
}
