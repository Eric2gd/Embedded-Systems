#include "main.h"

static void pin_out(GPIO_TypeDef* p, uint8_t pin)
{
    if (p==GPIOB) RCC->AHBENR |= RCC_AHBENR_GPIOBEN;
    p->MODER &= ~(3U<<(2*pin));
    p->MODER |=  (1U<<(2*pin));
}

void leds_setup(void)
{
    pin_out(GPIOB, 6); //uses pb6
    GPIOB->ODR &= ~(1U<<6);
}

void headlights_enable(void)
{
	GPIOB->ODR |=  (1U<<6);
}

void headlights_disable(void)
{
	GPIOB->ODR &= ~(1U<<6);
}
