# Rover_Keypad_TX

STM32F091RCTx â€” Keypad-driven rover remote controller with LCD feedback.

## What it does

Acts as the **transmitter** side of a remote-controlled rover. A 4Ã—4 keypad maps keys to directional commands that are sent as characters over UART. An LCD shows the last command sent.

| Key | Command | LCD display |
|-----|---------|-------------|
| A | Forward | "Moving Forward" |
| B | Backward | "Moving Backward" |
| C | Left | "Turning Left" |
| D | Right | "Turning Right" |
| 1 | Rotate axis | "Rotating Axis" |
| 2 | Stop | "Stopped" |

Each keypress sends the character via `send_char()` over UART and updates the LCD. The LCD also shows "REMOTE READY" on startup.

## Custom modules

| Module | Files | Purpose |
|--------|-------|---------|
| LCD | `lcd.h/c` | HD44780 16Ã—2 display driver |
| Keypad | `keypadh.h/c` | 4Ã—4 matrix scanner |
| RC | `RC.h/c` | UART transmit helpers |
| RC midB | `RC_midB.h/c` | Timer interrupt for periodic tasks |

## Key files

- [Core/Src/main.c](Core/Src/main.c) â€” keypad poll loop, command dispatch, LCD updates
- [Midsem_Rover.ioc](Midsem_Rover.ioc) â€” STM32CubeMX pin configuration

## Build

Open in STM32CubeIDE and build the `Debug` configuration. Pair with a receiver board running a motor driver to form the complete rover system.
