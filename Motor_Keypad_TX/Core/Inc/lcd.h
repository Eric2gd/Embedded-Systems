/*
 * lcd.h
 *
 *  Created on: Oct 6, 2025
 *      Author: hp
 */

#ifndef SRC_LCD_H_
#define SRC_LCD_H_

void lcd_pins_initialised();
void delay(int a);
void lcd_send_byte(unsigned char byte);
void lcd_write_instruction(unsigned char instruc);
void lcd_write_char(unsigned char c);
void lcd_clear();
void lcd_init();
void lcd_gotoXY(unsigned char column, unsigned char row);
void lcd_print_string(char *s);





#endif /* SRC_LCD_H_ */
