#ifndef LCD_H
#define LCD_H

#include <stdint.h>

/* ================= LCD COMMANDS ================= */
#define LCD_CLEAR           0x01    // Clear display
#define LCD_HOME            0x02    // Move cursor to home position
#define LCD_ENTRY_INC       0x06    // Move cursor right after each char
#define LCD_DISPLAY_ON      0x0C    // Turn on display, no cursor
#define LCD_FUNCTION_8BIT   0x38    // 8-bit mode, 2 lines, 5x8 font

#define LCD_ROW1            0x80    // DDRAM address row 1
#define LCD_ROW2            0xC0    // DDRAM address row 2

#define LCD_COLS            16      // Number of columns

// Initialize GPIO pins for LCD
void lcd_gpio_init(void);

// Initialize LCD (send startup commands)
void lcd_init(void);

// Clear the LCD screen
void lcd_clear(void);

// Move cursor to column 'col', row 'row'
void lcd_gotoXY(uint8_t col, uint8_t row);

// Print a single character at current cursor
void lcd_print_char(char c);

// Print a string starting at current cursor
void lcd_print_string(char *s);

// Print a signed integer
void lcd_print_int(int num);

// Print an unsigned integer padded to 'width' digits
void lcd_print_uint_padded(uint16_t num, uint8_t width);

// Print a string centered on specified row
void lcd_print_centered(char *s, uint8_t row);

#endif // LCD_H
