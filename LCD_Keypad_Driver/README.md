# LCD_Keypad_Driver

STM32F091RCTx â€” 16Ã—2 LCD display driver with 4Ã—4 matrix keypad input.

## What it does

Displays "Press sth" on an HD44780-compatible 16Ã—2 LCD. When a key is pressed on the 4Ã—4 keypad, the LCD clears and shows which key was pressed.

## Pin mapping

### LCD (8-bit parallel mode)

| LCD Signal | MCU Pin |
|-----------|---------|
| RS | PA0 |
| E | PA1 |
| D0 | PC0 |
| D1 | PC1 |
| D2 | PA4 |
| D3 | PC7 |
| D4 | PA5 |
| D5 | PA6 |
| D6 | PA7 |
| D7 | PA8 |
| R/W | GND |

### Keypad (4Ã—4 matrix)

| Signal | MCU Pin |
|--------|---------|
| Row 1 | PA9 |
| Row 2 | PA10 |
| Row 3 | PB3 |
| Row 4 | PB4 |
| Col 1 | PB5 |
| Col 2 | PB10 |
| Col 3 | PB6 |
| Col 4 | PB8 |

## Key files

- [Core/Src/main.c](Core/Src/main.c) â€” application loop
- [Core/Src/lcd.c](Core/Src/lcd.c) â€” LCD driver
- [Core/Src/keypad.c](Core/Src/keypad.c) â€” keypad scanner
- [LCD.ioc](LCD.ioc) â€” STM32CubeMX pin configuration

## Build

Open in STM32CubeIDE and build the `Debug` configuration.
