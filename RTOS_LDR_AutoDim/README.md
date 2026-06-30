# RTOS_LDR_AutoDim

STM32F091RCTx â€” FreeRTOS ambient-light controller with watchdog health monitoring.

## What it does

Reads three LDR (light-dependent resistor) sensors and automatically adjusts an LED's brightness via PWM â€” brighter when darker. Five concurrent FreeRTOS tasks coordinate via semaphores:

| Task | Priority | Period | Responsibility |
|------|----------|--------|----------------|
| `vWatchdogTask` | 4 (highest) | 500 ms | Services IWDG only if all other tasks check in |
| `vLightSensingTask` | 3 | 300 ms | Reads 3Ã— LDR channels, applies moving-average filter |
| `vPWMControlTask` | 2 | event-driven | Inverts light reading â†’ PWM duty cycle |
| `vUSARTTask` | 2 | 1 s | Sends `LDR1:â€¦ LDR2:â€¦ AVG:â€¦ PWM:%` over UART |
| `vHeartbeatTask` | 1 (lowest) | 2 s | Double-blinks an LED to show system is alive |

The watchdog task uses a counting semaphore: each healthy task gives one token per cycle. If fewer than 3 tokens arrive within 500 ms, the IWDG is not serviced and the MCU resets.

A shutdown button (PA14) toggles between `SYSTEM_ACTIVE` and `SYSTEM_STANDBY` (low-power stop mode). A health button (PA15) beeps twice to confirm the system is responsive.

## Alarm

If the average light reading drops below 820 (â‰ˆ20% of 4095), `Alarm_Trigger()` fires.

## Custom modules

| Module | Files | Purpose |
|--------|-------|---------|
| ADC manager | `adc_manager.h/c` | Multi-channel ADC reads |
| Filter | `filter.h/c` | Per-channel moving-average filter |
| PWM controller | `pwm_controller.h/c` | TIM-based LED dimming |
| USART comm | `usart_comm.h/c` | UART string output |
| Alarm manager | `alarm_manager.h/c` | Buzzer/LED alarm |
| Watchdog manager | `watchdog_manager.h/c` | IWDG setup and refresh |
| Heartbeat | `heartbeat.h/c` | Periodic status LED |

## Clock

48 MHz via HSI PLL (`HSI/2 Ã— 12`).

## Key files

- [Core/Src/main.c](Core/Src/main.c) â€” task creation, shared data, ISR handlers
- [Core/Inc/](Core/Inc/) â€” module headers
- [Final_Project_RTOS.ioc](Final_Project_RTOS.ioc) â€” STM32CubeMX pin configuration

## Build

Open in STM32CubeIDE and build the `Debug` configuration. A compiled `Final_Project_RTOS.elf` is included in the Debug folder.
