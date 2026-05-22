#include "stm32f0xx.h"
#include "gpio.h"
#include "exti.h"
#include "stopmode.h"

int main(void)
{
    gpio_init();     // set up LED + button
    exti_init();     // set up interrupt for PA0

    // blink
    for(int i = 0; i < 1; i++)
    {
        GPIOA->ODR ^= GPIO_ODR_1;
        for(volatile int j = 0; j < 400000; j++);
    }

    // make sure LED ends off
    GPIOA->BRR = GPIO_BRR_BR_1;

    stopmode_enter();   // configure STOP mode + __WFI()

    // when we wake, PA1 must be reconfigured (STOP mode can break MODER)
    gpio_init();

    // blink forever to show wake success
    while(1)
    {
        GPIOA->ODR ^= GPIO_ODR_1;
        for(volatile int j = 0; j < 300000; j++);
    }
}
