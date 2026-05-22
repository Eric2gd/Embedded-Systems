#include "m.h"


#define MASK(x) (1UL << (x))

// ----------- GPIO CONFIG HELPERS -------------
static void config_pin(GPIO_TypeDef *port, uint8_t pin) {
    // Enable clock for port
    if (port == GPIOA) RCC->AHBENR |= RCC_AHBENR_GPIOAEN;
    else if (port == GPIOB) RCC->AHBENR |= RCC_AHBENR_GPIOBEN;
    else if (port == GPIOC) RCC->AHBENR |= RCC_AHBENR_GPIOCEN;

    // Set as output push-pull
    port->MODER &= ~(3UL << (2 * pin));
    port->MODER |=  (1UL << (2 * pin));
    port->OTYPER &= ~MASK(pin);
    port->OSPEEDR &= ~(3UL << (2 * pin));
}

// ----------- MOTOR INITIALIZATION -------------
void motor_init(void)
{
    // Old driver pins
    config_pin(GPIOA, 0);
    config_pin(GPIOA, 1);
    config_pin(GPIOA, 10);
    config_pin(GPIOB, 3);
    config_pin(GPIOB, 4);
    config_pin(GPIOB, 5);

    // New driver pins
    config_pin(GPIOA, 13);
    config_pin(GPIOA, 14);
    config_pin(GPIOA, 15);
    config_pin(GPIOC, 13);
    config_pin(GPIOA, 4);
    config_pin(GPIOB, 0);

    // Enable both drivers
    MOTOR_EN_PORT->BSRR  = MASK(MOTOR_EN_PIN);
    MOTOR_EN_PORT2->BSRR = MASK(MOTOR_EN_PIN2);
    MOTOR2_EN_PORT->BSRR  = MASK(MOTOR2_EN_PIN);
    MOTOR2_EN_PORT2->BSRR = MASK(MOTOR2_EN_PIN2);
}

// ----------- MOTOR FUNCTIONS -------------

void motor_forward(void)
{
    // Old driver (rear motors)
    MOTOR_IN1_PORT->BSRR = MASK(MOTOR_IN1_PIN);
    MOTOR_IN2_PORT->BSRR = MASK(MOTOR_IN2_PIN + 16);
    MOTOR_IN3_PORT->BSRR = MASK(MOTOR_IN3_PIN);
    MOTOR_IN4_PORT->BSRR = MASK(MOTOR_IN4_PIN + 16);

    // New driver (front motors)
    MOTOR2_IN1_PORT->BSRR = MASK(MOTOR2_IN1_PIN);
    MOTOR2_IN2_PORT->BSRR = MASK(MOTOR2_IN2_PIN + 16);
    MOTOR2_IN3_PORT->BSRR = MASK(MOTOR2_IN3_PIN);
    MOTOR2_IN4_PORT->BSRR = MASK(MOTOR2_IN4_PIN + 16);
}

void motor_reverse(void)
{
    // Old driver
    MOTOR_IN1_PORT->BSRR = MASK(MOTOR_IN1_PIN + 16);
    MOTOR_IN2_PORT->BSRR = MASK(MOTOR_IN2_PIN);
    MOTOR_IN3_PORT->BSRR = MASK(MOTOR_IN3_PIN + 16);
    MOTOR_IN4_PORT->BSRR = MASK(MOTOR_IN4_PIN);

    // New driver
    MOTOR2_IN1_PORT->BSRR = MASK(MOTOR2_IN1_PIN + 16);
    MOTOR2_IN2_PORT->BSRR = MASK(MOTOR2_IN2_PIN);
    MOTOR2_IN3_PORT->BSRR = MASK(MOTOR2_IN3_PIN + 16);
    MOTOR2_IN4_PORT->BSRR = MASK(MOTOR2_IN4_PIN);
}

void motor_stop(void)
{
    // Old driver
    MOTOR_IN1_PORT->BSRR = MASK(MOTOR_IN1_PIN + 16);
    MOTOR_IN2_PORT->BSRR = MASK(MOTOR_IN2_PIN + 16);
    MOTOR_IN3_PORT->BSRR = MASK(MOTOR_IN3_PIN + 16);
    MOTOR_IN4_PORT->BSRR = MASK(MOTOR_IN4_PIN + 16);

    // New driver
    MOTOR2_IN1_PORT->BSRR = MASK(MOTOR2_IN1_PIN + 16);
    MOTOR2_IN2_PORT->BSRR = MASK(MOTOR2_IN2_PIN + 16);
    MOTOR2_IN3_PORT->BSRR = MASK(MOTOR2_IN3_PIN + 16);
    MOTOR2_IN4_PORT->BSRR = MASK(MOTOR2_IN4_PIN + 16);
}

// Turn Left — left motors stop, right motors forward
void motor_left(void)
{
    // Old driver
    MOTOR_IN1_PORT->BSRR = MASK(MOTOR_IN1_PIN + 16);
    MOTOR_IN2_PORT->BSRR = MASK(MOTOR_IN2_PIN + 16);
    MOTOR_IN3_PORT->BSRR = MASK(MOTOR_IN3_PIN);
    MOTOR_IN4_PORT->BSRR = MASK(MOTOR_IN4_PIN + 16);

    // New driver
    MOTOR2_IN1_PORT->BSRR = MASK(MOTOR2_IN1_PIN + 16);
    MOTOR2_IN2_PORT->BSRR = MASK(MOTOR2_IN2_PIN + 16);
    MOTOR2_IN3_PORT->BSRR = MASK(MOTOR2_IN3_PIN);
    MOTOR2_IN4_PORT->BSRR = MASK(MOTOR2_IN4_PIN + 16);
}

// Turn Right — right motors stop, left motors forward
void motor_right(void)
{
    // Old driver
    MOTOR_IN1_PORT->BSRR = MASK(MOTOR_IN1_PIN);
    MOTOR_IN2_PORT->BSRR = MASK(MOTOR_IN2_PIN + 16);
    MOTOR_IN3_PORT->BSRR = MASK(MOTOR_IN3_PIN + 16);
    MOTOR_IN4_PORT->BSRR = MASK(MOTOR_IN4_PIN + 16);

    // New driver
    MOTOR2_IN1_PORT->BSRR = MASK(MOTOR2_IN1_PIN);
    MOTOR2_IN2_PORT->BSRR = MASK(MOTOR2_IN2_PIN + 16);
    MOTOR2_IN3_PORT->BSRR = MASK(MOTOR2_IN3_PIN + 16);
    MOTOR2_IN4_PORT->BSRR = MASK(MOTOR2_IN4_PIN + 16);
}

// Spin about axis — left motors forward, right motors reverse
void motor_spin(void)
{
    // Old driver
    MOTOR_IN1_PORT->BSRR = MASK(MOTOR_IN1_PIN);
    MOTOR_IN2_PORT->BSRR = MASK(MOTOR_IN2_PIN + 16);
    MOTOR_IN3_PORT->BSRR = MASK(MOTOR_IN3_PIN + 16);
    MOTOR_IN4_PORT->BSRR = MASK(MOTOR_IN4_PIN);

    // New driver
    MOTOR2_IN1_PORT->BSRR = MASK(MOTOR2_IN1_PIN);
    MOTOR2_IN2_PORT->BSRR = MASK(MOTOR2_IN2_PIN + 16);
    MOTOR2_IN3_PORT->BSRR = MASK(MOTOR2_IN3_PIN + 16);
    MOTOR2_IN4_PORT->BSRR = MASK(MOTOR2_IN4_PIN);
}

void delay_ms(int ms)
{
    for (int i = 0; i < ms * 8000; i++)
        __NOP();
}
