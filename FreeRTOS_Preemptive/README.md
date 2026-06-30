# FreeRTOS_Preemptive

STM32F091RCTx â€” FreeRTOS task scheduling with ISR-to-task semaphore.

## What it does

Three FreeRTOS tasks run concurrently and share the CPU via the preemptive scheduler:

| Task | Pin | Behaviour |
|------|-----|-----------|
| `TaskBlink500` | PA5 | Toggles every 500 ms |
| `TaskBlink200` | PA4 | Toggles every 200 ms |
| `TaskInterruptBlink` | PA6 | Blinks 5Ã— at 200 ms spacing on each PB8 button press |

A falling-edge EXTI interrupt on PB8 signals `TaskInterruptBlink` via `xSemaphoreGiveFromISR`. `portYIELD_FROM_ISR` ensures an immediate context switch if the task has higher priority.

## Key concepts

- Preemptive FreeRTOS scheduler on Cortex-M0
- Binary semaphore for ISR â†’ task deferred processing
- `vTaskDelay` for non-blocking periodic timing
- EXTI on PB8 with NVIC priority 2

## Key files

- [Core/Src/main.c](Core/Src/main.c) â€” tasks, ISR, scheduler start
- [Middlewares/](Middlewares/) â€” FreeRTOS kernel source
- [RTOS.ioc](RTOS.ioc) â€” STM32CubeMX pin configuration

## Build

Open in STM32CubeIDE and build the `Debug` configuration.
