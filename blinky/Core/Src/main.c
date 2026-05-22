/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2024 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */


//#define BASIC
#define BLINKY2
//#define BASIC_ADDRESS_BASED
//#define INPUT
//#define INPUT_SHORT
//#define COMPACT_EXTERNAL_INPUT_INTERNAL_PULLDOWN
//#define USING_HAL_BLINKY
//#define USING_HAL_W_INPUT
//#define ADC_

//#define INTERRUPT_BASIC



#ifdef BASIC

#include "main.h"
#include <stdio.h>


void delay(int n)
{
	for(int i=0; i<n; i++){
		for(int j=0; j<64000;j++)
			asm("nop");
	}
}

int main(void) {
	/**
	 * LD2 is the green LED, PA5
	 * Enable GPIO clock on Advanced High-Performance Bus (AHB)
	 * using Reset & Clock Control (RCC) register
	 * MODER 	-	Set the mode: input, output, alt function, or analog
	 * OTYPER 	- 	Set type of output pin configuration: push-pull, open-drain
	 * OSPEEDR	-	Set speed of pin:  Low speed, medium or high
	 * PUPDR	-	Set if pull up or pull down
	 */

	//LD2 is PA5 the on-board GREEN LED
	RCC ->AHBENR |= 1<<17;

	GPIOA ->MODER |= (1UL<<10);
	GPIOA ->MODER &= ~(1<<11);
	GPIOA ->OTYPER &= ~(1<<5);//
	GPIOA ->OSPEEDR &= ~(1<<10);
	GPIOA ->PUPDR &= ~ ( (1UL<<10) | (1<<11) );


	while (1) {
		GPIOA->BSRR|= (1UL<<5);	// Turn on LED ​ (set)
		delay(5);
		GPIOA->BSRR|= (1UL<<21);	// Turn off LED ​ (reset)
		delay(5);
	}
}

#endif


#ifdef BLINKY2

#include "main.h"
#include <stdio.h>


void delay(int n)
{
	for(int i=0; i<n; i++){
		for(int j=0; j<64000;j++)
			asm("nop");
	}
}

int main(void) {
	/**
	 * LD2 is the green LED, PA5
	 * Enable GPIO clock on Advanced High-Performance Bus (AHB)
	 * using Reset & Clock Control (RCC) register
	 * MODER 	-	Set the mode: input, output, alt function, or analog
	 * OTYPER 	- 	Set type of output pin configuration: push-pull, open-drain
	 * OSPEEDR	-	Set speed of pin:  Low speed, medium or high
	 * PUPDR	-	Set if pull up or pull down
	 */

	//LD2 is PA5 the on-board GREEN LED
	RCC ->AHBENR |= 1<<17;//RCC_AHBENR_GPIOAEN;



	GPIOA ->MODER |= GPIO_MODER_MODER5_0;
	GPIOA ->MODER &= ~GPIO_MODER_MODER5_1;
	GPIOA ->OTYPER &= ~GPIO_OTYPER_OT_5;
	GPIOA ->OSPEEDR &= ~GPIO_OSPEEDR_OSPEEDR5_0;
	GPIOA ->PUPDR &= ~GPIO_PUPDR_PUPDR5;

	//int i=4;
	while (1) {
		//printf("testing %d\r\n", i++);
		GPIOA->BSRR|= GPIO_BSRR_BS_5;	// Turn on LED ​ (set)
		delay(5);
		GPIOA->BSRR|= GPIO_BSRR_BR_5;	// Turn off LED ​ (reset)
		delay(5);
	}
}

#endif


#ifdef BASIC_ADDRESS_BASED

#include "main.h"
#include <stdio.h>


void delay(int n)
{
	for(int i=0; i<n; i++){
		for(int j=0; j<64000;j++)
			asm("nop");
	}
}

int main(void) {
	/**
	 * LD2 is the green LED, PA5
	 * Enable GPIO clock on Advanced High-Performance Bus (AHB)
	 * using Reset & Clock Control (RCC) register
	 * MODER 	-	Set the mode: input, output, alt function, or analog
	 * OTYPER 	- 	Set type of output pin configuration: push-pull, open-drain
	 * OSPEEDR	-	Set speed of pin:  Low speed, medium or high
	 * PUPDR	-	Set if pull up or pull down
	 */

	//LD2 is PA5 the on-board GREEN LED
	/**
	 * below, i cast the address as a pointer to a uint32_t sized register and then
	 * deference it. Note the extra starting *
	 *
	 *use the value by dereferencing it when i need to.
	 * As a contrast, mBSRR is defined as a pointer that is NOT dereferenced.
	 * Hence in use, an additional * is needed to dereference it.
	 */
#define mAHBENR 	(*(uint32_t*)(0x40021000 + 0x14))
#define mMODER 		(*(uint32_t*)(0x48000000))
#define mOTYPER 	(*(uint32_t*)(0x48000000 + 0x4))
#define mOSPEEDR 	(*(uint32_t*)(0x48000000 + 0x8))
#define mPUPDR 		(*(uint32_t*)(0x48000000 + 0xC))

#define mBSRR 		(uint32_t*)(0x48000000+0x18)


	mAHBENR |= (1<<17); //RCC ->AHBENR |= 1<<17;
	mMODER |=( 1UL<<10 ); //GPIOA ->MODER |= (1UL<<10);
	mMODER &= ~(1<<11); //GPIOA ->MODER &= ~(1<<11);
	mOTYPER &= ~(1<<5); //GPIOA ->OTYPER &= ~(1<<5);
	mOSPEEDR &= ~(1<<10); //GPIOA ->OSPEEDR &= ~(1<<10);
	mPUPDR &= ~ ( (1UL<<10) | (1<<11) ); //GPIOA ->PUPDR &= ~ ( (1UL<<10) | (1<<11) );

	while (1) {
		*mBSRR |= (1UL<<5); //GPIOA->BSRR|= (1UL<<5);	// Turn on LED ​ (set)
		delay(8);
		*mBSRR |= (1UL<<21); //GPIOA->BSRR|= (1UL<<21);	// Turn off LED ​ (reset)
		delay(1);
	}
}

#endif


#ifdef INPUT
#include "main.h"

//add PC13 as input (blue button)
//PA5 as output
/**
 * when Blue button B1 is pressed, PA5 (GREEN led goes off, when not pressed it stays on)
 */
int main(){
	//configure PA5 as output

	RCC->AHBENR|= RCC_AHBENR_GPIOAEN;		//enable A


	GPIOA->MODER |= GPIO_MODER_MODER5_0;
	GPIOA->MODER &= ~GPIO_MODER_MODER5_1;	//set for output 10

	GPIOA->OTYPER  &= ~GPIO_OTYPER_OT_5;	//keep as push pull (default)


	GPIOA->OSPEEDR &=~GPIO_OSPEEDER_OSPEEDR5_0; //set for low speed 00, (default)
	GPIOA->OSPEEDR &=~GPIO_OSPEEDER_OSPEEDR5_1;

	//pull up pull down  .//00 is neither , not relevant to output
	//GPIOA->PUPDR &= ~GPIO_PUPDR_PUPDR5;	//default, set 00 in one step
	//alt
	//GPIOA->PUPDR &= ~GPIO_PUPDR_PUPDR5_0;
	//GPIOA->PUPDR &= ~GPIO_PUPDR_PUPDR5_1;

	//use PA5
	GPIOA->BSRR |= GPIO_BSRR_BS_5;	//set bit, turns on the LED , it is active high


	//Configure  PC13 as input
	RCC->AHBENR |= RCC_AHBENR_GPIOCEN;	//activate peripheral clock

	GPIOC->MODER &= ~GPIO_MODER_MODER13_0;	//set for input (00)
	GPIOC->MODER &= ~GPIO_MODER_MODER13_1;

	//output settings are irrelevant
	//GPIOC->OTYPER  &= ~GPIO_OTYPER_OT_5;	//keep as push pull (default) [irrelevant?]

	//
	//GPIOC->OSPEEDR &=~GPIO_OSPEEDER_OSPEEDR5_0; //set for low speed 00, (default)
	//GPIOC->OSPEEDR &=~GPIO_OSPEEDER_OSPEEDR5_1;

	//pull up pull down  .//00 is neither
	GPIOC->PUPDR &= ~GPIO_PUPDR_PUPDR5;	//default, set 00 in one step
	//it is already externally pulled up

	while (1){
		if (!(GPIOC->IDR & GPIO_IDR_13)){	//has gone low
			GPIOA->BSRR |= GPIO_BSRR_BR_5;
		}else
		{
			GPIOA->BSRR |= GPIO_BSRR_BS_5;
		}
	}
}

#endif

#ifdef INPUT_SHORT
#include "main.h"

/**
 * add PC13 as input (blue button) PA5 as output
 * when Blue button B1 is pressed, PA5
 * (GREEN led goes off, when not pressed it stays on)
 */
int main(){
	//configure PA5 as output

	RCC->AHBENR|= RCC_AHBENR_GPIOAEN;		//enable A
	GPIOA->MODER |= GPIO_MODER_MODER5_0;	//set for output 10
	GPIOA->MODER &= ~GPIO_MODER_MODER5_1;
	GPIOA->OTYPER  &= ~GPIO_OTYPER_OT_5;	//keep as push pull (default)
	GPIOA->OSPEEDR &=~GPIO_OSPEEDER_OSPEEDR5_0; //set for low speed 00, (default)
	GPIOA->OSPEEDR &=~GPIO_OSPEEDER_OSPEEDR5_1;
	//use PA5
	GPIOA->BSRR |= GPIO_BSRR_BS_5;	//set bit, turns on the LED , it is active high

	//Configure  PC13 as input
	RCC->AHBENR |= RCC_AHBENR_GPIOCEN;	//activate peripheral clock
	GPIOC->MODER &= ~GPIO_MODER_MODER13_0;	//set for input (00)
	GPIOC->MODER &= ~GPIO_MODER_MODER13_1;
	//pull up pull down  .//00 is neither
	GPIOC->PUPDR &= ~GPIO_PUPDR_PUPDR5;	//default, set 00 in one step
	//it is already externally pulled up

	while (1){
		if (!(GPIOC->IDR & GPIO_IDR_13)){	//has gone low
			GPIOA->BSRR |= GPIO_BSRR_BR_5;
		}else
		{
			GPIOA->BSRR |= GPIO_BSRR_BS_5;
		}
	}
}
#endif


#ifdef COMPACT_EXTERNAL_INPUT_INTERNAL_PULLDOWN
#include "main.h"

//use external jumper to connect PC7 as input
//"2nd in gap" Labeled as D9. next pin to it is ground. Just jumper across.
//PA5 as output (GREEN LED)
/**
 * when Blue button B1 is pressed, PA5 (RED led goes off, when not pressed it stays on)
 */
int main(){
	//configure PA5 as output

	RCC->AHBENR|= RCC_AHBENR_GPIOAEN;		//enable A


	GPIOA->MODER |= GPIO_MODER_MODER5_0;
	GPIOA->MODER &= ~GPIO_MODER_MODER5_1;	//set for output 10
	GPIOA->OTYPER  &= ~GPIO_OTYPER_OT_5;	//keep as push pull (default)
	GPIOA->OSPEEDR &=~GPIO_OSPEEDER_OSPEEDR5_0; //set for low speed 00, (default)
	GPIOA->OSPEEDR &=~GPIO_OSPEEDER_OSPEEDR5_1;
	//use PA5
	GPIOA->BSRR |= GPIO_BSRR_BS_5;	//set bit, turns on the LED , it is active high

	//Configure  PC13 as input
	RCC->AHBENR |= RCC_AHBENR_GPIOCEN;	//activate peripheral clock
	GPIOC->MODER &= ~GPIO_MODER_MODER7_0;	//set for input (00)
	GPIOC->MODER &= ~GPIO_MODER_MODER7_1;
	//pull up pull down  .//set to 01 as pull up
	GPIOC->PUPDR |= GPIO_PUPDR_PUPDR7_0;
	GPIOC->PUPDR &= ~GPIO_PUPDR_PUPDR7_1;	// set 01


	while (1){
		if (!(GPIOC->IDR & GPIO_IDR_7)){	//has gone low
			GPIOA->BSRR |= GPIO_BSRR_BR_5;
		}else
		{
			GPIOA->BSRR |= GPIO_BSRR_BS_5;
		}
	}
}

#endif

#ifdef USING_HAL_BLINKY
#include "main.h"

/**
 * see p 197 of HAL manual
 *
 */

void delay(int n)
{
	for(int i=0; i<n; i++){
		for(int j=0; j<64000;j++)
			asm("nop");
	}
}
int main(){
	__HAL_RCC_GPIOA_CLK_ENABLE(); //enable the clock on GPIOA


	GPIO_InitTypeDef gpio_init={0};
	gpio_init.Pin=GPIO_PIN_5;
	gpio_init.Mode= GPIO_MODE_OUTPUT_PP;
	gpio_init.Pull= GPIO_NOPULL;
	gpio_init.Speed=GPIO_SPEED_FREQ_LOW;
	//gpio_init.Alternate		//this is irrelevant. Not set

	//actually initialize PA5
	HAL_GPIO_Init (GPIOA, &gpio_init);

	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_SET);	// turn LED ON
	while (1){
		delay(5);
		HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_RESET);	// turn LED OFF
		delay(10);
		HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_SET);	// turn LED ON
	}

}

#endif


#ifdef USING_HAL_W_INPUT
#include "main.h"

/**
 * see p 197 of HAL manual
 * If blue button B1 (PA5) is pressed, LD2 (PC13) goes off.
 *
 */

void delay(int n)
{
	for(int i=0; i<n; i++){
		for(int j=0; j<64000;j++)
			asm("nop");
	}
}
int main(){
	__HAL_RCC_GPIOA_CLK_ENABLE(); //enable the clock on GPIOA

	GPIO_InitTypeDef gpio_init={0};
	gpio_init.Pin=GPIO_PIN_5;
	gpio_init.Mode= GPIO_MODE_OUTPUT_PP;
	gpio_init.Pull= GPIO_NOPULL;
	gpio_init.Speed=GPIO_SPEED_FREQ_LOW;
	//gpio_init.Alternate		//this is irrelevant. Not set
	//actually initialize PA5
	HAL_GPIO_Init (GPIOA, &gpio_init);
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_SET);	// turn LED ON

	__HAL_RCC_GPIOC_CLK_ENABLE(); //enable the clock on GPIOC

	GPIO_InitTypeDef gpio_init2={0}; //i can reuse earlier structure if i set all values again.
	gpio_init2.Pin=GPIO_PIN_13;
	gpio_init2.Mode= GPIO_MODE_INPUT;
	gpio_init2.Pull= GPIO_PULLUP;
	HAL_GPIO_Init(GPIOC, &gpio_init2);


	while (1){
		if( !HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_13)){ //pressed
			HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_RESET);	// turn LED OFF

		}else
		{
			HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_SET);	// turn LED ON
		}
	}
}

#endif


#ifdef ADC_

//configure "PA0" as analog in
#include "main.h"

//add PC13 as input (blue button)
//PA5 as output
/**
 * when Blue button B1 is pressed, PA5 (GREEN led goes off, when not pressed it stays on)
 */
int main(){
	//configure PA5 as output

	RCC->APB2ENR|= RCC_APB2ENR_ADC1EN;	//enable ADC1


	GPIOA->MODER |= GPIO_MODER_MODER0_0;
	GPIOA->MODER |= GPIO_MODER_MODER5_1;	//set for analog 11

	//irrelevant for input
	//GPIOA->OTYPER  &= ~GPIO_OTYPER_OT_5;	//keep as push pull (default)

	//irrelevant for input
	//GPIOA->OSPEEDR &=~GPIO_OSPEEDER_OSPEEDR5_0; //set for low speed 00, (default)
	//GPIOA->OSPEEDR &=~GPIO_OSPEEDER_OSPEEDR5_1;

	//pull up pull down  .//00 is neither , not relevant to output
	GPIOA->PUPDR &= ~GPIO_PUPDR_PUPDR0;	//default, set 00 in one step
	//alt
	//GPIOA->PUPDR &= ~GPIO_PUPDR_PUPDR0_0;
	//GPIOA->PUPDR &= ~GPIO_PUPDR_PUPDR0_1;

	//use PA0
	//GPIOA->BSRR |= GPIO_BSRR_BS_5;	//set bit, turns on the LED , it is active high

	//configure the ADC itsefl
	//ADC1->CR |=ADC_CR_ADDIS;	//with this i may need to test if it has become disabled before proceeding.
	ADC1->cr &=~ADC_CR_ADEN;

	/**
	 * before proceeding, look at clock tree to see connection of ADC to clock sources.
	 */

	while (1){
		//read and display analog value
		}
}


#endif

#ifdef INTERRUPT_BASIC
#include "main.h"
void delay(int n)
{
	for(int i=0; i<n; i++){
		for(int j=0; j<64000;j++)
			asm("nop");
	}
}
int main(){
	__disable_irq();
//configure PA5 as output
RCC->AHBENR|= RCC_AHBENR_GPIOAEN;		//enable A

GPIOA->MODER |= GPIO_MODER_MODER5_0;
GPIOA->MODER &= ~GPIO_MODER_MODER5_1;	//set for output 01
GPIOA->OTYPER  &= ~GPIO_OTYPER_OT_5;	//keep as push pull (default)
GPIOA->OSPEEDR &=~GPIO_OSPEEDER_OSPEEDR5_0; //set for low speed 00, (default)
GPIOA->OSPEEDR &=~GPIO_OSPEEDER_OSPEEDR5_1;
//use PA5
GPIOA->BSRR |= GPIO_BSRR_BS_5;	//set bit, turns on the LED , it is active high

//Configure  PC13 as input
RCC->AHBENR |= RCC_AHBENR_GPIOCEN;	//activate peripheral clock
GPIOC->MODER &= ~GPIO_MODER_MODER13_0;	//set for input (00)
GPIOC->MODER &= ~GPIO_MODER_MODER13_1;
//pull up pull down  .//set to 01 as pull up
//GPIOC->PUPDR |= GPIO_PUPDR_PUPDR13_0;
//GPIOC->PUPDR &= ~GPIO_PUPDR_PUPDR13_1;	// set 01

//configuration clock for SYSCFG/EXTI
RCC->APB2ENR |= RCC_APB2ENR_SYSCFGEN;


//set up for interrupts for PC13 (actually setting up EXTICR4 (but indexing starts from 0)
SYSCFG->EXTICR[3] &=~ SYSCFG_EXTICR4_EXTI13_Msk;	//0xF0; //for #13. //NB: the index is 3 but refers to CR4
SYSCFG->EXTICR[3] |= SYSCFG_EXTICR4_EXTI13_PC;		//setting bits 7654 to 0010

//set up EXTI IMR & RTSR/FTSR (rising/falling trigger selection (see section 11.3)
EXTI->IMR |= EXTI_IMR_IM13;  //enable interrupts, Line 13 is not masked
EXTI->FTSR |= EXTI_FTSR_FT13;	//enable falling trigger for line 13
//EXTI->PR |= EXTI_PR_PIF13;

NVIC_SetPriority(EXTI4_15_IRQn, 0);	//set priority of IRQ
NVIC_EnableIRQ(EXTI4_15_IRQn);		//enable IRQs on this line
__enable_irq();				//enable system-wide IRQs



while (1){}
}

//write the handler for the IRQ
//void EXTI4_15_IRQHandler(void){
void EXTI4_15_IRQHandler(void){
	//the activity here should be quick.
	//This is illustrative, and will be refactored subsequently
	GPIOA->BSRR |= GPIO_BSRR_BS_5;
	delay(9);
	GPIOA->BSRR |= GPIO_BSRR_BR_5;
	delay(9);
	GPIOA->BSRR |= GPIO_BSRR_BS_5;
	delay(9);
	GPIOA->BSRR |= GPIO_BSRR_BR_5;
	delay(9);
	EXTI->PR |= EXTI_PR_PIF13; 	//clear pending interrupt flag

}


#endif

