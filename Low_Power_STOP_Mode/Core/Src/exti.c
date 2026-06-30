#include "stm32f0xx.h"
#include "exti.h"

void exti_init(void)
{
    // enable system config controller (for EXTI routing)
    RCC->APB2ENR |= RCC_APB2ENR_SYSCFGEN;

    // map EXTI0 to PA0
    SYSCFG->EXTICR[0] &= ~SYSCFG_EXTICR1_EXTI0;

    // unmask interrupt line 0
    EXTI->IMR |= EXTI_IMR_IM0;

    // trigger on falling edge (button press)
    EXTI->FTSR |= EXTI_FTSR_FT0;

    // enable EXTI0_1 interrupt
    NVIC_EnableIRQ(EXTI0_1_IRQn);
}

void EXTI0_1_IRQHandler(void)
{
    if(EXTI->PR & EXTI_PR_PIF0)
        EXTI->PR = EXTI_PR_PIF0;   // clear flag
}
