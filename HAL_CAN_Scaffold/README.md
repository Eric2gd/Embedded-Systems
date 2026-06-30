# HAL_CAN_Scaffold

STM32F091RCTx â€” HAL scaffold with CAN bus and UART2 configured.

## What it does

CubeMX-generated project with CAN (500 kbps) and USART2 (115200 baud) peripherals initialized. The main loop is empty â€” this is a starting point for CAN-based motor control testing.

CAN is configured in normal mode (not loopback) with prescaler 16. Add motor control commands in the `USER CODE` sections.

## Hardware

| Signal | Pin |
|--------|-----|
| CAN TX | PA12 |
| CAN RX | PA11 |
| USART2 TX | PA2 |
| USART2 RX | PA3 |
| Onboard LED | PA5 |
| User button | PC13 |

## Key files

- [Core/Src/main.c](Core/Src/main.c) â€” HAL init, CAN and UART setup
- [Test_motor.ioc](Test_motor.ioc) â€” STM32CubeMX pin configuration

## Build

Open in STM32CubeIDE and build the `Debug` configuration. A CAN transceiver (e.g. SN65HVD230) is required for bus communication.
