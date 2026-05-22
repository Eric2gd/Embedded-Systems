

//#define BASIC_TIMER		//Blink LED at 1sec intervals
//#define BASIC_TIMER_INTERRUPTS
//#define BASIC_OUTPUT_COMPARE
//#define BASIC_OUTPUT_COMPARE_WITH_INTERRUPT_FOR_TIMER
#define PWM		//scope pending
//#define INPUT_CAPTURE		//ok
//#define INPUT_CAPTURE_PRINT
//#define  INPUT_CAPTURE_ULTRASONIC

#ifdef BASIC_TIMER

#include "stm32f0xx.h"

void setup_onboard_LED();
void setup_timer(void);

int main(void ){
	setup_onboard_LED();
	setup_timer();

	//blocking
	while (1){
		//blocking action
		while (!(TIM3->SR & TIM_SR_UIF)){} //block until update interrupt flag set, needs to be cleared
			GPIOA->ODR ^=(1<<5);	//toggle PA5
			TIM3->SR &= ~TIM_SR_UIF; //clear the flag. Not w1C
	}

// non blockin
//	while (1){
//			//blocking action
//			if (TIM3->CNT >= TIM3->ARR){
//				GPIOA->ODR ^=(1<<5);	//toggle PA5
//				TIM3->SR &= ~TIM_SR_UIF; //clear the flag. Not w1C
//			}
//		}
}


void setup_onboard_LED(){
	//set up green LED to be toggled.
	//LD2 is PA5 the on-board GREEN LED
	RCC ->AHBENR |= RCC_AHBENR_GPIOAEN;
	GPIOA ->MODER |= GPIO_MODER_MODER5_0;
	GPIOA ->MODER &= ~GPIO_MODER_MODER5_1;
	GPIOA ->OTYPER &= ~GPIO_OTYPER_OT_5;
	GPIOA ->OSPEEDR &= ~GPIO_OSPEEDR_OSPEEDR5_0;
	GPIOA->BRR |= GPIO_BRR_BR_5;	//clear it, turn off.
}
void setup_timer(void){
	//TIMER:
	//enable clock
	RCC->APB1ENR |= RCC_APB1ENR_TIM3EN;
	//set prescaler to 1kHz
	TIM3->PSC=8000-1;
	//set reload value	999 (every sec)
	TIM3->ARR = (1000-1);
	//start
	TIM3->CR1 |= TIM_CR1_CEN; //enabble counter/start

}

#endif

#ifdef BASIC_TIMER_INTERRUPTS
#include "stm32f0xx.h"

void setup_onboard_LED();
void setup_timer(void);

int main(void ){
	setup_onboard_LED();
	setup_timer();
	//ennpty loop
	while (1){
	}
}
void TIM3_IRQHandler (void){
	GPIOA->ODR ^=(1<<5);	//toggle PA5
	TIM3->SR &= ~TIM_SR_UIF; //clear the flag.

}

void setup_onboard_LED(){
	//set up green LED to be toggled.
	//LD2 is PA5 the on-board GREEN LED
	RCC ->AHBENR |= RCC_AHBENR_GPIOAEN;
	GPIOA ->MODER |= GPIO_MODER_MODER5_0;
	GPIOA ->MODER &= ~GPIO_MODER_MODER5_1;
	GPIOA ->OTYPER &= ~GPIO_OTYPER_OT_5;
	GPIOA ->OSPEEDR &= ~GPIO_OSPEEDR_OSPEEDR5_0;
	GPIOA->BRR |= GPIO_BRR_BR_5;	//clear it, turn off.
}
void setup_timer(void){
	//TIMER:
	//enable clock
	RCC->APB1ENR |= RCC_APB1ENR_TIM3EN;
	//set prescaler to 1kHz
	TIM3->PSC=8000-1;
	//set reload value	999 (every sec)
	TIM3->ARR = (500-1);
	//start
	TIM3->CR1 |= TIM_CR1_CEN; //enabble counter/start

	//set up interrupts
	TIM3->DIER |= TIM_DIER_UIE;
	NVIC_SetPriority(TIM3_IRQn, 2);
	NVIC_EnableIRQ(TIM3_IRQn);
	__enable_irq();
}

#endif


#ifdef BASIC_OUTPUT_COMPARE
/** no interrupts are used here
 * output compare is set to toggle.
 * Timer 3 channel 1 is mapped as an alt function to PB4N(ie D5) on the board
 * on match, a toggle occurs
 */
#include "stm32f0xx.h"
void setup_timer(void);
void setup_PB4(void);

int main(void ){
	setup_PB4();
	setup_timer();
	//ennpty loop
	while (1){
	}
}

void setup_PB4(){		//pb4 ALT1 as TIM3_ch1
	RCC ->AHBENR |= RCC_AHBENR_GPIOBEN;
	GPIOB ->MODER |= GPIO_MODER_MODER4_1;	//10 for ALT function
	GPIOB ->MODER &= ~GPIO_MODER_MODER4_0;
	GPIOB ->AFR[0] &=~ GPIO_AFRL_AFRL4_Msk;	//clear for pin 4
	GPIOB ->AFR[0] |= (1<<GPIO_AFRL_AFRL4_Pos);	//set to 0001 Alt function 1
}
void setup_timer(void){
	//enable clock
	RCC->APB1ENR |= RCC_APB1ENR_TIM3EN;
	//set prescaler to 1kHz
	TIM3->PSC=8000;
	//set reload value	999 (every sec)
	TIM3->ARR = (1000-1);

	//set up channel 1 to toggle on match
	TIM3->CCMR1 &= ~TIM_CCMR1_CC1S;	//clear to 00 -output mode
	TIM3->CCMR1  &=~TIM_CCMR1_OC1M_Msk;	//clear the 3 bits to known state
	TIM3->CCMR1 |= (TIM_CCMR1_OC1M_1 |TIM_CCMR1_OC1M_0); //set to 011 for toggle
	//TIM3->CCMR1 |= (3<<TIM_CCMR1_OC1M_Pos); //set to 011 for toggle <<an alt
	TIM3->CCR1 =(500-1); //compare value: toggle at half way point
	TIM3->CCER |= TIM_CCER_CC1E;	//enable the CC for channel 1
	//start
	TIM3->CR1 |= TIM_CR1_CEN; //enable counter/start
}
#endif


#ifdef BASIC_OUTPUT_COMPARE_WITH_INTERRUPT_FOR_TIMER
/**
 * This makes use of interrupts just for hte same of toggling the onboard LED
 * At the same time, a few moments later, on match, the external LED is toggled.
 * This is just illustrative.
 */
#include "stm32f0xx.h"

void setup_onboard_LED();
void setup_timer(void);
void setup_PB4(void);

int main(void ){
	setup_onboard_LED();
	setup_PB4();
	setup_timer();

	//ennpty loop
	while (1){
	}
}
void TIM3_IRQHandler (void){
	GPIOA->ODR ^=(1<<5);	//toggle PA5
	TIM3->SR &= ~TIM_SR_UIF; //clear the flag.

}

void setup_onboard_LED(){
	//set up green LED to be toggled.
	//LD2 is PA5 the on-board GREEN LED
	RCC ->AHBENR |= RCC_AHBENR_GPIOAEN;
	GPIOA ->MODER |= GPIO_MODER_MODER5_0;
	GPIOA ->MODER &= ~GPIO_MODER_MODER5_1;
	GPIOA ->OTYPER &= ~GPIO_OTYPER_OT_5;
	GPIOA ->OSPEEDR &= ~GPIO_OSPEEDR_OSPEEDR5_0;
	GPIOA->BRR |= GPIO_BRR_BR_5;	//clear it, turn off.
}
void setup_PB4(){		//pb4 ALT1 as TIM3_ch1
	RCC ->AHBENR |= RCC_AHBENR_GPIOBEN;
	GPIOB ->MODER |= GPIO_MODER_MODER4_1;	//10 for ALT function
	GPIOB ->MODER &= ~GPIO_MODER_MODER4_0;
	GPIOB ->AFR[0] &=~ GPIO_AFRL_AFRL4_Msk;	//clear for pin 4
	GPIOB ->AFR[0] |= (1<<GPIO_AFRL_AFRL4_Pos);	//set to 0001 Alt function 1
}
void setup_timer(void){
	//TIMER:
	//enable clock
	RCC->APB1ENR |= RCC_APB1ENR_TIM3EN;
	//set prescaler to 1kHz
	TIM3->PSC=8000;
	//set reload value	999 (every sec)
	TIM3->ARR = (1000-1);

	//set up channel 1 to toggle on match
	TIM3->CCMR1 &= ~TIM_CCMR1_CC1S;	//clear to 00 -output mode
	TIM3->CCMR1  &=~TIM_CCMR1_OC1M_Msk;	//clear the 3 bits to known state
	TIM3->CCMR1 |= (TIM_CCMR1_OC1M_1 |TIM_CCMR1_OC1M_0); //set to 011 for toggle
	//TIM3->CCMR1 |= (3<<TIM_CCMR1_OC1M_Pos); //set to 011 for toggle <<an alt
	TIM3->CCR1 =(500-1); //compare value: toggle at half way point
	TIM3->CCER |= TIM_CCER_CC1E;	//enable the CC for channel 1

	//start
	TIM3->CR1 |= TIM_CR1_CEN; //enable counter/start


	//set up interrupts
	TIM3->DIER |= TIM_DIER_UIE;
	NVIC_SetPriority(TIM3_IRQn, 2);
	NVIC_EnableIRQ(TIM3_IRQn);
	__enable_irq();
}
#endif


#ifdef PWM
#include "stm32f0xx.h"

void setup_onboard_LED();
void setup_timer(void);
void setup_PB4(void);

void delay(int ms)
{
    for (int i = 0; i < ms * 8000; i++)
        __NOP();
}

int main(void ){
	setup_onboard_LED();
	setup_PB4();
	setup_timer();

	//empty loop
	while (1){
		TIM3->CCR1 = 100;
		delay(150);
		TIM3->CCR1 = 150;
		delay(150);
		TIM3->CCR1 = 200;
		delay(150);

	}
}
void TIM3_IRQHandler (void){
	GPIOA->ODR ^=(1<<5);	//toggle PA5
	TIM3->SR &= ~TIM_SR_UIF; //clear the flag.

}

void setup_onboard_LED(){
	//set up green LED to be toggled.
	//LD2 is PA5 the on-board GREEN LED
	RCC ->AHBENR |= RCC_AHBENR_GPIOAEN;
	GPIOA ->MODER |= GPIO_MODER_MODER5_0;
	GPIOA ->MODER &= ~GPIO_MODER_MODER5_1;
	GPIOA ->OTYPER &= ~GPIO_OTYPER_OT_5;
	GPIOA ->OSPEEDR &= ~GPIO_OSPEEDR_OSPEEDR5_0;
	GPIOA->BRR |= GPIO_BRR_BR_5;	//clear it, turn off.
}
void setup_PB4(){		//pb4 ALT1 as TIM3_ch1
	RCC ->AHBENR |= RCC_AHBENR_GPIOBEN;
	GPIOB ->MODER |= GPIO_MODER_MODER4_1;	//10 for ALT function
	GPIOB ->MODER &= ~GPIO_MODER_MODER4_0;
	GPIOB ->AFR[0] &=~ GPIO_AFRL_AFRL4_Msk;	//clear for pin 4
	GPIOB ->AFR[0] |= (1<<GPIO_AFRL_AFRL4_Pos);	//set to 0001 Alt function 1
}
//void setup_timer(void){
//	//TIMER:
//	//enable clock
//	RCC->APB1ENR |= RCC_APB1ENR_TIM3EN;
//	//set prescaler to 1kHz
//	TIM3->PSC=8000-1;		//test with 80 here and 40, and 800 for  CCR1
//	//set reload value	999 (every sec)
//	TIM3->ARR = (1000-1);
//
//	//set up channel 1 for PWM
//	TIM3->CCMR1 &= ~TIM_CCMR1_CC1S;	//clear to 00 -output mode
//	TIM3->CCMR1  &=~TIM_CCMR1_OC1M_Msk;	//clear the 3 bits to known state
//	TIM3->CCMR1 |= (TIM_CCMR1_OC1M_2 | TIM_CCMR1_OC1M_1 ); //set to 110 for PWM active high
//	//TIM3->CCMR1 |= (6<<TIM_CCMR1_OC1M_Pos); //set to 110 for toggle <<an alt
//	//set to 40% duty cycle ie 400/1000
//	TIM3->CCR1 =(400-1); //compare value: toggle at 40% point. (400-1)
//	TIM3->CCER |= TIM_CCER_CC1E;	//enable the CC for channel 1
//
//	//start
//	TIM3->CR1 |= TIM_CR1_CEN; //enable counter/start
//
//
//	//set up interrupts
//	TIM3->DIER |= TIM_DIER_UIE;
//	NVIC_SetPriority(TIM3_IRQn, 2);
//	NVIC_EnableIRQ(TIM3_IRQn);
//	__enable_irq();
//}

void setup_timer(void){
    // Enable TIM3 clock
    RCC->APB1ENR |= RCC_APB1ENR_TIM3EN;

    // Prescaler = 79 , timer freq = 8MHz / 80 = 100kHz (10us per tick)
    TIM3->PSC = 79;

    // ARR = 1999, 20ms period (2000 ticks * 10us)
    TIM3->ARR = 1999;

    // PWM mode 1 on channel 1
    TIM3->CCMR1 &= ~TIM_CCMR1_CC1S; // output mode
    TIM3->CCMR1 &= ~TIM_CCMR1_OC1M;
    TIM3->CCMR1 |= (6 << TIM_CCMR1_OC1M_Pos); // PWM mode 1

    // Set compare value for desired pulse width

//    TIM3->CCR1 = 100;   // 1ms pulse
    TIM3->CCR1 = 150;   // 1.5ms pulse
//    TIM3->CCR1 = 200;     // 2ms pulse

    // Enable channel 1 output
    TIM3->CCER |= TIM_CCER_CC1E;

    // Enable counter
    TIM3->CR1 |= TIM_CR1_CEN;

	//set up interrupts ---- just
	TIM3->DIER |= TIM_DIER_UIE;
	NVIC_SetPriority(TIM3_IRQn, 2);
	NVIC_EnableIRQ(TIM3_IRQn);
	__enable_irq();
}

#endif

#ifdef INPUT_CAPTURE
/**
 * configure PB5 for input capture
 * Run in debug mode an dobserve the value g_capture_value
 * It should be a number between 0 and 999 (the captured value)
 * Because of bound, it will often be the case that overcaptuer is flagged.
 */
#include "stm32f0xx.h"
#include <stdint.h>

void setup_PB5(void);
void setup_timer(void);

volatile uint16_t g_capture_value=0;

int main(){
	setup_PB5();
	setup_timer();
	while(1){

	}
}

void setup_PB5(void){		//pb5 ALT1 as TIM3_ch2
	RCC ->AHBENR |= RCC_AHBENR_GPIOBEN;
	GPIOB ->MODER |= GPIO_MODER_MODER5_1;	//10 for ALT function
	GPIOB ->MODER &= ~GPIO_MODER_MODER5_0;
	GPIOB ->AFR[0] &=~ GPIO_AFRL_AFRL5_Msk;	//clear for pin 5
	GPIOB ->AFR[0] |= (1<<GPIO_AFRL_AFRL5_Pos);	//set to 0001 Alt function 1
}
void setup_timer(void){
	//TIMER:
	//enable clock
	RCC->APB1ENR |= RCC_APB1ENR_TIM3EN;
	//set prescaler to 1kHz
	TIM3->PSC=8000-1;
	//set reload value	999 (every sec)
	TIM3->ARR = (1000-1);


	//set up channel 1 to toggle on match
	TIM3->CCMR1 &= ~TIM_CCMR1_CC2S;		//clear to 00 (this is actualy output)
	TIM3->CCMR1 |= TIM_CCMR1_CC2S_0;	//set to 01 -input capture on T1
	//all other values default: no prescaling no, no filter
	TIM3->CCMR1  &=~TIM_CCMR1_IC2F;		//clear the 4 bits to known state. No filter
	TIM3->CCMR1 &= ~TIM_CCMR1_IC2PSC;	//clear 3 bits for precaler. No prescaler used.

	TIM3->CCER &=~(TIM_CCER_CC2NP | TIM_CCER_CC2P); //clear to 0, for rising edge. 00
	TIM3->CCER |= TIM_CCER_CC2E;	//enable the CC for channel 2

	//start
	TIM3->CR1 |= TIM_CR1_CEN; //enable counter/start


	//set up interrupts
	TIM3->DIER |= TIM_DIER_UIE;		//enable interrupts on update
	TIM3->DIER |= TIM_DIER_CC2IE;	//enable interrupts when capture occurs
	NVIC_SetPriority(TIM3_IRQn, 2);
	NVIC_EnableIRQ(TIM3_IRQn);
	__enable_irq();
}

void TIM3_IRQHandler(){

	if (TIM3->SR & TIM_SR_CC2IF){//a capture has occured
		g_capture_value=TIM3->CCR2;
		TIM3->SR &= ~TIM_SR_CC2IF;	//clear the interrupt
	}
//	if(TIM3->SR & TIM_SR_CC2OF){	//there was an overcapture
//		TIM3->SR &= ~TIM_SR_CC2OF;
//	}

	if (TIM3->SR & TIM_SR_UIF)
		TIM3->SR &=~ TIM_SR_UIF;		//clear update interrupt
}
#endif



#ifdef INPUT_CAPTURE_PRINT
/**
 * configure PB5 for input capture
 * Run normally and observe output in Termainal program.
 * It should be a number between 0 and 999 (the captured value)
 */
#include "stm32f0xx.h"
#include <stdint.h>
#include <stdio.h>

void setup_PB5(void);
void setup_timer(void);
void setup_USART2 (void);


volatile uint16_t g_capture_value=0;

int main(){
	setup_USART2();
	setup_PB5();
	setup_timer();
	printf("This will print input capture values periodically\n");
	while(1){
	}
}

void setup_PB5(void){		//pb5 ALT1 as TIM3_ch2
	RCC ->AHBENR |= RCC_AHBENR_GPIOBEN;
	GPIOB ->MODER |= GPIO_MODER_MODER5_1;	//10 for ALT function
	GPIOB ->MODER &= ~GPIO_MODER_MODER5_0;
	GPIOB ->AFR[0] &=~ GPIO_AFRL_AFRL5_Msk;	//clear for pin 5
	GPIOB ->AFR[0] |= (1<<GPIO_AFRL_AFRL5_Pos);	//set to 0001 Alt function 1
}
void setup_timer(void){
	//TIMER:
	//enable clock
	RCC->APB1ENR |= RCC_APB1ENR_TIM3EN;
	//set prescaler to 1kHz
	TIM3->PSC=8000;
	//set reload value	999 (every sec)
	TIM3->ARR = (1000-1);

	//set up channel 2 for input capture
	TIM3->CCMR1 &= ~TIM_CCMR1_CC2S;		//clear to 00 (this is actualy output)
	TIM3->CCMR1 |= TIM_CCMR1_CC2S_0;	//set to 01 -input capture on T1
	//all other values default: no prescaling no, no filter
	TIM3->CCMR1  &=~TIM_CCMR1_IC2F;		//clear the 4 bits to known state. No filter
	TIM3->CCMR1 &= ~TIM_CCMR1_IC2PSC;	//clear 3 bits for precaler. No prescaler used.
	TIM3->CCER &=~(TIM_CCER_CC2NP | TIM_CCER_CC2P); //clear to 0, for rising edge. 00
	TIM3->CCER |= TIM_CCER_CC2E;	//enable the CC for channel 2

	//start
	TIM3->CR1 |= TIM_CR1_CEN; //enable counter/start


	//set up interrupts
	TIM3->DIER |= TIM_DIER_UIE;		//enable interrupts on update
	TIM3->DIER |= TIM_DIER_CC2IE;	//enable interrupts when capture occurs
	NVIC_SetPriority(TIM3_IRQn, 2);
	NVIC_EnableIRQ(TIM3_IRQn);
	__enable_irq();
}


void TIM3_IRQHandler(){

	if (TIM3->SR & TIM_SR_CC2IF){//a capture has occured
		g_capture_value=TIM3->CCR2;
		printf("Current value of input captured is %d\n", g_capture_value);
		TIM3->SR &= ~TIM_SR_CC2IF;	//clear the interrupt
	}
	if(TIM3->SR & TIM_SR_CC2OF){	//there was an overcapture
		TIM3->SR &= ~TIM_SR_CC2OF;
		printf("over capture occurred\n");
	}

	if (TIM3->SR & TIM_SR_UIF)
		TIM3->SR &=~ TIM_SR_UIF;		//clear update interrupt
}

/**
* Setting up console printing:
* Summary: Configured USART2, overised a weak function for writing in syscalls.c
*
* 1. include stdio.h
* 2. Make a copy of the weak  in syscalls.c (the one in this program overides the weak one.
* always add \n eg printf("started\n"); --A '\n' char is needed bc printf is buffered
* to avoid the need to use \n every time, include
* setbuf(stdout, NULL) in the code
*  Note that printing floating point is disabled by default
*  Error encountered is:
* The float formatting support is not enabled, check your MCU Settings from "Project Properties > C/C++
* > Settings > Tool Settings", or add manually "-u _printf_float" in linker flags.
*
* The linker flags are set in the Miscellaneous settings
*/
void setup_USART2 (void) {
    RCC->AHBENR |= RCC_AHBENR_GPIOAEN;          /* Enable GPIOA clock */
    RCC->APB1ENR |= RCC_APB1ENR_USART2EN;    /* Enable USART2 clock */

    /* Configure PA2, PA3 for USART2 TX, RX */
    GPIOA->AFR[0] &= ~0xFF00;
    GPIOA->AFR[0] |=  0x1100;   /* alt1 for USART2 */
    GPIOA->MODER  &= ~0x00F0;
    GPIOA->MODER  |=  0x00A0;   /* enable alt. function for PA2, PA3 */

    USART2->BRR = 0x0341;       /* 9600 baud @ 8 MHz */
    USART2->CR1 = 0x000C;       /* enable Tx, Rx, 8-bit data */
    USART2->CR2 = 0x0000;       /* 1 stop bit */
    USART2->CR3 = 0x0000;       /* no flow control */
    USART2->CR1 |= 0x0001;      /* enable USART2 */
}

/* Write a character to USART2 */
int write_char (int ch) {
    while (!(USART2->ISR & 0x0080)) {}   // wait until Tx buffer empty
    USART2->TDR = (ch & 0xFF);
    return ch;
}


//overiding a weaj function syscalls.
int _write(int file, char *ptr, int len)
{
  (void)file;
  int DataIdx;

  for (DataIdx = 0; DataIdx < len; DataIdx++)
  {
    //__io_putchar(*ptr++);
	  write_char(ptr[DataIdx]);
  }
  return len;
}


#endif

#ifdef INPUT_CAPTURE_ULTRASONIC
/**
 * configure PB5 for input capture
 */
#endif

