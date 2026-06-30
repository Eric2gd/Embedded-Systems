#include "main.h"
#include <stdint.h>
#include <stdio.h>

#include "lcd.h"

void lcd_pins_initialised(){
	RCC -> AHBENR |= RCC_AHBENR_GPIOAEN;
		RCC -> AHBENR |= RCC_AHBENR_GPIOBEN;
		RCC -> AHBENR |= RCC_AHBENR_GPIOCEN;

	//SETTINGS PINS
		//RSpin
		GPIOB->MODER |= GPIO_MODER_MODER13_0;
		GPIOB->MODER &= ~GPIO_MODER_MODER13_1;
		GPIOB ->OTYPER &= ~GPIO_OTYPER_OT_13;
		GPIOB ->OSPEEDR &= ~ GPIO_OSPEEDR_OSPEEDR13;

		//enable pin
		GPIOB->MODER |= GPIO_MODER_MODER14_0;
		GPIOB->MODER &= ~GPIO_MODER_MODER14_1;
		GPIOB ->OTYPER &= ~GPIO_OTYPER_OT_14;
		GPIOB ->OSPEEDR &= ~ GPIO_OSPEEDR_OSPEEDR14;

		//D0-D7
		GPIOB->MODER |= GPIO_MODER_MODER15_0;
		GPIOB->MODER &= ~GPIO_MODER_MODER15_1;
		GPIOB ->OTYPER &= ~GPIO_OTYPER_OT_15;
		GPIOB ->OSPEEDR &= ~ GPIO_OSPEEDR_OSPEEDR15;


		GPIOB->MODER |= GPIO_MODER_MODER1_0;
		GPIOB->MODER &= ~GPIO_MODER_MODER1_1;
		GPIOB ->OTYPER &= ~GPIO_OTYPER_OT_1;
		GPIOB ->OSPEEDR &= ~ GPIO_OSPEEDR_OSPEEDR1;

		GPIOB->MODER |= GPIO_MODER_MODER2_0;
		GPIOB->MODER &= ~GPIO_MODER_MODER2_1;
		GPIOB ->OTYPER &= ~GPIO_OTYPER_OT_2;
		GPIOB ->OSPEEDR &= ~ GPIO_OSPEEDR_OSPEEDR2;

		GPIOB->MODER |= GPIO_MODER_MODER11_0;
		GPIOB->MODER &= ~GPIO_MODER_MODER11_1;
		GPIOB ->OTYPER &= ~GPIO_OTYPER_OT_11;
		GPIOB ->OSPEEDR &= ~ GPIO_OSPEEDR_OSPEEDR11;

		GPIOB->MODER |= GPIO_MODER_MODER12_0;
		GPIOB->MODER &= ~GPIO_MODER_MODER12_1;
		GPIOB ->OTYPER &= ~GPIO_OTYPER_OT_12;
		GPIOB ->OSPEEDR &= ~ GPIO_OSPEEDR_OSPEEDR12;

		GPIOA->MODER |= GPIO_MODER_MODER11_0;
		GPIOA->MODER &= ~GPIO_MODER_MODER11_1;
		GPIOA ->OTYPER &= ~GPIO_OTYPER_OT_11;
		GPIOA ->OSPEEDR &= ~ GPIO_OSPEEDR_OSPEEDR11;

		GPIOA->MODER |= GPIO_MODER_MODER12_0;
		GPIOA->MODER &= ~GPIO_MODER_MODER12_1;
		GPIOA ->OTYPER &= ~GPIO_OTYPER_OT_12;
		GPIOA ->OSPEEDR &= ~ GPIO_OSPEEDR_OSPEEDR12;

		GPIOC->MODER |= GPIO_MODER_MODER5_0;
		GPIOC->MODER &= ~GPIO_MODER_MODER5_1;
		GPIOC ->OTYPER &= ~GPIO_OTYPER_OT_5;
		GPIOC ->OSPEEDR &= ~ GPIO_OSPEEDR_OSPEEDR5;

}




void delay(int a){
	for(int i=0;i<a;i++){
		for(int j=0;j<1000;j++){
			asm("nop");
		}
	}
}

//RS PB13, E IS PB14

void lcd_send_byte(unsigned char byte){
	GPIOB ->BSRR = GPIO_BSRR_BR_15 | GPIO_BSRR_BR_1 | GPIO_BSRR_BR_2 |GPIO_BSRR_BR_11 | GPIO_BSRR_BR_12;
	GPIOA->BSRR = GPIO_BSRR_BR_11 | GPIO_BSRR_BR_12;
	GPIOC->BSRR = GPIO_BSRR_BR_5;
	// Set lines based on byte
	if (byte & (1 << 7)) GPIOB->BSRR |= GPIO_BSRR_BS_15;
	if (byte & (1 << 6)) GPIOB->BSRR |= GPIO_BSRR_BS_1;
	if (byte & (1 << 5)) GPIOB->BSRR |= GPIO_BSRR_BS_2;
	if (byte & (1 << 4)) GPIOB->BSRR |= GPIO_BSRR_BS_11;
	if (byte & (1 << 3)) GPIOB->BSRR |= GPIO_BSRR_BS_12;
	if (byte & (1 << 2)) GPIOA->BSRR |= GPIO_BSRR_BS_11;
	if (byte & (1 << 1)) GPIOA->BSRR |= GPIO_BSRR_BS_12;
	if (byte & (1 << 0)) GPIOC->BSRR |= GPIO_BSRR_BS_5;


}

void lcd_write_instruction(unsigned char instruc){
	delay(1);
	GPIOB ->BSRR |= GPIO_BSRR_BR_13;
	GPIOB ->BSRR |= GPIO_BSRR_BR_14;
	lcd_send_byte(instruc);
	GPIOB ->BSRR |= GPIO_BSRR_BS_14;
	delay(1);
	GPIOB ->BSRR |= GPIO_BSRR_BR_14;




}

void lcd_write_char(unsigned char c){
	delay(1);
	GPIOB ->BSRR |= GPIO_BSRR_BS_13;
	GPIOB ->BSRR |= GPIO_BSRR_BR_14;
	lcd_send_byte(c);
	GPIOB ->BSRR |= GPIO_BSRR_BS_14;
	delay(1);
	GPIOB ->BSRR |= GPIO_BSRR_BR_14;



}

void lcd_clear(){
	lcd_write_instruction(0x01);

}

void lcd_init(){
	 delay(20); // Wait >15ms after power-on

	    lcd_write_instruction(0x38); // Function set: 8-bit, 2 line, 5x8 dots
	   delay(5);
	    lcd_write_instruction(0x0C); // Display ON, cursor OFF
	    delay(5);
	    lcd_write_instruction(0x01); // Clear display
	    delay(5);
	    lcd_write_instruction(0x06); // Entry mode: increment cursor

}


void lcd_gotoXY(unsigned char column, unsigned char row){
	delay(1);
	if (row==0) lcd_write_instruction(0x80 + column);
	if (row==1)	lcd_write_instruction(0xC0 +column);
}


void lcd_print_string(char *s){
	delay(1);
	while(*s != 0){
		lcd_write_char(*s);
		s++;
	}
}


