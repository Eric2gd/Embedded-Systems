#include "lcd.h"
#include "main.h"

// ================= LCD PIN DEFINITIONS ===================
#define LCD_D0_PORT GPIOC
#define LCD_D0_PIN  0
#define LCD_D1_PORT GPIOC
#define LCD_D1_PIN  1
#define LCD_D2_PORT GPIOA
#define LCD_D2_PIN  4
#define LCD_D3_PORT GPIOC
#define LCD_D3_PIN  7
#define LCD_D4_PORT GPIOA
#define LCD_D4_PIN  5
#define LCD_D5_PORT GPIOA
#define LCD_D5_PIN  6
#define LCD_D6_PORT GPIOA
#define LCD_D6_PIN  7
#define LCD_D7_PORT GPIOA
#define LCD_D7_PIN  8

#define LCD_RS_PORT GPIOA
#define LCD_RS_PIN  0
#define LCD_E_PORT  GPIOA
#define LCD_E_PIN   1

// ================= LOW-LEVEL WRITES ===================
static void lcd_write_D0_D7(unsigned char data)
{
    (data & 0x01) ? (LCD_D0_PORT->ODR |= MASK(LCD_D0_PIN)) : (LCD_D0_PORT->ODR &= ~MASK(LCD_D0_PIN));
    (data & 0x02) ? (LCD_D1_PORT->ODR |= MASK(LCD_D1_PIN)) : (LCD_D1_PORT->ODR &= ~MASK(LCD_D1_PIN));
    (data & 0x04) ? (LCD_D2_PORT->ODR |= MASK(LCD_D2_PIN)) : (LCD_D2_PORT->ODR &= ~MASK(LCD_D2_PIN));
    (data & 0x08) ? (LCD_D3_PORT->ODR |= MASK(LCD_D3_PIN)) : (LCD_D3_PORT->ODR &= ~MASK(LCD_D3_PIN));
    (data & 0x10) ? (LCD_D4_PORT->ODR |= MASK(LCD_D4_PIN)) : (LCD_D4_PORT->ODR &= ~MASK(LCD_D4_PIN));
    (data & 0x20) ? (LCD_D5_PORT->ODR |= MASK(LCD_D5_PIN)) : (LCD_D5_PORT->ODR &= ~MASK(LCD_D5_PIN));
    (data & 0x40) ? (LCD_D6_PORT->ODR |= MASK(LCD_D6_PIN)) : (LCD_D6_PORT->ODR &= ~MASK(LCD_D6_PIN));
    (data & 0x80) ? (LCD_D7_PORT->ODR |= MASK(LCD_D7_PIN)) : (LCD_D7_PORT->ODR &= ~MASK(LCD_D7_PIN));
}

static void lcd_write_command(unsigned char command)
{
    delay_ms(2);
    LCD_RS_PORT->ODR &= ~MASK(LCD_RS_PIN);
    LCD_E_PORT->ODR &= ~MASK(LCD_E_PIN);
    lcd_write_D0_D7(command);
    LCD_E_PORT->ODR |= MASK(LCD_E_PIN);
    delay_ms(1);
    LCD_E_PORT->ODR &= ~MASK(LCD_E_PIN);
}

static void lcd_write_char(unsigned char data)
{
    delay_ms(2);
    LCD_RS_PORT->ODR |= MASK(LCD_RS_PIN);
    LCD_E_PORT->ODR &= ~MASK(LCD_E_PIN);
    lcd_write_D0_D7(data);
    LCD_E_PORT->ODR |= MASK(LCD_E_PIN);
    delay_ms(1);
    LCD_E_PORT->ODR &= ~MASK(LCD_E_PIN);
}

// ================= PUBLIC API ===================
void lcd_init(void)
{
    RCC->AHBENR |= RCC_AHBENR_GPIOAEN | RCC_AHBENR_GPIOCEN;

    GPIOA->MODER &= ~((3UL << (2 * 0)) | (3UL << (2 * 1)) |
                      (3UL << (2 * 4)) | (3UL << (2 * 5)) |
                      (3UL << (2 * 6)) | (3UL << (2 * 7)) |
                      (3UL << (2 * 8)));
    GPIOA->MODER |= ((1UL << (2 * 0)) | (1UL << (2 * 1)) |
                     (1UL << (2 * 4)) | (1UL << (2 * 5)) |
                     (1UL << (2 * 6)) | (1UL << (2 * 7)) |
                     (1UL << (2 * 8)));

    GPIOC->MODER &= ~((3UL << (2 * 0)) | (3UL << (2 * 1)) | (3UL << (2 * 7)));
    GPIOC->MODER |= ((1UL << (2 * 0)) | (1UL << (2 * 1)) | (1UL << (2 * 7)));

    delay_ms(40);
    lcd_write_command(EIGHT_BIT_DATA);
    lcd_write_command(DISPLAYON_CURSOR_OFF);
    lcd_write_command(CURSOR_INCREMENT_MODE);
    lcd_write_command(CLEAR_MEMORY);
    delay_ms(5);
}

void lcd_clear(void)
{
    lcd_write_command(CLEAR_MEMORY);
    delay_ms(5);
    lcd_write_command(RESET_TO_HOME);
}

void lcd_gotoXY(unsigned char column, unsigned char row)
{
    unsigned char address = (row == 0) ? (0x80 + column) : (0xC0 + column);
    lcd_write_command(address);
}

void lcd_print_string(char *s)
{
    while (*s)
        lcd_write_char(*s++);
}
