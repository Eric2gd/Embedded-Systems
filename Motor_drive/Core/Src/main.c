#include "m.h"

int main(void)
{
    motor_init();

    while (1)
    {
       motor_forward();
        delay_ms(250);

//       motor_reverse();
//        delay_ms(2000);
////
//        motor_left();
//        delay_ms(1500);
////
////
//       motor_right();
//       delay_ms(1500);

//
//        motor_spin();
//        delay_ms(2000);

        motor_stop();
        delay_ms(1000);
    }
}
