# RTOS_EXTI_Semaphore

STM32F091RCTx â€” FreeRTOS multitasking with interrupt-driven semaphore signalling.

## What it does

Three concurrent FreeRTOS tasks run on the STM32F0, demonstrating task scheduling and ISR-to-task communication via a binary semaphore:

| Task | Pin | Behaviour |
|------|-----|-----------|
| `TaskBlink500` | PA5 | Toggles every 500 ms |
| `TaskBlink200` | PA4 | Toggles every 200 ms |
| `TaskInterruptBlink` | PA6 | Blinks exactly 5Ã— at 200 ms intervals each time PB8 is pressed |

A falling-edge EXTI interrupt on PB8 gives a binary semaphore from the ISR. The interrupt task drains any queued signals before blinking, so button spam doesn't cause extra blink sequences.

## Key concepts demonstrated

- `xTaskCreate` / `vTaskDelay` / `vTaskDelayUntil`
- `xSemaphoreCreateBinary` / `xSemaphoreGiveFromISR` / `portYIELD_FROM_ISR`
- EXTI configuration on PB8 (falling edge, NVIC priority 2)

## Key files

- [Core/Src/main.c](Core/Src/main.c) â€” all tasks, ISR, and scheduler start
- [Lab12.ioc](Lab12.ioc) â€” STM32CubeMX pin configuration

## Build

Open in STM32CubeIDE and build the `Debug` configuration.
