# IWDG_Power_Modes

STM32F091RCTx â€” Watchdog timer and power mode exploration.

## What it does

A single-file collection of three independent demos, selectable via `#define`. The active build is `#define SLEEP`.

| `#define` | Mode | Description |
|-----------|------|-------------|
| `IWDG_DEMO` | Watchdog basic | Red/Yellow/Green LED sequence; IWDG resets board if not serviced within 1 s |
| `IWDG2` | Watchdog fault | LED toggles 10Ã—, then enters infinite loop; IWDG resets to recover |
| `SLEEP` *(active)* | Power modes | Slow LED blink, then enters stop mode; button (PC13 falling edge) wakes the MCU and causes a fast triple blink |

### SLEEP mode details

- `setup_sleep_mode()` â€” light sleep (`SLEEPDEEP=0`, `__WFI`) 
- `setup_stop_mode()` â€” stop mode (`SLEEPDEEP=1`, `PDDS=0`, `__WFI`)
- `setup_standby_sleep()` â€” standby mode (`SLEEPDEEP=1`, `PDDS=1`, `__WFI`)

Currently calls `setup_stop_mode()` in the main loop.

## Pin mapping (SLEEP mode)

| Signal | Pin |
|--------|-----|
| Onboard LED | PA5 |
| Wakeup button | PC13 (EXTI13, falling edge) |

## Pin mapping (IWDG modes)

| Signal | Pin |
|--------|-----|
| Red LED | PA9 |
| Yellow LED | PC7 |
| Green LED | PB6 |

## Key files

- [Core/Src/main.c](Core/Src/main.c) â€” all three demo implementations
- [WDG.ioc](WDG.ioc) â€” STM32CubeMX pin configuration

## Build

Open in STM32CubeIDE. Switch the active `#define` in `main.c` to select a demo, then rebuild.
