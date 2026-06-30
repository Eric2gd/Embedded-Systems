# DMA_UART_TX

STM32F091RCTx â€” DMA-driven UART transmission (no CPU polling).

## What it does

Continuously streams a fixed string (`"There was an old man named Michael Finnigan\n"`) to USART2 using DMA1 Channel 2, without the CPU being involved in each byte transfer.

- DMA1 Ch2 is mapped to USART2_TX (`CSELR = 1001`)
- A transfer-complete interrupt clears the channel and sets a `dma_ready` flag
- The main loop re-arms the next transfer as soon as the previous one finishes
- Demonstrates memory-to-peripheral DMA with interrupt completion signalling

## Hardware

| Signal | Pin |
|--------|-----|
| USART2 TX | PA2 |

Baud rate: 9600 @ 8 MHz HSI (`BRR = 0x341`).

## Key files

- [Core/Src/main.c](Core/Src/main.c) â€” all DMA, USART, and GPIO setup
- [DMA.ioc](DMA.ioc) â€” STM32CubeMX pin configuration

## Build

Open in STM32CubeIDE and build the `Debug` configuration.
