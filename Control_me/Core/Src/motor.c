#include "motor.h"
#include "stm32f0xx.h"
#include <stdint.h>

#define MASK(x) (1UL << (x))
extern void delay_ms(int ms);

// -----------------------------------------------------------------------------
// GPIO CONFIGURATION HELPER
// -----------------------------------------------------------------------------
static void configure_pin(GPIO_TypeDef *port, uint8_t pin)
{
    // Enable clock for the port
    if (port == GPIOA) RCC->AHBENR |= RCC_AHBENR_GPIOAEN;
    else if (port == GPIOB) RCC->AHBENR |= RCC_AHBENR_GPIOBEN;
    else if (port == GPIOC) RCC->AHBENR |= RCC_AHBENR_GPIOCEN;

    // Set as output push-pull, low speed
    port->MODER &= ~(3UL << (2 * pin));
    port->MODER |=  (1UL << (2 * pin));
    port->OTYPER &= ~MASK(pin);
    port->OSPEEDR &= ~(3UL << (2 * pin));
}

// -----------------------------------------------------------------------------
// DRIVE SYSTEM INITIALIZATION
// -----------------------------------------------------------------------------
void drive_setup(void)
{
    // Rear drive motors
    configure_pin(GPIOA, 11);
    configure_pin(GPIOA, 12);
    configure_pin(GPIOA, 6);
    configure_pin(GPIOB, 3);
    configure_pin(GPIOC, 6);
    configure_pin(GPIOC, 7);

    // Front drive motors
    configure_pin(GPIOA, 13);
    configure_pin(GPIOA, 14);
    configure_pin(GPIOA, 15);
    configure_pin(GPIOC, 13);
    configure_pin(GPIOC, 8);
    configure_pin(GPIOC, 9);

    // Enable both driver boards
    DRIVE_REAR_EN_PORT->BSRR  = MASK(DRIVE_REAR_EN_PIN);
    DRIVE_REAR_EN_PORT2->BSRR = MASK(DRIVE_REAR_EN_PIN2);
    DRIVE_FRONT_EN_PORT->BSRR  = MASK(DRIVE_FRONT_EN_PIN);
    DRIVE_FRONT_EN_PORT2->BSRR = MASK(DRIVE_FRONT_EN_PIN2);

    drive_stop(); // default state
}

// -----------------------------------------------------------------------------
// DRIVE CONTROL FUNCTIONS
// -----------------------------------------------------------------------------
void drive_forward(void)
{
    // Rear
    DRIVE_REAR_LEFT_IN1_PORT->BSRR = MASK(DRIVE_REAR_LEFT_IN1_PIN);
    DRIVE_REAR_LEFT_IN2_PORT->BSRR = MASK(DRIVE_REAR_LEFT_IN2_PIN + 16);
    DRIVE_REAR_RIGHT_IN1_PORT->BSRR = MASK(DRIVE_REAR_RIGHT_IN1_PIN);
    DRIVE_REAR_RIGHT_IN2_PORT->BSRR = MASK(DRIVE_REAR_RIGHT_IN2_PIN + 16);

    // Front
    DRIVE_FRONT_LEFT_IN1_PORT->BSRR = MASK(DRIVE_FRONT_LEFT_IN1_PIN);
    DRIVE_FRONT_LEFT_IN2_PORT->BSRR = MASK(DRIVE_FRONT_LEFT_IN2_PIN + 16);
    DRIVE_FRONT_RIGHT_IN1_PORT->BSRR = MASK(DRIVE_FRONT_RIGHT_IN1_PIN);
    DRIVE_FRONT_RIGHT_IN2_PORT->BSRR = MASK(DRIVE_FRONT_RIGHT_IN2_PIN + 16);
}

void drive_reverse(void)
{
    // Rear
    DRIVE_REAR_LEFT_IN1_PORT->BSRR = MASK(DRIVE_REAR_LEFT_IN1_PIN + 16);
    DRIVE_REAR_LEFT_IN2_PORT->BSRR = MASK(DRIVE_REAR_LEFT_IN2_PIN);
    DRIVE_REAR_RIGHT_IN1_PORT->BSRR = MASK(DRIVE_REAR_RIGHT_IN1_PIN + 16);
    DRIVE_REAR_RIGHT_IN2_PORT->BSRR = MASK(DRIVE_REAR_RIGHT_IN2_PIN);

    // Front
    DRIVE_FRONT_LEFT_IN1_PORT->BSRR = MASK(DRIVE_FRONT_LEFT_IN1_PIN + 16);
    DRIVE_FRONT_LEFT_IN2_PORT->BSRR = MASK(DRIVE_FRONT_LEFT_IN2_PIN);
    DRIVE_FRONT_RIGHT_IN1_PORT->BSRR = MASK(DRIVE_FRONT_RIGHT_IN1_PIN + 16);
    DRIVE_FRONT_RIGHT_IN2_PORT->BSRR = MASK(DRIVE_FRONT_RIGHT_IN2_PIN);
}

void drive_stop(void)
{
    // Rear
    DRIVE_REAR_LEFT_IN1_PORT->BSRR = MASK(DRIVE_REAR_LEFT_IN1_PIN + 16);
    DRIVE_REAR_LEFT_IN2_PORT->BSRR = MASK(DRIVE_REAR_LEFT_IN2_PIN + 16);
    DRIVE_REAR_RIGHT_IN1_PORT->BSRR = MASK(DRIVE_REAR_RIGHT_IN1_PIN + 16);
    DRIVE_REAR_RIGHT_IN2_PORT->BSRR = MASK(DRIVE_REAR_RIGHT_IN2_PIN + 16);

    // Front
    DRIVE_FRONT_LEFT_IN1_PORT->BSRR = MASK(DRIVE_FRONT_LEFT_IN1_PIN + 16);
    DRIVE_FRONT_LEFT_IN2_PORT->BSRR = MASK(DRIVE_FRONT_LEFT_IN2_PIN + 16);
    DRIVE_FRONT_RIGHT_IN1_PORT->BSRR = MASK(DRIVE_FRONT_RIGHT_IN1_PIN + 16);
    DRIVE_FRONT_RIGHT_IN2_PORT->BSRR = MASK(DRIVE_FRONT_RIGHT_IN2_PIN + 16);
}

void drive_turn_left(void)
{
    // Stop left motors
    DRIVE_REAR_LEFT_IN1_PORT->BSRR = MASK(DRIVE_REAR_LEFT_IN1_PIN + 16);
    DRIVE_REAR_LEFT_IN2_PORT->BSRR = MASK(DRIVE_REAR_LEFT_IN2_PIN + 16);
    DRIVE_FRONT_LEFT_IN1_PORT->BSRR = MASK(DRIVE_FRONT_LEFT_IN1_PIN + 16);
    DRIVE_FRONT_LEFT_IN2_PORT->BSRR = MASK(DRIVE_FRONT_LEFT_IN2_PIN + 16);

    // Run right motors forward
    DRIVE_REAR_RIGHT_IN1_PORT->BSRR = MASK(DRIVE_REAR_RIGHT_IN1_PIN);
    DRIVE_REAR_RIGHT_IN2_PORT->BSRR = MASK(DRIVE_REAR_RIGHT_IN2_PIN + 16);
    DRIVE_FRONT_RIGHT_IN1_PORT->BSRR = MASK(DRIVE_FRONT_RIGHT_IN1_PIN);
    DRIVE_FRONT_RIGHT_IN2_PORT->BSRR = MASK(DRIVE_FRONT_RIGHT_IN2_PIN + 16);
}

void drive_turn_right(void)
{
    // Stop right motors
    DRIVE_REAR_RIGHT_IN1_PORT->BSRR = MASK(DRIVE_REAR_RIGHT_IN1_PIN + 16);
    DRIVE_REAR_RIGHT_IN2_PORT->BSRR = MASK(DRIVE_REAR_RIGHT_IN2_PIN + 16);
    DRIVE_FRONT_RIGHT_IN1_PORT->BSRR = MASK(DRIVE_FRONT_RIGHT_IN1_PIN + 16);
    DRIVE_FRONT_RIGHT_IN2_PORT->BSRR = MASK(DRIVE_FRONT_RIGHT_IN2_PIN + 16);

    // Run left motors forward
    DRIVE_REAR_LEFT_IN1_PORT->BSRR = MASK(DRIVE_REAR_LEFT_IN1_PIN);
    DRIVE_REAR_LEFT_IN2_PORT->BSRR = MASK(DRIVE_REAR_LEFT_IN2_PIN + 16);
    DRIVE_FRONT_LEFT_IN1_PORT->BSRR = MASK(DRIVE_FRONT_LEFT_IN1_PIN);
    DRIVE_FRONT_LEFT_IN2_PORT->BSRR = MASK(DRIVE_FRONT_LEFT_IN2_PIN + 16);
}
