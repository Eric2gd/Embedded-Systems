#include "stm32f0xx_hal.h"
#include "string.h"

/* Function prototypes */
void SystemClock_Config(void);
void GPIO_Init(void);
void UART1_Init(void);
void sendCommand(const char *cmd);
void delay_ms(uint32_t ms);

/* Global UART handle */
UART_HandleTypeDef huart1;

int main(void)
{
  HAL_Init();
  SystemClock_Config();
  GPIO_Init();
  UART1_Init();

  delay_ms(2000); // wait for HC-05 to power up

  // --- Send AT commands ---
  sendCommand("AT");                     // test
  delay_ms(1000);
  sendCommand("AT+NAME=DohMens");   // rename module
  delay_ms(1000);
  sendCommand("AT+NAME?");               // verify
  delay_ms(1000);
  sendCommand("AT+UART?");               // check baud rate
  delay_ms(1000);
  sendCommand("AT+VERSION?");            // firmware version
  delay_ms(1000);

  while (1)
  {
    // loop forever
  }
}

/* -------------------------------------------------------- */
/* UART1 Initialization: PA9 (TX), PA10 (RX), 38400 baud    */
/* -------------------------------------------------------- */
void UART1_Init(void)
{
  __HAL_RCC_USART1_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();

  GPIO_InitTypeDef GPIO_InitStruct = {0};

  // PA9 -> TX
  GPIO_InitStruct.Pin = GPIO_PIN_9;
  GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
  GPIO_InitStruct.Alternate = GPIO_AF1_USART1;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  // PA10 -> RX
  GPIO_InitStruct.Pin = GPIO_PIN_10;
  GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
  GPIO_InitStruct.Alternate = GPIO_AF1_USART1;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  huart1.Instance = USART1;
  huart1.Init.BaudRate = 38400; // default AT mode speed
  huart1.Init.WordLength = UART_WORDLENGTH_8B;
  huart1.Init.StopBits = UART_STOPBITS_1;
  huart1.Init.Parity = UART_PARITY_NONE;
  huart1.Init.Mode = UART_MODE_TX_RX;
  huart1.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart1.Init.OverSampling = UART_OVERSAMPLING_16;
  HAL_UART_Init(&huart1);
}

/* -------------------------------------------------------- */
/* GPIO Init (optional LED indicator on PC8 or PC9)         */
/* -------------------------------------------------------- */
void GPIO_Init(void)
{
  __HAL_RCC_GPIOC_CLK_ENABLE();
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  GPIO_InitStruct.Pin = GPIO_PIN_8;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);
}

/* -------------------------------------------------------- */
/* System Clock: HSI @ 48 MHz                               */
/* -------------------------------------------------------- */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /* Configure HSI as clock source (8 MHz) with PLL = 12 → 48 MHz */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;    // ✅ Correct for STM32F0
  RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL12;           // ✅ Correct field name
  HAL_RCC_OscConfig(&RCC_OscInitStruct);

  /* Select PLL as system clock source and configure bus clocks */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK |
                                RCC_CLOCKTYPE_PCLK1;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;

  HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_1); // ✅ Fix for FLASH_LATENCY_1 macro
}

/* -------------------------------------------------------- */
/* Send AT command with CR+LF                               */
/* -------------------------------------------------------- */
void sendCommand(const char *cmd)
{
  HAL_UART_Transmit(&huart1, (uint8_t*)cmd, strlen(cmd), HAL_MAX_DELAY);
  HAL_UART_Transmit(&huart1, (uint8_t*)"\r\n", 2, HAL_MAX_DELAY);
}

/* -------------------------------------------------------- */
/* Simple delay using HAL                                   */
/* -------------------------------------------------------- */
void delay_ms(uint32_t ms)
{
  HAL_Delay(ms);
}
