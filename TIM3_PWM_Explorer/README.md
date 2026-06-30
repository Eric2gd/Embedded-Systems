# TIM3_PWM_Explorer

STM32F091RCTx â€” Timer and PWM exploration using TIM3.

## What it does

A single-file exploration of multiple TIM3 modes, selectable by `#define` at the top of `main.c`. The active build configuration is `#define PWM`.

| `#define` | Mode | Description |
|-----------|------|-------------|
| `BASIC_TIMER` | Polling | LED toggles every 1 s using `TIM_SR_UIF` flag |
| `BASIC_TIMER_INTERRUPTS` | IRQ | Same but interrupt-driven (500 ms) |
| `BASIC_OUTPUT_COMPARE` | OC toggle | PB4 toggles on TIM3 CH1 compare match |
| `BASIC_OUTPUT_COMPARE_WITH_INTERRUPT_FOR_TIMER` | OC + IRQ | OC toggle + interrupt drives onboard LED |
| `PWM` *(active)* | PWM | 20 ms period (100 kHz timer, ARR=1999); duty cycles 100/150/200 cycle through on PB4 (TIM3 CH1 AF1) |
| `INPUT_CAPTURE` | IC | PB5 captures TIM3 CH2 rising edges; value in `g_capture_value` |
| `INPUT_CAPTURE_PRINT` | IC + UART | Same but prints captured values via USART2 |

## Pin mapping (PWM mode)

| Signal | Pin |
|--------|-----|
| PWM output | PB4 (TIM3 CH1, AF1) |
| Onboard LED | PA5 |
| USART2 TX | PA2 (input-capture-print mode only) |

## Key files

- [Core/Src/main.c](Core/Src/main.c) â€” all mode implementations
- [PWM_HW.ioc](PWM_HW.ioc) â€” STM32CubeMX pin configuration

## Build

Open in STM32CubeIDE. Change the `#define` at the top of `main.c` to switch modes, then rebuild.
