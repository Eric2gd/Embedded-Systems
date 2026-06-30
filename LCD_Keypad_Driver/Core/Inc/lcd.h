#ifndef LCD_H
#define LCD_H

#define CLEAR_MEMORY          0x01
#define RESET_TO_HOME         0x02
#define CURSOR_INCREMENT_MODE 0x06
#define DISPLAYON_CURSOR_OFF  0x0C
#define EIGHT_BIT_DATA        0x38
#define GOTO_FIRST_LINE       0x80
#define GOTO_SECOND_LINE      0xC0

void lcd_init(void);
void lcd_clear(void);
void lcd_gotoXY(unsigned char column, unsigned char row);
void lcd_print_string(char *s);

#endif
