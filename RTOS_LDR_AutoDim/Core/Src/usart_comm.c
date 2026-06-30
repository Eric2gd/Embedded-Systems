#include "usart_comm.h"

void USART_Init(void)
{
    /* Enable USART1 clock */
    RCC->APB2ENR |= RCC_APB2ENR_USART1EN;

    /* Configure USART1 */
    /* Baud rate = 115200 at 48MHz
     * BRR = 48000000 / 115200 = 417 (0x1A1)
     */
    USART1->BRR = 417;

    /* Enable TX and RX, 8N1 format */
    USART1->CR1 &= ~USART_CR1_M; // 8 data bits
    USART1->CR2 &= ~USART_CR2_STOP; // 1 stop bit
    USART1->CR1 &= ~USART_CR1_PCE; // No parity

    /* Enable USART */
    USART1->CR1 |= USART_CR1_TE | USART_CR1_RE | USART_CR1_UE;
}

void USART_SendChar(char ch)
{
    /* Wait for TXE (transmit data register empty) */
    while (!(USART1->ISR & USART_ISR_TXE));

    /* Send character */
    USART1->TDR = ch;
}

void USART_SendString(const char *str)
{
    while (*str)
    {
        USART_SendChar(*str++);
    }
}

/* Retarget printf to USART */
int _write(int file, char *ptr, int len)
{
    for (int i = 0; i < len; i++)
    {
        USART_SendChar(ptr[i]);
    }
    return len;
}
