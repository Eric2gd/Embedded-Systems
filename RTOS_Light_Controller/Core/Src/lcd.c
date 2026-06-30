#include "lcd.h"
#include "stm32f0xx.h"
#include <string.h>


// Assign each LCD control and data line to its corresponding GPIO port and pin
#define LCD_RS_PORT GPIOB
#define LCD_RS_PIN  0     // Register select: controls command/data mode

#define LCD_E_PORT  GPIOC
#define LCD_E_PIN   1     // Enable: triggers LCD to latch data

#define LCD_D0_PORT GPIOC
#define LCD_D0_PIN  0     // Data bit 0
#define LCD_D1_PORT GPIOB
#define LCD_D1_PIN  8     // Data bit 1
#define LCD_D2_PORT GPIOB
#define LCD_D2_PIN  9     // Data bit 2
#define LCD_D3_PORT GPIOA
#define LCD_D3_PIN  7     // Data bit 3
#define LCD_D4_PORT GPIOB
#define LCD_D4_PIN  6     // Data bit 4
#define LCD_D5_PORT GPIOC
#define LCD_D5_PIN  7     // Data bit 5
#define LCD_D6_PORT GPIOB
#define LCD_D6_PIN  10    // Data bit 6
#define LCD_D7_PORT GPIOB
#define LCD_D7_PIN  4     // Data bit 7

/* ================= LOW LEVEL HELPERS ================= */

// Simple blocking delay loop; approximate millisecond timing
static void delay_ms(uint32_t ms) {
    for(uint32_t i = 0; i < ms; i++)
        for(volatile uint32_t j = 0; j < 800; j++);
}

// Generate a high-to-low pulse on the Enable pin to latch data/command
static void pulse_enable(void) {
    LCD_E_PORT->BSRR = (1 << LCD_E_PIN);  // Set E high
    for(volatile int i = 0; i < 50; i++); // Short delay for LCD timing
    LCD_E_PORT->BRR  = (1 << LCD_E_PIN);  // Set E low
}

// Output a full 8-bit value to the LCD data lines
static void write_data_pins(uint8_t d) {
    (d & 0x01) ? (LCD_D0_PORT->BSRR = (1<<LCD_D0_PIN)) : (LCD_D0_PORT->BRR = (1<<LCD_D0_PIN));
    (d & 0x02) ? (LCD_D1_PORT->BSRR = (1<<LCD_D1_PIN)) : (LCD_D1_PORT->BRR = (1<<LCD_D1_PIN));
    (d & 0x04) ? (LCD_D2_PORT->BSRR = (1<<LCD_D2_PIN)) : (LCD_D2_PORT->BRR = (1<<LCD_D2_PIN));
    (d & 0x08) ? (LCD_D3_PORT->BSRR = (1<<LCD_D3_PIN)) : (LCD_D3_PORT->BRR = (1<<LCD_D3_PIN));
    (d & 0x10) ? (LCD_D4_PORT->BSRR = (1<<LCD_D4_PIN)) : (LCD_D4_PORT->BRR = (1<<LCD_D4_PIN));
    (d & 0x20) ? (LCD_D5_PORT->BSRR = (1<<LCD_D5_PIN)) : (LCD_D5_PORT->BRR = (1<<LCD_D5_PIN));
    (d & 0x40) ? (LCD_D6_PORT->BSRR = (1<<LCD_D6_PIN)) : (LCD_D6_PORT->BRR = (1<<LCD_D6_PIN));
    (d & 0x80) ? (LCD_D7_PORT->BSRR = (1<<LCD_D7_PIN)) : (LCD_D7_PORT->BRR = (1<<LCD_D7_PIN));
}

// Send a command byte to the LCD (RS low)
static void lcd_cmd(uint8_t cmd) {
    LCD_RS_PORT->BRR = (1 << LCD_RS_PIN);  // Set RS low for command
    write_data_pins(cmd);                  // Output command to data pins
    pulse_enable();                        // Latch command
    delay_ms(2);                           // Small delay for LCD execution
}

// Send a data byte to the LCD (RS high)
static void lcd_data(uint8_t data) {
    LCD_RS_PORT->BSRR = (1 << LCD_RS_PIN); // Set RS high for data
    write_data_pins(data);                 // Output character to data pins
    pulse_enable();                        // Latch data
    delay_ms(2);                           // Small delay for LCD execution
}

/* ================= GPIO INITIALIZATION ================= */

// Configure all LCD pins as push-pull outputs with GPIO clocks enabled
void lcd_gpio_init(void) {
    RCC->AHBENR |= RCC_AHBENR_GPIOAEN |
                   RCC_AHBENR_GPIOBEN |
                   RCC_AHBENR_GPIOCEN;

    // Helper macro: set pin as general output
    #define GPIO_OUT(port, pin) \
        do { \
            port->MODER &= ~(3 << ((pin) * 2)); \
            port->MODER |=  (1 << ((pin) * 2)); \
        } while(0)

    // Initialize all data and control pins
    GPIO_OUT(GPIOA, LCD_D3_PIN);

    GPIO_OUT(GPIOB, LCD_RS_PIN);
    GPIO_OUT(GPIOB, LCD_D1_PIN);
    GPIO_OUT(GPIOB, LCD_D2_PIN);
    GPIO_OUT(GPIOB, LCD_D4_PIN);
    GPIO_OUT(GPIOB, LCD_D6_PIN);
    GPIO_OUT(GPIOB, LCD_D7_PIN);

    GPIO_OUT(GPIOC, LCD_E_PIN);
    GPIO_OUT(GPIOC, LCD_D0_PIN);
    GPIO_OUT(GPIOC, LCD_D5_PIN);
}

/* ================= PUBLIC API ================= */

// Initialize LCD and configure default display mode
void lcd_init(void) {
    lcd_gpio_init();          // Set up pins and clocks
    delay_ms(40);             // Wait for LCD to power up
    lcd_cmd(LCD_FUNCTION_8BIT);
    lcd_cmd(LCD_DISPLAY_ON);
    lcd_cmd(LCD_CLEAR);
    lcd_cmd(LCD_ENTRY_INC);   // Auto-increment cursor
}

// Clear LCD screen
void lcd_clear(void) {
    lcd_cmd(LCD_CLEAR);
}

// Move cursor to specific column and row
void lcd_gotoXY(uint8_t col, uint8_t row) {
    lcd_cmd((row == 0 ? LCD_ROW1 : LCD_ROW2) + col);
}

// Send a single character to the display
void lcd_print_char(char c) {
    lcd_data(c);
}

// Print a null-terminated string
void lcd_print_string(char *s) {
    while(*s) lcd_data(*s++);
}

// Print signed integer value
void lcd_print_int(int num) {
    char buf[12];
    int i = 0;

    if (num == 0) {
        lcd_print_char('0');
        return;
    }

    if (num < 0) {
        lcd_print_char('-');
        num = -num;
    }

    while (num > 0) {
        buf[i++] = '0' + (num % 10);
        num /= 10;
    }

    while (i--) {
        lcd_print_char(buf[i]);
    }
}

// Print unsigned integer with fixed width, padded with leading zeros
void lcd_print_uint_padded(uint16_t num, uint8_t width) {
    char buf[6];

    for (int i = width - 1; i >= 0; i--) {
        buf[i] = (num % 10) + '0';
        num /= 10;
    }

    for (int i = 0; i < width; i++) {
        lcd_print_char(buf[i]);
    }
}

// Center a string on the specified row (16-character LCD)
void lcd_print_centered(char *s, uint8_t row) {
    uint8_t len = strlen(s);
    uint8_t col = (len < 16) ? (16 - len) / 2 : 0;
    lcd_gotoXY(col, row);
    lcd_print_string(s);
}
