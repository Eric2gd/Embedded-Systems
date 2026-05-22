#include "keypad.h"
#include "main.h"

static char keymap[4][4] = {
    {'1', '2', '3', 'A'},
    {'4', '5', '6', 'B'},
    {'7', '8', '9', 'C'},
    {'*', '0', '#', 'D'}
};

void keypad_init(void)
{
    RCC->AHBENR |= RCC_AHBENR_GPIOAEN | RCC_AHBENR_GPIOBEN;

    // Rows as outputs
    GPIOA->MODER &= ~(3UL << (2 * 9));
    GPIOA->MODER |= (1UL << (2 * 9));

    GPIOA->MODER &= ~(3UL << (2 * 10));
    GPIOA->MODER |= (1UL << (2 * 10));

    GPIOB->MODER &= ~(3UL << (2 * 3));
    GPIOB->MODER |= (1UL << (2 * 3));

    GPIOB->MODER &= ~(3UL << (2 * 4));
    GPIOB->MODER |= (1UL << (2 * 4));

    // Columns as inputs with pull-ups
    GPIOB->MODER &= ~((3UL << (2 * 5)) | (3UL << (2 * 10)) | (3UL << (2 * 6)) | (3UL << (2 * 8)));

    GPIOB->PUPDR &= ~((3UL << (2 * 5)) | (3UL << (2 * 10)) | (3UL << (2 * 6)) | (3UL << (2 * 8)));
    GPIOB->PUPDR |= ((1UL << (2 * 5)) | (1UL << (2 * 10)) | (1UL << (2 * 6)) | (1UL << (2 * 8)));
}

char keypad_getkey(void)
{
    GPIO_TypeDef *rows_ports[4] = {GPIOA, GPIOA, GPIOB, GPIOB};
    int rows_pins[4] = {9, 10, 3, 4};
    int cols_pins[4] = {5, 10, 6, 8};

    for (int r = 0; r < 4; r++)
    {
        // drive all rows high
        for (int i = 0; i < 4; i++)
            rows_ports[i]->ODR |= MASK(rows_pins[i]);

        // drive one row low
        rows_ports[r]->ODR &= ~MASK(rows_pins[r]);
        delay_ms(2);

        // check each column
        for (int c = 0; c < 4; c++)
        {
            if (!(GPIOB->IDR & MASK(cols_pins[c])))
            {
                delay_ms(20);
                return keymap[r][c];
            }
        }
    }
    return 0;
}
