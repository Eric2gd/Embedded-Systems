/*
 * keypadc.c
 *
 *  Created on: Oct 7, 2025
 *      Author: hp
 */

#include "main.h"
#include <stdint.h>
#include "lcd.h"


void keypad_initialisation(){
	RCC -> AHBENR |= RCC_AHBENR_GPIOAEN;
		RCC -> AHBENR |= RCC_AHBENR_GPIOBEN;
		RCC -> AHBENR |= RCC_AHBENR_GPIOCEN;
		//OUTPUT PINS
		GPIOC ->MODER |= GPIO_MODER_MODER10_0;
		GPIOC ->MODER &= ~GPIO_MODER_MODER10_1;
		GPIOC ->OTYPER &= ~GPIO_OTYPER_OT_10;
		GPIOC ->OSPEEDR &= ~ GPIO_OSPEEDR_OSPEEDR10;

		GPIOC ->MODER |= GPIO_MODER_MODER12_0;
		GPIOC ->MODER &= ~GPIO_MODER_MODER12_1;
		GPIOC ->OTYPER &= ~GPIO_OTYPER_OT_12;
		GPIOC ->OSPEEDR &= ~ GPIO_OSPEEDR_OSPEEDR12;

		GPIOC ->MODER |= GPIO_MODER_MODER11_0;
		GPIOC ->MODER &= ~GPIO_MODER_MODER11_1;
		GPIOC ->OTYPER &= ~GPIO_OTYPER_OT_11;
		GPIOC ->OSPEEDR &= ~ GPIO_OSPEEDR_OSPEEDR11;

		GPIOA ->MODER |= GPIO_MODER_MODER8_0;
		GPIOA ->MODER &= ~GPIO_MODER_MODER8_1;
		GPIOA ->OTYPER &= ~GPIO_OTYPER_OT_8;
		GPIOA ->OSPEEDR &= ~ GPIO_OSPEEDR_OSPEEDR8;

		//INPUT PINS
		GPIOA ->MODER &= ~GPIO_MODER_MODER1_0;
		GPIOA ->MODER &= ~GPIO_MODER_MODER1_1;
		GPIOA ->OTYPER &= ~GPIO_OTYPER_OT_1;
		GPIOA ->PUPDR |= GPIO_PUPDR_PUPDR1_0;
		GPIOA ->PUPDR &= ~GPIO_PUPDR_PUPDR1_1;
		GPIOA ->OSPEEDR &= ~ GPIO_OSPEEDR_OSPEEDR1;

		GPIOA ->MODER &= ~GPIO_MODER_MODER4_0;
		GPIOA ->MODER &= ~GPIO_MODER_MODER4_1;
		GPIOA ->OTYPER &= ~GPIO_OTYPER_OT_4;
		GPIOA ->PUPDR |= GPIO_PUPDR_PUPDR4_0;
		GPIOA ->PUPDR &= ~GPIO_PUPDR_PUPDR4_1;
		GPIOA ->OSPEEDR &= ~ GPIO_OSPEEDR_OSPEEDR4;

		GPIOB ->MODER &= ~GPIO_MODER_MODER7_0;
		GPIOB ->MODER &= ~GPIO_MODER_MODER7_1;
		GPIOB ->OTYPER &= ~GPIO_OTYPER_OT_7;
		GPIOB ->PUPDR |= GPIO_PUPDR_PUPDR7_0;
		GPIOB ->PUPDR &= ~GPIO_PUPDR_PUPDR7_1;
		GPIOB ->OSPEEDR &= ~ GPIO_OSPEEDR_OSPEEDR7;

		GPIOC ->MODER &= ~GPIO_MODER_MODER13_0;
		GPIOC ->MODER &= ~GPIO_MODER_MODER13_1;
		GPIOC ->OTYPER &= ~GPIO_OTYPER_OT_13;
		GPIOC ->PUPDR |= GPIO_PUPDR_PUPDR13_0;
		GPIOC ->PUPDR &= ~GPIO_PUPDR_PUPDR13_1;
		GPIOC ->OSPEEDR &= ~ GPIO_OSPEEDR_OSPEEDR13;

}




void row1on(){
	GPIOC ->BSRR |= GPIO_BSRR_BR_10;
	GPIOC ->BSRR |= GPIO_BSRR_BS_12;
	GPIOC ->BSRR |= GPIO_BSRR_BS_11;
	GPIOA ->BSRR |= GPIO_BSRR_BS_8;
}

void row2on(){
	GPIOC ->BSRR |= GPIO_BSRR_BS_10;
	GPIOC ->BSRR |= GPIO_BSRR_BR_12;
	GPIOC ->BSRR |= GPIO_BSRR_BS_11;
	GPIOA ->BSRR |= GPIO_BSRR_BS_8;
	}


void row3on(){
	GPIOC ->BSRR |= GPIO_BSRR_BS_10;
	GPIOC ->BSRR |= GPIO_BSRR_BS_12;
	GPIOC ->BSRR |= GPIO_BSRR_BR_11;
	GPIOA ->BSRR |= GPIO_BSRR_BS_8;

}

void row4on(){
	GPIOC ->BSRR |= GPIO_BSRR_BS_10;
	GPIOC ->BSRR |= GPIO_BSRR_BS_12;
	GPIOC ->BSRR |= GPIO_BSRR_BS_11;
	GPIOA ->BSRR |= GPIO_BSRR_BR_8;
}



uint8_t read_columns(void){
	uint8_t result =0;
	if(!(GPIOA -> IDR & GPIO_IDR_1 )) result|= 0x01;
	if(!(GPIOA -> IDR & GPIO_IDR_4 )) result|= 0x02;
	if(!(GPIOB -> IDR & GPIO_IDR_7 )) result|= 0x04;
	if(!(GPIOC -> IDR & GPIO_IDR_13 )) result|= 0x08;
	return result;

}


char check_keypad(void){
	char key= '\0';
	uint8_t check;

	row1on();
	delay(1);
	check=read_columns();
	if (check&0x01) key='1';
	if (check&0x02) key='2';
	if (check&0x04) key='3';
	if (check&0x08) key='A';

	row2on();
	delay(1);
	check=read_columns();
	if (check&0x01) key='4';
	if (check&0x02) key='5';
	if (check&0x04) key='6';
	if (check&0x08) key='B';

	row3on();
	delay(1);
	check=read_columns();
	if (check&0x01) key='7';
	if (check&0x02) key='8';
	if (check&0x04) key='9';
	if (check&0x08) key='C';

	row4on();
	delay(1);
	check=read_columns();
	if (check&0x01) key='*';
	if (check&0x02) key='0';
	if (check&0x04) key='#';
	if (check&0x08) key='D';

	return key;

}
