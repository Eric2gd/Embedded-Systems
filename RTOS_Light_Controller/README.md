# RTOS_Light_Controller

STM32F091RCTx â€” Multi-task FreeRTOS light-level controller with LCD, UART, and power management.

## What it does

A complete embedded system with 8 concurrent FreeRTOS tasks that coordinate to read ambient light, drive an LED via PWM, display status on an LCD, transmit data over UART, and manage power modes.

| Task | Period | Responsibility |
|------|--------|----------------|
| `Task_ADC_Reading` | 100 ms | Reads ADC channels, applies smoothing filter |
| `Task_LED_Control` | 300 ms | Maps filtered light to PWM duty cycle |
| `Task_Alarm` | â€” | Triggers alarm when light crosses threshold |
| `Task_Power` | â€” | Manages sleep/stop/standby transitions |
| `Task_UART` | â€” | Sends status strings over USART2 |
| `Task_Heartbeat` | â€” | Periodic LED heartbeat to confirm system alive |
| `Task_Display` | â€” | Updates 16Ã—2 LCD with current state |
| `Task_IWDG` | â€” | Services the independent watchdog |

Shared data (`shared_avg_filtered`, `shared_pwm_percent`, `alarm_active`) is protected using FreeRTOS critical sections.

## Power states

| State | Display |
|-------|---------|
| `DISP_STARTUP` | Init screen |
| `DISP_NORMAL` | Live sensor readings |
| `DISP_SLEEP` | Light sleep (`__WFI`) |
| `DISP_STOP` | Stop mode |
| `DISP_STANDBY` | Deepest sleep |

## Key files

- [Core/Src/main.c](Core/Src/main.c) â€” task definitions and scheduler start
- [Core/Src/freertos.c](Core/Src/freertos.c) â€” FreeRTOS hook implementations
- [Middlewares/](Middlewares/) â€” FreeRTOS v10 source
- [Final_Project.ioc](Final_Project.ioc) â€” STM32CubeMX pin configuration

## Build

Open in STM32CubeIDE and build the `Debug` configuration.
