#include "main.h"

static void pin_out(GPIO_TypeDef* port, uint8_t pin)
{
    if (port==GPIOB) RCC->AHBENR |= RCC_AHBENR_GPIOBEN; //enable clock for port b if needed
    port->MODER &= ~(3U<<(2*pin)); //clear mode bits for this pin
    port->MODER |=  (1U<<(2*pin)); //set pin as output
}

void buzzer_setup(void)
{
    pin_out(GPIOB, 7); //make pb7 an output
    GPIOB->ODR &= ~(1U<<7); //start with buzzer off
}

void buzzer_enable(void)  { GPIOB->ODR |=  (1U<<7); }  //turn buzzer on
void buzzer_disable(void) { GPIOB->ODR &= ~(1U<<7); }  //turn buzzer off

void buzzer_pulse(void)
{
    buzzer_enable(); //short beep
    delay_ms(120);
    buzzer_disable();
}

void buzzer_pattern(void)
{
	while(1){
    buzzer_enable(); //on for 1.5s
    delay_ms(1500);
    buzzer_disable(); //off for 1.5s
    delay_ms(1500);
	}
}


void delay_ms(int t_ms) {
    for (int i = 0; i < t_ms; i++)
        for (volatile int j = 0; j < 1000; j++);
}
