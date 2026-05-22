#include "main.h"
#include "sevenseg.h"

void selftest(void)
{
    sevenseg_display_char('-');
    delay_ms(300);

    // --- Headlights Test ---
    sevenseg_display_char('H');   // H = Headlights
    headlights_enable();  delay_ms(200);
    headlights_disable(); delay_ms(200);
    headlights_enable();  delay_ms(200);
    headlights_disable(); delay_ms(200);

    // --- Buzzer Test ---
    sevenseg_display_char('b');
    buzzer_pulse();
    delay_ms(300);

    // --- Driving in various directions ---
    sevenseg_display_char('F');   // Forward
    drive_forward();
    delay_ms(400);
    drive_stop();
    delay_ms(150);

    sevenseg_display_char('b');   // Reverse
    drive_reverse();
    buzzer_enable();
    delay_ms(400);
    buzzer_disable();
    drive_stop();
    delay_ms(150);

    sevenseg_display_char('L');   // Left
    drive_turn_left();
    delay_ms(300);

    sevenseg_display_char('r');   // Right
    drive_turn_right();
    delay_ms(300);

    drive_stop();

    // --- Finish test ---
    sevenseg_display_char('R');   // display o = Self-test OK
    delay_ms(700);

    sevenseg_display_char('-');   // Ready state (idle)
}
