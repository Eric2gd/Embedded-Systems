/* power_modes.c */
#include "Power_Modes.h"

#include "stm32f0xx.h"

/*
 * Temporarily disables the SysTick interrupt so it does not
 * generate periodic wake-ups while the CPU is in a low-power state.
 * This ensures that only external events (e.g., PC13 interrupt)
 * can bring the system out of sleep.
 */
static inline void Pause_Tick(void) {
    SysTick->CTRL &= ~SysTick_CTRL_TICKINT_Msk;
}

/*
 * Re-enables the SysTick interrupt after waking up so that
 * the RTOS scheduler and time-based services resume normal operation.
 */
static inline void Resume_Tick(void) {
    SysTick->CTRL |= SysTick_CTRL_TICKINT_Msk;
}

/*
 * Places the MCU into Sleep mode, where the CPU clock is stopped
 * but peripherals continue running. Execution resumes immediately
 * after an interrupt without requiring reinitialization.
 */
void Sleep_Mode(void) {

	Pause_Tick();                 // avoid periodic timer interrupts during sleep

    SCB->SCR &= ~(1<<2);          // configure core for shallow sleep, not deep sleep

    __WFI();                      // halt CPU until an interrupt occurs

    Resume_Tick();                // restore SysTick for normal task scheduling
}

/*
 * Places the MCU into Stop mode, significantly reducing power
 * consumption by halting clocks while retaining SRAM and register state.
 * System execution resumes after wake-up, but clocks must be restored.
 */
void Stop_Mode(void) {

    Pause_Tick();                // prevent SysTick from waking the MCU prematurely

    RCC->APB1ENR |= RCC_APB1ENR_PWREN;  // enable power control interface

    PWR->CR &= ~(1<<1);           // select Stop mode instead of Standby
    PWR->CR |=  (1<<0);           // enable low-power regulator operation

    SCB->SCR |= (1<<2);           // inform the core that a deep sleep is requested

    __WFI();                      // enter Stop mode and wait for external wake-up

    SCB->SCR &= ~(1<<2);          // clear deep-sleep configuration after wake

    Resume_Tick();                // resume system timing and RTOS operation
}

/*
 * Places the MCU into Standby mode, the lowest-power state available.
 * Almost all internal state is lost and the MCU performs a full reset
 * when it wakes up, similar to a power-on reset.
 */
void Standby_Mode(void) {

	Pause_Tick();                // stop SysTick since execution will not resume normally

    RCC->APB1ENR |= RCC_APB1ENR_PWREN;  // enable access to power control registers

    PWR->CR |= (1<<2);            // clear any pending wake-up flags
    PWR->CR |= (1<<1);            // select Standby mode as the target power state

    SCB->SCR |= (1<<2);           // deep sleep is mandatory for Standby entry

    __WFI();                      // enter Standby; system resets on wake-up
}
