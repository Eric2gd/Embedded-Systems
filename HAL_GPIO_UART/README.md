# HAL_GPIO_UART

STM32F091RCTx â€” HAL scaffold with GPIO and UART2.

## What it does

CubeMX-generated project template with USART2 initialized at 115200 baud and basic GPIO configured. This is the starting point / scaffold for Lab 11. User application code belongs in the `USER CODE` sections of [Core/Src/main.c](Core/Src/main.c).

## Hardware

| Signal | Pin |
|--------|-----|
| USART2 TX | PA2 |
| USART2 RX | PA3 |
| Onboard LED | PA5 |
| User button | PC13 |

## Key files

- [Core/Src/main.c](Core/Src/main.c) â€” HAL init and peripheral setup
- [Lab11.ioc](Lab11.ioc) â€” STM32CubeMX pin configuration

## Build

Open in STM32CubeIDE and build the `Debug` configuration.
