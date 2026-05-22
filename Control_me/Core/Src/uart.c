#include "main.h"

void uart_setup(void)
{
    RCC->AHBENR  |= RCC_AHBENR_GPIOAEN;
    RCC->APB2ENR |= RCC_APB2ENR_USART1EN;

    // PA9 (TX), PA10 (RX) AF1
    GPIOA->MODER  &= ~((3U<<(9*2)) | (3U<<(10*2)));
    GPIOA->MODER  |=  ((2U<<(9*2)) | (2U<<(10*2)));
    GPIOA->AFR[1] &= ~((0xF<<4) | (0xF<<8));
    GPIOA->AFR[1] |=  ((0x1<<4) | (0x1<<8));

    USART1->BRR = 0x341; // 8MHz
    USART1->CR1 = USART_CR1_TE | USART_CR1_RE;
    USART1->CR1 |= USART_CR1_UE;
}

void uart_send_char(char c)
{
    while(!(USART1->ISR & USART_ISR_TXE));
    USART1->TDR = (uint8_t)c;
}

char uart_receive_char(void)
{
    while(!(USART1->ISR & USART_ISR_RXNE));
    return (char)USART1->RDR;
}
