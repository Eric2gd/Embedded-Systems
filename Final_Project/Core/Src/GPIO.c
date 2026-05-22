#include "GPIO.h"

/**
 * @brief Initialize GPIO pins for system feedback
 *
 * Configures PA5 as a heartbeat LED output and PC13 as a user/health button input.
 * LED provides visual system activity, button triggers interrupts for user input.
 */
void GPIO_Init(void) {
    // Enable clocks for GPIOA (LED) and GPIOC (button)
    RCC->AHBENR |= (1<<17);  // GPIOA clock
    RCC->AHBENR |= (1<<19);  // GPIOC clock

    // Configure PA5 as output for heartbeat LED
    GPIOA->MODER &= ~(1<<11);
    GPIOA->MODER |=  (1<<10);   // Set output mode
    GPIOA->OTYPER &= ~(1<<5);   // Push-pull output
    GPIOA->OSPEEDR &= ~(1<<10 | 1<<11); // Low speed sufficient
    GPIOA->PUPDR &= ~(1<<10 | 1<<11);   // No pull-up/down

    // Configure PC13 as input for health button
    GPIOC->MODER &= ~(1<<26 | 1<<27);   // Explicitly input mode
    GPIOC->PUPDR &= ~(1<<26);
    GPIOC->PUPDR |=  (1<<27);           // Pull-up: button pulls low when pressed

    // Ensure LED is off on startup
    GPIOA->ODR &= ~(1<<5);
}

/**
 * @brief Toggle heartbeat LED state
 *
 * Useful for visual confirmation of system activity in periodic tasks.
 */
void Heartbeat_Toggle(void) {
    GPIOA->ODR ^= (1<<5);  // XOR toggles PA5 atomically
}

/**
 * @brief Turn heartbeat LED on
 *
 * Sets LED high without affecting other pins (atomic BSRR operation).
 */
void Heartbeat_On(void) {
    GPIOA->BSRR = (1<<5);
}

/**
 * @brief Turn heartbeat LED off
 *
 * Clears the LED pin atomically via BSRR reset register.
 */
void Heartbeat_Off(void) {
    GPIOA->BSRR = (1<<(5+16));
}

/**
 * @brief Read the health button
 *
 * Returns 1 if pressed, 0 if released.
 * Button is active-low, so pressed = logic 0 on PC13.
 */
uint8_t Health_Button(void) {
    return !(GPIOC->IDR & (1<<13));
}

/**
 * @brief Configure external interrupt for health button
 *
 * Sets up EXTI line for falling edge detection (button press) and links to NVIC.
 * Ensures system can respond asynchronously to user input even during low-power modes.
 */
void Button_Interrupt(void) {
    // Enable system configuration controller for EXTI mapping
    RCC->APB2ENR |= (1<<0);

    // Map EXTI13 to PC13
    SYSCFG->EXTICR[3] &= ~(0xF << 4);
    SYSCFG->EXTICR[3] |=  (0x2 << 4);

    // Configure EXTI13 for falling edge only
    EXTI->IMR  |= (1<<13);   // Unmask line
    EXTI->RTSR &= ~(1<<13);  // Disable rising trigger
    EXTI->FTSR |=  (1<<13);  // Enable falling trigger

    // Enable interrupt in NVIC with high priority
    NVIC_EnableIRQ(EXTI4_15_IRQn);
    NVIC_SetPriority(EXTI4_15_IRQn, 1);
}
