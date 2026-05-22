#include "main.h"

// --- Segment-to-pin mapping (same as LCD D0–D6) ---
#define SEG_A_PORT GPIOA
#define SEG_A_PIN  4

#define SEG_B_PORT GPIOB
#define SEG_B_PIN  0

#define SEG_C_PORT GPIOC
#define SEG_C_PIN  1

#define SEG_D_PORT GPIOC
#define SEG_D_PIN  0

#define SEG_E_PORT GPIOA
#define SEG_E_PIN  8

#define SEG_F_PORT GPIOB
#define SEG_F_PIN  10

#define SEG_G_PORT GPIOB
#define SEG_G_PIN  4

// --- Helper function ---
static void set_pin(GPIO_TypeDef *port, uint8_t pin, uint8_t val) {
    if (val)
        port->ODR |= (1 << pin);
    else
        port->ODR &= ~(1 << pin);
}

void sevenseg_setup(void) {
    // Enable clocks for GPIOA, GPIOB, GPIOC
    RCC->AHBENR |= RCC_AHBENR_GPIOAEN | RCC_AHBENR_GPIOBEN | RCC_AHBENR_GPIOCEN;

    // Set the LCD data pins (used for segments) as outputs
    SEG_A_PORT->MODER &= ~(3U << (2 * SEG_A_PIN));
    SEG_A_PORT->MODER |=  (1U << (2 * SEG_A_PIN));

    SEG_B_PORT->MODER &= ~(3U << (2 * SEG_B_PIN));
    SEG_B_PORT->MODER |=  (1U << (2 * SEG_B_PIN));

    SEG_C_PORT->MODER &= ~(3U << (2 * SEG_C_PIN));
    SEG_C_PORT->MODER |=  (1U << (2 * SEG_C_PIN));

    SEG_D_PORT->MODER &= ~(3U << (2 * SEG_D_PIN));
    SEG_D_PORT->MODER |=  (1U << (2 * SEG_D_PIN));

    SEG_E_PORT->MODER &= ~(3U << (2 * SEG_E_PIN));
    SEG_E_PORT->MODER |=  (1U << (2 * SEG_E_PIN));

    SEG_F_PORT->MODER &= ~(3U << (2 * SEG_F_PIN));
    SEG_F_PORT->MODER |=  (1U << (2 * SEG_F_PIN));

    SEG_G_PORT->MODER &= ~(3U << (2 * SEG_G_PIN));
    SEG_G_PORT->MODER |=  (1U << (2 * SEG_G_PIN));
}


void sevenseg_display_char(char c) {

    // Bit order: gfedcba (1 = ON, 0 = OFF)
    uint8_t pattern = 0;

    switch (c) {
        case 'F': pattern = 0b01110001; break;
        case 'b': pattern = 0b01111100; break;
        case 'L': pattern = 0b00111000; break;
        case 'r': pattern = 0b01010000; break;
        case 'S': pattern = 0b01101101; break;
        case 'R': pattern = 0b01011100; break;
        case 'H': pattern = 0b01110110; break;
        case '-': pattern = 0b01000000; break;
        default:  pattern = 0; break;
    }

    // Apply bits to mapped pins
    set_pin(SEG_A_PORT, SEG_A_PIN, (pattern >> 0) & 1);
    set_pin(SEG_B_PORT, SEG_B_PIN, (pattern >> 1) & 1);
    set_pin(SEG_C_PORT, SEG_C_PIN, (pattern >> 2) & 1);
    set_pin(SEG_D_PORT, SEG_D_PIN, (pattern >> 3) & 1);
    set_pin(SEG_E_PORT, SEG_E_PIN, (pattern >> 4) & 1);
    set_pin(SEG_F_PORT, SEG_F_PIN, (pattern >> 5) & 1);
    set_pin(SEG_G_PORT, SEG_G_PIN, (pattern >> 6) & 1);
}
