# J1939_Speed_Controller

STM32F407VETx â€” J1939 CAN bus speed monitor with PI-controlled PWM output.

## What it does

Listens on a CAN bus for J1939 vehicle speed frames and automatically deploys/retracts an output (e.g. an aerodynamic actuator) based on vehicle speed:

- **Deploy** when EMA-filtered speed â‰¥ 85 km/h
- **Retract** when speed drops below 80 km/h (hysteresis)
- While deployed, a PI controller tracks a **Lambda = 2 ratio** (`duty = speed Ã— 0.01632`) for smooth PWM ramp-up (1.39 s rise time)
- Telemetry frames (state, filtered speed, PWM duty) are sent back over CAN for monitoring in SavvyCAN

Visual feedback on PB0 (solid ON = deployed, heartbeat blip = waiting, double blip = frame received).

## Architecture

| Module | File | Responsibility |
|--------|------|----------------|
| CAN driver | `can.h/c` | Init, Tx, Rx |
| PWM driver | `pwm.h/c` | TIM3 CH1 on PA6 |
| GPIO | `gpio.h/c` | LED (PB0), init |
| J1939 | `j1939.h/c` | PGN extraction, speed decode |
| System init | `system_init.h/c` | Clock, peripheral init |

## Key constants

| Constant | Value | Meaning |
|----------|-------|---------|
| `SPEED_THRESHOLD_ON` | 85.0 km/h | Deploy trigger |
| `SPEED_THRESHOLD_OFF` | 80.0 km/h | Retract trigger |
| `EMA_ALPHA` | 0.3 | Speed filter aggressiveness |
| `PI_KP / PI_KI` | 0.008 / 0.012 | PI gains |

## Key files

- [Core/Src/main.c](Core/Src/main.c) â€” main loop, CAN frame processing, state machine
- [Core/Inc/j1939.h](Core/Inc/j1939.h) â€” J1939 PGN and speed decode
- [CAPSTONE_MODULAR.ioc](CAPSTONE_MODULAR.ioc) â€” STM32CubeMX pin configuration

## Build

Open in STM32CubeIDE and build the `Debug` configuration. Requires a CAN transceiver connected to the STM32F4 CAN1 pins.
