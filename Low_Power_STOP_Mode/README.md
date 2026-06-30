# Low_Power_STOP_Mode

STM32F091RCTx â€” STOP mode low-power demonstration with EXTI wake-up.

## What it does

Shows how to enter and exit STM32 STOP mode using a GPIO interrupt:

1. Initializes LED on PA1 and button interrupt on PA0
2. Blinks the LED once to confirm startup
3. Enters STOP mode via `__WFI()` â€” MCU halts, clocks stop
4. On PA0 falling edge (EXTI line 0), the MCU wakes up
5. Re-initializes GPIO (STOP mode can corrupt MODER registers)
6. Blinks LED forever to confirm successful wake

## Custom modules

| Module | Files | Purpose |
|--------|-------|---------|
| GPIO | `gpio.h/c` | LED (PA1) + button (PA0) setup |
| EXTI | `exti.h/c` | EXTI0 interrupt configuration |
| Stop mode | `stopmode.h/c` | SCR/PWR registers + `__WFI` |

## Key files

- [Core/Src/main.c](Core/Src/main.c) â€” startup, sleep entry, wake sequence
- [Core/Src/stopmode.c](Core/Src/stopmode.c) â€” STOP mode entry
- [Core/Src/exti.c](Core/Src/exti.c) â€” EXTI0 setup
- [Lab13.ioc](Lab13.ioc) â€” STM32CubeMX pin configuration

## Build

Open in STM32CubeIDE and build the `Debug` configuration.
