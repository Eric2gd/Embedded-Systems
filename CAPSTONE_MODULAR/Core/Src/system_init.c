#include "stm32f407xx.h"
#include "system_init.h"

void SystemClock_Config(void)
{
    /* ── Use internal HSI 16MHz — no external crystal needed ──
     * This is the safest option for your MYS board.
     * APB1 = 16MHz, APB2 = 16MHz                              */

    /* Make sure HSI is on and stable */
    RCC->CR |= RCC_CR_HSION;
    while (!(RCC->CR & RCC_CR_HSIRDY));

    /* Select HSI as system clock */
    RCC->CFGR &= ~RCC_CFGR_SW;
    RCC->CFGR |= RCC_CFGR_SW_HSI;
    while ((RCC->CFGR & RCC_CFGR_SWS) != RCC_CFGR_SWS_HSI);

    /* No bus prescalers — everything runs at 16MHz */
    RCC->CFGR &= ~RCC_CFGR_HPRE;   /* AHB  = 16MHz */
    RCC->CFGR &= ~RCC_CFGR_PPRE1;  /* APB1 = 16MHz */
    RCC->CFGR &= ~RCC_CFGR_PPRE2;  /* APB2 = 16MHz */

    /* Flash: 0 wait states at 16MHz */
    FLASH->ACR = FLASH_ACR_ICEN | FLASH_ACR_DCEN | FLASH_ACR_PRFTEN;
    FLASH->ACR &= ~FLASH_ACR_LATENCY;  /* 0 wait states */
}
