#include "UART.h"

#include <stdio.h>

/* Global power mode request */
volatile SystemPowerMode_t requested_mode = MODE_NORMAL;

/*
 * Initializes USART2 for basic blocking serial communication.
 * This function assumes the system clock is already configured
 * and that PA2/PA3 are free for alternate function usage.
 */
void UART_Init(void) {

    // Enable clock for GPIOA so PA2 and PA3 can be configured
    RCC->AHBENR  |= (1<<17);   // GPIOA

    // Enable clock for USART2 peripheral on APB1 bus
    RCC->APB1ENR |= (1<<17);   // USART2

    /* PA2 TX */
    // Set PA2 to Alternate Function mode (MODER = 10)
    GPIOA->MODER |= (1<<5);

    // Select AF7 for PA2, which maps to USART2_TX
    GPIOA->AFR[0] |= (1<<8);

    /* PA3 RX */
    // Set PA3 to Alternate Function mode (MODER = 10)
    GPIOA->MODER |= (1<<7);

    // Select AF7 for PA3, which maps to USART2_RX
    GPIOA->AFR[0] |= (1<<12);

    // Configure baud rate register for 9600 baud assuming 8 MHz system clock
    USART2->BRR = 0x341;

    // Enable receiver and transmitter so USART can both send and receive data
    USART2->CR1 |= (1<<2) | (1<<3); // RE + TE

    // Enable USART peripheral; communication starts after this point
    USART2->CR1 |= (1<<0);           // UE
}

/*
 * Sends a single character over USART2.
 * This is a blocking call and will wait until the transmit
 * data register is empty before writing new data.
 */
void UART_SendChar(char c) {

    // Wait until TXE flag is set, indicating TDR is ready
    while(!(USART2->ISR & (1<<7)));

    // Write character to transmit data register
    USART2->TDR = c;
}

/*
 * Sends a null-terminated string over UART.
 * Characters are transmitted sequentially using blocking sends.
 */
void UART_SendString(const char *str) {

    // Iterate through the string until the null terminator is reached
    while(*str)
        UART_SendChar(*str++);
}

/*
 * Converts an unsigned integer to ASCII and transmits it over UART.
 * Buffer size is chosen to safely handle 32-bit values including terminator.
 */
void UART_SendNumber(uint32_t num) {

    char buf[12];

    // Format number as a decimal string
    sprintf(buf, "%lu", num);

    // Send formatted number over serial
    UART_SendString(buf);
}

/*
 * Sends a formatted status message containing raw LDR readings,
 * their computed average, and the current PWM duty cycle.
 * This is useful for debugging, logging, or real-time monitoring.
 */
void UART_ADC_Status(uint16_t ldr1, uint16_t ldr2,
                           uint16_t ldr3, uint16_t avg,
                           uint8_t pwm) {

    char buf[80];

    // Format all sensor values into a fixed-width, human-readable string
    sprintf(buf,
        "LDR1:%04u LDR2:%04u LDR3:%04u AVG:%04u PWM:%u%%\r\n",
        ldr1, ldr2, ldr3, avg, pwm);

    // Transmit the status line over UART
    UART_SendString(buf);
}

/* SINGLE-KEY COMMANDS ONLY (no STOP string) */
/*
 * Polls the UART receive register and processes single-character commands.
 * Each valid key directly requests a power mode transition.
 * Input is echoed back to the sender for user feedback.
 */
void UART_Request(void) {

    // Check if new data has been received
    if(USART2->ISR & (1<<5)) {   // RXNE

        // Read received character; reading clears RXNE flag
        char c = USART2->RDR;

        // Echo received character back to the terminal
        UART_SendChar(c);

        // Map numeric key presses to system power mode requests
        if(c == '1') {
            requested_mode = MODE_SLEEP;
        }
        else if(c == '2') {
            requested_mode = MODE_STOP;
        }
        else if(c == '3') {
            requested_mode = MODE_STANDBY;
        }
    }
}
