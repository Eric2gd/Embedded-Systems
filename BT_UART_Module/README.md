# BT_UART_Module

STM32F091RCTx â€” HAL scaffold for Bluetooth module communication over UART2.

## What it does

Configures USART2 at 115200 baud (8N1) alongside GPIO initialization. The project is a CubeMX-generated starting point for connecting a UART-based Bluetooth module (e.g. HC-05, HC-06). User application code goes in the `USER CODE` blocks in [Core/Src/main.c](Core/Src/main.c).

## Hardware

| Signal | Pin |
|--------|-----|
| USART2 TX | PA2 |
| USART2 RX | PA3 |

## Key files

- [Core/Src/main.c](Core/Src/main.c) â€” HAL init, clock config, UART init
- [BlueTooth.ioc](BlueTooth.ioc) â€” STM32CubeMX pin configuration

## Build

Open in STM32CubeIDE and build the `Debug` configuration.
