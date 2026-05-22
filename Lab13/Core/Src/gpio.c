#include "stm32f0xx.h"
#include "gpio.h"

void gpio_init(void)
{
    // enable clock for GPIOA
    RCC->AHBENR |= RCC_AHBENR_GPIOAEN;

    // PA1 = LED = output
    GPIOA->MODER &= ~(3 << (1*2));
    GPIOA->MODER |=  (1 << (1*2));

    // PA0 = button = input + pull-up
    GPIOA->MODER &= ~(3 << (0*2));
    GPIOA->PUPDR &= ~(3 << (0*2));
    GPIOA->PUPDR |=  (1 << (0*2));  // pull-up
}
