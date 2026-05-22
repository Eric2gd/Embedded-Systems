#include "stm32f0xx.h"
#include "stopmode.h"

void stopmode_enter(void)
{
    // enable power interface
    RCC->APB1ENR |= RCC_APB1ENR_PWREN;

    // select STOP mode (low-power regulator ON)
    PWR->CR &= ~PWR_CR_PDDS;      // not standby
    PWR->CR |=  PWR_CR_LPDS;      // low-power mode

    // clear wakeup flags
    PWR->CR |= PWR_CR_CWUF;

    // enter STOP mode on WFI
    SCB->SCR |= SCB_SCR_SLEEPDEEP_Msk;

    __WFI();    // CPU sleeps here
}
