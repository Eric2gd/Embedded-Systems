/*
 * keypadh.h
 *
 *  Created on: Oct 7, 2025
 *      Author: hp
 */

#ifndef SRC_KEYPADH_H_
#define SRC_KEYPADH_H_
#include <stdint.h>

void all_rows_off(void);
void row1on();
void row2on();
void row3on();
void row4on();
uint8_t read_columns(void);
char check_keypad(void);
void keypad_initialisation();
#endif /* SRC_KEYPADH_H_ */
