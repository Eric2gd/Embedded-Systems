# FreeRTOS_Preemptive_v2

STM32F091RCTx â€” Second iteration of the FreeRTOS task/semaphore exercise.

## What it does

An updated version of the [RTOS](../RTOS/) project with the same three-task structure (PA5 @ 500 ms, PA4 @ 200 ms, PA6 interrupt-driven Ã— 5 blinks on PB8 press) but with a cleaner implementation â€” the interrupt task no longer drains queued semaphore signals, so each button press produces exactly one blink sequence as intended.

This version also carries a HAL-generated scaffold (USART2 at 115200 baud) for future UART debug output.

## Differences from RTOS

| Feature | RTOS | RTOS_v2 |
|---------|------|---------|
| Semaphore drain loop | Yes (prevents extra blinks from spam) | No |
| UART scaffold | No | Yes (USART2 115200) |
| Comments | Extensive | Minimal |

## Key files

- [Core/Src/main.c](Core/Src/main.c) â€” tasks, ISR, scheduler
- [RTOS_v2.ioc](RTOS_v2.ioc) â€” STM32CubeMX pin configuration

## Build

Open in STM32CubeIDE and build the `Debug` configuration.
