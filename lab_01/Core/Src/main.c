#include "main.h"

volatile uint8_t A_interrupt_flag = 0;  // Flag set in ISR

// ===== Simple delay =====
void delay_units(uint32_t n) {
    for (uint32_t i = 0; i < n * 64000; i++) {
        //checks if Button A interrupt fired
        if (A_interrupt_flag) {
            return;   // exit delay early so main loop can handle it
        }
        __NOP();//no operation
    }
}
// ===== Patterns =====
void main_pattern(void) {
    GPIOA->BSRR = (1U << 5);       // LED ON
    delay_units(15);

    GPIOA->BSRR = (1U << (5 + 16)); // LED OFF
    delay_units(50);
}

void pattern_A_override(void) {
    for (int i = 0; i < 3; i++) {
        GPIOA->BSRR = (1U << 5);
        delay_units(3);

        GPIOA->BSRR = (1U << (5 + 16));
        delay_units(3);
    }
}

void pattern_B_flash(void) {
    for (int i = 0; i < 2; i++) {
        GPIOC->BSRR = (1U << 7);          // ON
        delay_units(2);

        GPIOC->BSRR = (1U << (7 + 16));   // OFF
        delay_units(2);
    }
}

// ===== GPIO + Interrupt Setup =====
void GPIO_Init(void) {
    // Enable GPIOA and GPIOC clocks
    RCC->AHBENR |= RCC_AHBENR_GPIOAEN | RCC_AHBENR_GPIOCEN;

    // PA5 = output (main LED)
    GPIOA->MODER &= ~(3U << (5 * 2));
    GPIOA->MODER |=  (1U << (5 * 2));

    // PC7 = output (external LED)
    GPIOC->MODER &= ~(3U << (7 * 2));
    GPIOC->MODER |=  (1U << (7 * 2));

    // PC13 = input (Button A, active-low, already has pull-up)
    GPIOC->MODER &= ~(3U << (13 * 2));

    // PA0 = input (Button B, pull-down)
    GPIOA->MODER &= ~(3U << (0 * 2));
    GPIOA->PUPDR &= ~(3U << (0 * 2));
    GPIOA->PUPDR |=  (2U << (0 * 2));     // 10 = pull-down
}

void EXTI13_Init(void) {
    // Enable system configuration controller
    RCC->APB2ENR |= RCC_APB2ENR_SYSCFGEN;

    // Connect PC13 to EXTI13 line
    SYSCFG->EXTICR[3] &= ~(0xF << 4);     // clear bits for EXTI13
    SYSCFG->EXTICR[3] |=  (0x2 << 4);     // 0x2 = Port C

    // Configure EXTI13 for falling edge (button press)
    EXTI->IMR  |= (1U << 13);             // Unmask interrupt line
    EXTI->FTSR |= (1U << 13);             // Trigger on falling edge

    // Enable EXTI line in NVIC
    NVIC_EnableIRQ(EXTI4_15_IRQn);
}

// ===== Interrupt Handler for PC13 =====
void EXTI4_15_IRQHandler(void) {
    if (EXTI->PR & (1U << 13)) {          // Check if pending
        EXTI->PR |= (1U << 13);           // Clear pending flag
        A_interrupt_flag = 1;             // Set flag
    }
}

// ===== Main =====
int main(void) {
    HAL_Init();
    GPIO_Init();
    EXTI13_Init();

    while (1) {
        // Check if interrupt triggered
        if (A_interrupt_flag) {
            A_interrupt_flag = 0;
            pattern_A_override();
        } else {
            main_pattern();
        }

        // Poll Button B (PA0)
        if (GPIOA->IDR & (1U << 0)) {
            pattern_B_flash();
        }
    }
}
