#include "gpio_driver.h"

void GPIO_Config(GPIO_TypeDef *port, uint8_t pin, uint8_t mode) {
    if (port == GPIOA) RCC->AHBENR |= RCC_AHBENR_GPIOAEN;
    else if (port == GPIOB) RCC->AHBENR |= RCC_AHBENR_GPIOBEN;
    else if (port == GPIOC) RCC->AHBENR |= RCC_AHBENR_GPIOCEN;
    else if (port == GPIOD) RCC->AHBENR |= RCC_AHBENR_GPIODEN;
    else if (port == GPIOF) RCC->AHBENR |= RCC_AHBENR_GPIOFEN;

    port->MODER &= ~(3UL << (pin * 2));

    if (mode == R_GPIO_MODE_OUTPUT) {
        port->MODER |= (1UL << (pin * 2));
    }

}

void GPIO_Write(GPIO_TypeDef *port, uint8_t pin, uint8_t value) {
    if (value) {
        port->BSRR = (1UL << pin);
    } else {
        port->BSRR = (1UL << (pin + 16));
    }
}

uint8_t GPIO_Read(GPIO_TypeDef *port, uint8_t pin) {
    return (port->IDR & (1UL << pin)) ? 1 : 0;
}
