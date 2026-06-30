#include "IWDG.h"

/**
 * Set up the Independent Watchdog to monitor system health.
 *
 * The IWDG runs independently from the CPU clock and uses the LSI oscillator.
 * Once enabled, it cannot be disabled by software, so the MCU must refresh it
 * regularly to avoid an automatic reset. This ensures recovery from hangs or software faults.
 */
void IWDG_Init(void) {
    // Turn on the low-speed internal oscillator (LSI) for the watchdog
    RCC->CSR |= (1 << 0);

    // Allow writing to IWDG registers so we can configure prescaler and reload
    IWDG->KR = IWDG_KEY_WRITE;

    // Choose a prescaler to slow down the counter; longer intervals between resets
    IWDG->PR = 6;

    // Set the counter to its maximum to give the system enough time before reset
    IWDG->RLR = 4095;

    // Wait until the hardware confirms our settings are applied
    // Add a software timeout to prevent locking if something goes wrong
    uint32_t timeout = 100000;
    while ((IWDG->SR != 0) && (timeout-- > 0));

    // Reset the counter immediately to start the timer without triggering a reset
    IWDG->KR = IWDG_KEY_RELOAD;

    // Start the watchdog; after this point, regular refresh is required
    IWDG->KR = IWDG_KEY_ENABLE;
}

/**
 * "Kick" the watchdog to let it know the system is running correctly.
 *
 * Every interval shorter than the timeout, call this function. If the MCU hangs
 * or software crashes and this is not called, the IWDG forces a system reset.
 */
void IWDG_Refresh(void) {
    IWDG->KR = IWDG_KEY_RELOAD;
}
