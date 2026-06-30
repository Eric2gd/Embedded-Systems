# UART_RX_Polling

STM32F091RCTx â€” UART receive-to-blink mapping (Lab 1).

## What it does

Demonstrates basic UART receive (polling) and GPIO output. The board listens on USART1 for a single ASCII character, triggers a corresponding LED blink pattern on PA5, and echoes the character back on USART2.

| Received char | Blink count | Duration |
|---------------|-------------|----------|
| `a` | 5 | fast |
| `b` | 4 | fast |
| `c`â€“`e` | 3â€“1 | fast |
| `f`â€“`j` | 5â€“1 | medium |
| `k`â€“`o` | 5â€“1 | slow |
| `p`â€“`z` | 5â€“1 | slower |
| `0`â€“`9` | varies | slowest |
| anything else | 3 | very fast |

Two UART ports used simultaneously:
- **USART1** (PA9, AF1) â€” receives input characters (no echo)
- **USART2** (PA2, AF1) â€” echoes the character back to terminal

Both run at 9600 baud, 8N1.

## Key files

- [Core/Src/main.c](Core/Src/main.c) â€” UART setup and receive loop
- [lab_01.ioc](lab_01.ioc) â€” STM32CubeMX pin configuration

## Build

Open in STM32CubeIDE and build the `Debug` configuration.
