/**
 * LCD Pin Connections
 * PA0 - RS
 * PA1 - E
 * PC0 - D0
 * PC1 - D1
 * PA4 - D2
 * PC7 - D3
 * PA5 - D4
 * PA6 - D5
 * PA7 - D6
 * PA8 - D7
 * R/W pin - GND
 *
 * Keypad pins:
 * R1 -> PA9
 * R2 -> PA10
 * R3 -> PB3
 * R4 -> PB4
 * C1 -> PB5
 * C2 -> PB10
 * C3 -> PB6
 * C4 -> PB8
 */
#include "main.h"
#include "lcd.h"
#include "keypad.h"
#include "stm32f0xx.h"

int main(void)
{
    lcd_init();
    keypad_init();

    lcd_clear();
    lcd_print_string("Press sth");

    while (1)
    {
        char key = keypad_getkey();
        if (key)
        {
            lcd_clear();
            lcd_print_string("Key pressed:");
            lcd_gotoXY(0, 1);
            char buf[2] = {key, '\0'};
            lcd_print_string(buf);
            delay_ms(300);
        }
    }
}
