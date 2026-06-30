# DMA_UART_Streaming

STM32F091RCTx â€” DMA-driven UART transmission, two implementations compared.

## What it does

Continuously streams a verse ("There was an old man named Michael Finneganâ€¦") over UART using DMA, without CPU involvement in each byte transfer. Contains two implementations toggled by `#define`:

| `#define` | Implementation | Notes |
|-----------|---------------|-------|
| `USART_TX_ORIGINAL` | Dual-UART DMA | USART1 TX via DMA1 Ch2; USART2 mirrors byte-by-byte for monitoring |
| `USART_NATHAN` *(active)* | Single-UART DMA | USART2 TX via DMA1 Ch2; cleaner channel select using `DMA1_CSELR` |

### Active implementation (`USART_NATHAN`)

- PA2 configured as USART2 TX (AF1)
- DMA1 Channel 2 mapped to USART2_TX (`CSELR[7:4] = 0010`)
- `setup_DMA_copy()` arms the transfer; a global flag `g_start_new_transfer` prevents overlapping transfers
- Transfer-complete ISR clears flags and re-enables the flag for the next iteration

## Key files

- [Core/Src/main.c](Core/Src/main.c) â€” both DMA implementations
- [whatsapp_job.ioc](whatsapp_job.ioc) â€” STM32CubeMX pin configuration

## Build

Open in STM32CubeIDE. To switch implementations, change the active `#define` at the top of `main.c` and rebuild.
