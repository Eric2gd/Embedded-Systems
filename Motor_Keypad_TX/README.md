# Motor_Keypad_TX

STM32F091RCTx â€” Keypad + LCD remote transmitter for motor/robot control.

## What it does

Reads a 4Ã—4 keypad and sends single-character commands over UART to a receiving motor-driver board. An LCD provides real-time feedback of the current command.

| Key | Action | LCD display |
|-----|--------|-------------|
| A | Forward | "Moving Forward" |
| B | Backward | "Moving Backward" |
| C | Left | "Turning Left" |
| D | Right | "Turning Right" |
| 1 | Rotate axis | "Rotating Axis" |
| 2 | Stop | "Stopped" |

Startup message: "REMOTE READY". The LCD clears on each new keypress and shows "Sent via UART" before updating to the direction label.

## Custom modules

| Module | Files | Purpose |
|--------|-------|---------|
| LCD | `lcd.h/c` | HD44780 16Ã—2 display driver |
| Keypad | `keypadh.h/c` | 4Ã—4 matrix keypad scanner |
| RC | `RC.h/c` | UART character transmit |
| RC midB | `RC_midB.h/c` | Timer interrupt support |

## Key files

- [Core/Src/main.c](Core/Src/main.c) â€” main control loop
- [RX_controlled.ioc](RX_controlled.ioc) â€” STM32CubeMX pin configuration

## Build

Open in STM32CubeIDE and build the `Debug` configuration.
