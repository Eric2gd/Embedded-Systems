#include "Interrupts.h"
#include "stm32f0xx.h"
#include "PWM.h"

// Flag indicating if the system is currently in a low-power state
extern volatile uint8_t system_in_low_power;

/**
 * @brief External interrupt handler for pins 4 to 15.
 *
 * Specifically configured for PC13 (user push button).
 * This ISR wakes the system from low-power modes or provides a
 * simple status beep when the system is running normally.
 */
void EXTI4_15_IRQHandler(void) {
    // Check if the interrupt came from PC13
    if (EXTI->PR & (1 << 13)) {

        if (system_in_low_power) {
            // Short beep to indicate system wake-up from sleep/stop
            // Very brief, just enough for user feedback
            Buzzer_On();
            for (volatile uint32_t i = 0; i < 30000; i++);
            Buzzer_Off();
        }
        else {
            // Normal operation: double beep as a health/status indicator
            // Provides audible confirmation that the button was pressed
            Buzzer_On();
            for (volatile uint32_t i = 0; i < 80000; i++);
            Buzzer_Off();

            // Short pause between beeps
            for (volatile uint32_t i = 0; i < 80000; i++);

            Buzzer_On();
            for (volatile uint32_t i = 0; i < 80000; i++);
            Buzzer_Off();
        }

        // Clear the pending bit for PC13 to allow future interrupts
        EXTI->PR |= (1 << 13);
    }
}
