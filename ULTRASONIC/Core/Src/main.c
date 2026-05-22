#include "stm32f0xx.h"
#include "ultrasonic.h"
#include <stdio.h>

void USART2_Init(void);
int _write(int file, char *ptr, int len);

int main(void) {
    USART2_Init();
    Ultrasonic_Init();


    printf("ultrasonic sensor initialized.\n");

    while (1) {
        float distance = Ultrasonic_Read();
        printf("Distance: %.2f cm\r \n", distance); // <- \r\n is important
        for (volatile int i = 500000; i > 0; i--); // simple delay
    }

}

void USART2_Init(void) {
    RCC->AHBENR |= RCC_AHBENR_GPIOAEN;
    RCC->APB1ENR |= RCC_APB1ENR_USART2EN;

    GPIOA->MODER &= ~(GPIO_MODER_MODER2 | GPIO_MODER_MODER3);
    GPIOA->MODER |= (GPIO_MODER_MODER2_1 | GPIO_MODER_MODER3_1);
    GPIOA->AFR[0] &= ~(GPIO_AFRL_AFRL2_Msk | GPIO_AFRL_AFRL3_Msk);
    GPIOA->AFR[0] |= (1 << GPIO_AFRL_AFRL2_Pos) | (1 << GPIO_AFRL_AFRL3_Pos); // AF1

    USART2->BRR = 0x0341; // 9600 baud @8MHz
    USART2->CR1 = USART_CR1_TE | USART_CR1_RE | USART_CR1_UE;
}

/* printf redirection */
/* Robust printf redirection for STM32F0 */
int write_char(int ch) {
    // Wait until transmit data register is empty
    while (!(USART2->ISR & USART_ISR_TXE)) {}

    // Send the character
    USART2->TDR = (ch & 0xFF);

    // Wait until transmission is complete (optional, ensures no garbling)
    while (!(USART2->ISR & USART_ISR_TC)) {}

    return ch;
}

int _write(int file, char *ptr, int len) {
    (void)file; // ignore file parameter
    for (int i = 0; i < len; i++) {
        // Convert \n to \r\n for proper serial monitor formatting
        if (ptr[i] == '\n') {
            write_char('\r');
        }
        write_char(ptr[i]);
    }
    return len;
}
