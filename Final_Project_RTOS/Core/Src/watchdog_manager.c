#include "watchdog_manager.h"

void Watchdog_Init(void)
{
    /* Enable write access to IWDG registers */
    IWDG->KR = 0x5555;

    /* Set prescaler to 64 (LSI/64) */
    IWDG->PR = IWDG_PR_PR_2 | IWDG_PR_PR_1; // Prescaler = 64

    /* Set reload value for ~2 second timeout
     * LSI = 40kHz, Prescaler = 64
     * Timeout = (Reload * Prescaler) / LSI
     * 2s = (Reload * 64) / 40000
     * Reload = 1250
     */
    IWDG->RLR = 1250;

    /* Wait for registers to be updated */
    while (IWDG->SR);

    /* Start the watchdog */
    IWDG->KR = 0xCCCC;

    /* Refresh once to start */
    IWDG->KR = 0xAAAA;
}

void Watchdog_Refresh(void)
{
    /* Reload watchdog counter */
    IWDG->KR = 0xAAAA;
}
