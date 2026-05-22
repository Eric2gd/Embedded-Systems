
#include "main.h"
#include "keypadh.h"
#include "lcd.h"
#include "RC.h"
#include "RC_midB.h"

int main(void) {
    lcd_pins_initialised();
    lcd_init();
    keypad_initialisation();
    configure_TRANSMIT();
    initialize_onboard_LED();
    initialise_timer_interrupt();
    lcd_clear();
    lcd_gotoXY(0, 0);
    lcd_print_string("REMOTE READY");


    char key = '\0';

    while (1) {


        key = check_keypad();
        if (key != '\0') {
            lcd_clear();
            lcd_gotoXY(0, 0);
            lcd_print_string("Pressed: ");
            lcd_write_char(key);
            send_char(key); // send the command to robot
            lcd_gotoXY(0, 1);
            lcd_print_string("Sent via UART");
            delay(500);

            switch (key) {
                 case 'A':
                	 lcd_clear();
                	 lcd_gotoXY(0, 0);
                     lcd_print_string("Moving Forward");
                       break;
                 case 'B':
                	 lcd_clear();
                	 lcd_gotoXY(0, 0);
                     lcd_print_string("Moving Backward");
                         break;
                 case 'C':
                	 lcd_clear();
                	 lcd_gotoXY(0, 0);
                     lcd_print_string("Turning Left");
                         break;
                 case 'D':
                	 lcd_clear();
                	 lcd_gotoXY(0, 0);
                     lcd_print_string("Turning Right");
                         break;
                 case '1':
                	 lcd_clear();
                	 lcd_gotoXY(0, 0);
                     lcd_print_string("Rotating Axis");
                         break;
                 case '2':
                	 lcd_clear();
                	 lcd_gotoXY(0, 0);
                     lcd_print_string("Stopped");
                          break;
                 default:
                	 lcd_clear();
                	 lcd_gotoXY(0, 0);
                     lcd_print_string("Unknown Command");
                           break;
        }
    }
    }
}
