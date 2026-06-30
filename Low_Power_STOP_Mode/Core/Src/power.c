#include "power.h"

void Setup_stop_mode(void)
{
    /* power interface clock */
    RCC->APB1ENR |= RCC_APB1ENR_PWREN;

    PWR->CR &= ~(PWR_CR_PDDS | PWR_CR_LPDS);

    /* clear wake flags */
    PWR->CR |= PWR_CR_CWUF;

    /* mark deep-sleep mode */
    SCB->SCR |= SCB_SCR_SLEEPDEEP_Msk;
}

