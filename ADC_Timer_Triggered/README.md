# ADC_Timer_Triggered

STM32F091RCTx â€” Timer-triggered ADC with dual-channel scanning.

## What it does

Reads two analog sensors alternately â€” a potentiometer on PA1 and an LDR (light-dependent resistor) on PA6 â€” and prints their raw 12-bit values over USART2 using `printf`.

- TIM3 generates a 1 Hz update event that hardware-triggers the ADC
- An ADC end-of-conversion interrupt fires after each sample
- Inside the ISR, the channel is swapped (PA1 â†’ PA6 â†’ PA1 â€¦) and the next conversion is armed
- USART2 (PA2 TX) is configured for 9600 baud; `_write` is overridden to redirect `printf`

## Hardware

| Signal | Pin |
|--------|-----|
| Potentiometer | PA1 (ADC CH1) |
| LDR | PA6 (ADC CH6) |
| USART2 TX | PA2 |

## Key files

- [Core/Src/main.c](Core/Src/main.c) â€” all setup and ISR logic
- [ADC_Nathan.ioc](ADC_Nathan.ioc) â€” STM32CubeMX pin configuration

## Build

Open in STM32CubeIDE and build the `Debug` configuration.
