#define UART_RECEIVING_POLLING_EXERCISE

#ifdef UART_RECEIVING_POLLING_EXERCISE
#include "main.h"
#include <stdio.h>

void delay(int n) {
    for(int i=0; i<n; i++) {
        for(int j=0; j<1000; j++)
            asm("nop");
    }
}

char receive_char(void) {
    while(!(USART1->ISR & USART_ISR_RXNE)) {}
    return (char)(USART1->RDR & 0xFF);
}

void configure_UART(void) {
    RCC->AHBENR |= RCC_AHBENR_GPIOAEN;
    GPIOA->MODER &= ~((1<<20) | (1<<21));
    GPIOA->MODER |= (1<<21);
    GPIOA->AFR[1] &= ~(0xF << 8);
    GPIOA->AFR[1] |= (0x1 << 8);
    RCC->APB2ENR |= RCC_APB2ENR_USART1EN;
    USART1->BRR = 0x341;
    USART1->CR1 &= ~(1 << 12);
    USART1->CR1 &= ~(1 << 10);
    USART1->CR2 &= ~(3 << 12);
    USART1->CR1 |= (1 << 2);
    USART1->CR1 |= (1 << 0);
}

void configure_UARTTWO(void) {
    RCC->AHBENR |= (1 << 17);
    GPIOA->MODER &= ~((1 << 4) | (1 << 5));
    GPIOA->MODER |= (1 << 5);
    GPIOA->AFR[0] &= ~(0xF << (2*4));
    GPIOA->AFR[0] |= (0x1 << 8);
    RCC->APB1ENR |= RCC_APB1ENR_USART2EN;
    USART2->BRR = 0x341;
    USART2->CR1 &= ~(1 << 12);
    USART2->CR1 &= ~(1 << 10);
    USART2->CR2 &= ~(3 << 12);
    USART2->CR1 |= (1 << 3);
    USART2->CR1 |= (1 << 0);
}

void send_char(char c) {
    while (!(USART2->ISR & USART_ISR_TXE)) {}
    USART2->TDR = (0xFF & c);
}

void initialize_LED(void) {
    RCC->AHBENR |= RCC_AHBENR_GPIOAEN;
    GPIOA->MODER |= GPIO_MODER_MODER5_0;
    GPIOA->MODER &= ~GPIO_MODER_MODER5_1;
    GPIOA->OTYPER &= ~GPIO_OTYPER_OT_5;
    GPIOA->OSPEEDR &= ~GPIO_OSPEEDR_OSPEEDR5_0;
    GPIOA->PUPDR &= ~GPIO_PUPDR_PUPDR5;
}

void blink_LED(int num, int duration) {
    for (int i=0; i<num; i++) {
        GPIOA->BSRR |= GPIO_BSRR_BS_5;
        delay(duration);
        GPIOA->BSRR |= GPIO_BSRR_BR_5;
        delay(duration);
    }
}

int main(void) {
    initialize_LED();
    blink_LED(2, 5);
    configure_UART();
    configure_UARTTWO();

    while(1) {
        char x = receive_char();
        switch (x) {
            case 'a': blink_LED(5, 2); send_char('a'); break;
            case 'b': blink_LED(4, 2); send_char('b'); break;
            case 'c': blink_LED(3, 2); send_char('c'); break;
            case 'd': blink_LED(2, 2); send_char('d'); break;
            case 'e': blink_LED(1, 2); send_char('e'); break;
            case 'f': blink_LED(5, 3); send_char('f'); break;
            case 'g': blink_LED(4, 3); send_char('g'); break;
            case 'h': blink_LED(3, 3); send_char('h'); break;
            case 'i': blink_LED(2, 3); send_char('i'); break;
            case 'j': blink_LED(1, 3); send_char('j'); break;
            case 'k': blink_LED(5, 4); send_char('k'); break;
            case 'l': blink_LED(4, 4); send_char('l'); break;
            case 'm': blink_LED(3, 4); send_char('m'); break;
            case 'n': blink_LED(2, 4); send_char('n'); break;
            case 'o': blink_LED(1, 4); send_char('o'); break;
            case 'p': blink_LED(5, 5); send_char('p'); break;
            case 'q': blink_LED(4, 5); send_char('q'); break;
            case 'r': blink_LED(3, 5); send_char('r'); break;
            case 's': blink_LED(2, 5); send_char('s'); break;
            case 't': blink_LED(1, 5); send_char('t'); break;
            case 'u': blink_LED(5, 6); send_char('u'); break;
            case 'v': blink_LED(4, 6); send_char('v'); break;
            case 'w': blink_LED(3, 6); send_char('w'); break;
            case 'x': blink_LED(2, 6); send_char('x'); break;
            case 'y': blink_LED(1, 6); send_char('y'); break;
            case 'z': blink_LED(5, 7); send_char('z'); break;
            case '0': blink_LED(3, 7); send_char('0'); break;
            case '1': blink_LED(1, 7); send_char('1'); break;
            case '2': blink_LED(2, 7); send_char('2'); break;
            case '3': blink_LED(3, 7); send_char('3'); break;
            case '4': blink_LED(4, 7); send_char('4'); break;
            case '5': blink_LED(5, 7); send_char('5'); break;
            case '6': blink_LED(2, 8); send_char('6'); break;
            case '7': blink_LED(3, 8); send_char('7'); break;
            case '8': blink_LED(4, 8); send_char('8'); break;
            case '9': blink_LED(5, 8); send_char('9'); break;
            default: blink_LED(3, 1); send_char('#'); break;
        }
    }
}
#endif
