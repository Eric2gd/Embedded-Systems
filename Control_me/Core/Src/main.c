#include "main.h"

#define Seven_seg_Version

#ifdef Seven_seg_Version
#include "main.h"
#include "uart.h"
#include <motor.h>
#include "leds.h"
#include "buzzer.h"
#include "sevenseg.h"

int main(void)
{
    // --- Initialize system peripherals ---
    sevenseg_setup();        // Initialize 7-segment display
    sevenseg_display_char('R');  // Show 'o' for okay, we are READY

    uart_setup();
    drive_setup();
    leds_setup();
    buzzer_setup();
    heartbeat_timer_setup();

    // --- Idle startup state ---
    drive_stop();
    headlights_disable();
    buzzer_disable();

    while (1)
    {
        // Poll UART input (wait for remote controller commands)
        if (USART1->ISR & USART_ISR_RXNE)
        {
            char cmd = uart_receive_char();
            if (cmd < 32 || cmd > 126)
                continue;
            buzzer_pulse();
            switch (cmd)
            {
                case '2':  // Move Forward
                    drive_forward();
                    headlights_enable();
                    buzzer_disable();
                    sevenseg_display_char('F'); // 'F' = forward
                    break;

                case '8':  // Reverse
                    drive_reverse();
                    headlights_disable();
                    buzzer_enable();                 // continuous reverse tone
                    sevenseg_display_char('b');  // 'b' = back/reverse
                    break;

                case '4':  // Turn Left
                    drive_turn_left();
                    headlights_disable();
                    buzzer_disable();
                    sevenseg_display_char('L'); // 'L' = left
                    break;

                case '6':  // Turn Right
                	drive_turn_right();
                    headlights_disable();
                    buzzer_disable();
                    sevenseg_display_char('r'); // 'r' = right
                    break;

                case '5':  // Stop
                    drive_stop();
                    headlights_disable();
                    buzzer_disable();
                    sevenseg_display_char('S'); // 'S' = stopped
                    break;

                case '*':   // Self-Test mode
                    selftest();
                    sevenseg_display_char('R'); // return to "ready" symbol
                    break;

                case 'S':  // Stop
                                    drive_stop();
                                    headlights_disable();
                                    buzzer_enable();
                                    sevenseg_display_char('S'); // 'S' = stopped
                                    break;

                default:   // Unknown command
                    drive_stop();
                    headlights_disable();
                    buzzer_disable();
                    sevenseg_display_char('-'); // show '-' for unknown/error
                    break;
            }
        }
    }
}
#endif
