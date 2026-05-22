#ifndef MAIN_H_
#define MAIN_H_

#include "stdint.h"
#include "stm32f0xx.h"

#define USART_TX_Pin   GPIO_PIN_9
#define USART_TX_GPIO_Port  GPIOA
#define USART_RX_Pin   GPIO_PIN_10
#define USART_RX_GPIO_Port  GPIOA

void uart_setup(void);
void uart_send_char(char c);
char uart_receive_char(void);

void drive_setup(void);
void drive_forward(void);
void drive_reverse(void);
void drive_turn_left(void);
void drive_turn_right(void);
void drive_stop(void);

void leds_setup(void);
void headlights_enable(void);
void headlights_disable(void);

void buzzer_setup(void);
void buzzer_enable(void);
void buzzer_disable(void);
void buzzer_pulse(void);
void buzzer_pattern(void);
void delay_ms(int t_ms);

void heartbeat_timer_setup(void);
void selftest(void);

#endif
