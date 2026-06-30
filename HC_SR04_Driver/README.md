# HC_SR04_Driver

STM32F091RCTx â€” HC-SR04 ultrasonic distance sensor driver.

## What it does

Measures distance using an HC-SR04 sensor and prints the result to a serial terminal every ~500 ms.

- `Ultrasonic_Init()` configures the trigger and echo pins
- `Ultrasonic_Read()` sends a 10 Âµs trigger pulse, times the echo with an input capture, and returns the distance in centimetres
- USART2 is configured for 9600 baud; `printf` is redirected via `_write` override
- Output format: `Distance: 23.45 cm`

## Key files

- [Core/Src/main.c](Core/Src/main.c) â€” main loop and UART setup
- [Core/Src/ultrasonic.c](Core/Src/ultrasonic.c) â€” sensor driver
- [Core/Inc/ultrasonic.h](Core/Inc/ultrasonic.h) â€” driver interface
- [ULTRASONIC.ioc](ULTRASONIC.ioc) â€” STM32CubeMX pin configuration

## Build

Open in STM32CubeIDE and build the `Debug` configuration. Connect HC-SR04 Trig and Echo pins per the `ultrasonic.c` configuration.
