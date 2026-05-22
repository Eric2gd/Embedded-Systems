
#include "RC.h"
#define TX (9)   // PA9

void configure_TRANSMIT(void) {
    RCC->AHBENR |= RCC_AHBENR_GPIOAEN;

    GPIOA->MODER &= ~GPIO_MODER_MODER9_0;
    GPIOA->MODER |=  GPIO_MODER_MODER9_1;     // AF mode
    GPIOA->AFR[1] &= ~GPIO_AFRH_AFSEL9_Msk;
    GPIOA->AFR[1] |=  (1 << GPIO_AFRH_AFSEL9_Pos);  // AF1

    RCC->APB2ENR |= RCC_APB2ENR_USART1EN;

    USART1->BRR = 8000000u / 9600u;
    USART1->CR1 &= ~USART_CR1_M;
    USART1->CR1 &= ~USART_CR1_PCE;
    USART1->CR2 &= ~USART_CR2_STOP;

    USART1->CR1 |= USART_CR1_TE;
    USART1->CR1 |= USART_CR1_UE;
}

void configure_RECEIVE(void) {
    RCC->AHBENR |= RCC_AHBENR_GPIOAEN;

    GPIOA->MODER &= ~GPIO_MODER_MODER3_0;
    GPIOA->MODER |=  GPIO_MODER_MODER3_1;
    GPIOA->AFR[0] &= ~GPIO_AFRL_AFSEL3_Msk;
    GPIOA->AFR[0] |=  (1 << GPIO_AFRL_AFSEL3_Pos);  // AF1

    RCC->APB1ENR |= RCC_APB1ENR_USART2EN;

    USART2->BRR = 8000000u / 9600u;
    USART2->CR1 &= ~USART_CR1_M;
    USART2->CR1 &= ~USART_CR1_PCE;
    USART2->CR2 &= ~USART_CR2_STOP;

    USART2->CR1 |= USART_CR1_RE;
    USART2->CR1 |= USART_CR1_UE;
}

void send_char(char c) {
    while (!(USART1->ISR & USART_ISR_TXE));
    USART1->TDR = (uint8_t)c;
}

char receive_char(void) {
    while (!(USART2->ISR & USART_ISR_RXNE));
    return (char)(USART2->RDR & 0xFF);
}

