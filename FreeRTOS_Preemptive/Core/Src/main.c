#include "stm32f0xx.h"
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"

/* Task Handles */
TaskHandle_t tBlink500 = NULL;
TaskHandle_t tBlink200 = NULL;
TaskHandle_t tIntBlink  = NULL;

/* Binary semaphore used by ISR to signal interrupt task */
SemaphoreHandle_t xIntSemaphore = NULL;

void setupGPIO(void);
void setupEXTI(void);

/* ============================================================
   Task 1 — PA5 blinks every 500 ms
============================================================ */
void TaskBlink500(void *p)
{
    RCC->AHBENR |= RCC_AHBENR_GPIOAEN;
    GPIOA->MODER |= GPIO_MODER_MODER5_0;   /* PA5 output */

    while (1)
    {
        GPIOA->ODR ^= GPIO_ODR_5;
        vTaskDelay(pdMS_TO_TICKS(500));    /* 500 ms */
    }
}

/* ============================================================
   Task 2 — PA4 blinks every 200 ms
============================================================ */
void TaskBlink200(void *p)
{
    RCC->AHBENR |= RCC_AHBENR_GPIOAEN;
    GPIOA->MODER |= GPIO_MODER_MODER4_0;   /* PA4 output */

    while (1)
    {
        GPIOA->ODR ^= GPIO_ODR_4;
        vTaskDelay(pdMS_TO_TICKS(200));    /* 200 ms */
    }
}

/* ============================================================
   Interrupt Task — Blinks PA6 x 5 times @ 200 ms when PB8 triggers
============================================================ */
void TaskInterruptBlink(void *p)
{
    RCC->AHBENR |= RCC_AHBENR_GPIOAEN;
    GPIOA->MODER |= GPIO_MODER_MODER6_0;   /* PA6 output */

    while (1)
    {
        /* Wait forever for semaphore from ISR */
        if (xSemaphoreTake(xIntSemaphore, portMAX_DELAY) == pdTRUE)
        {
            /* PB8 interrupt occurred — blink PA6 5 times */
            for (int i = 0; i < 5; i++)
            {
                GPIOA->ODR ^= GPIO_ODR_6;
                vTaskDelay(pdMS_TO_TICKS(200));
            }
        }
    }
}

/* ============================================================
   MAIN
============================================================ */
int main(void)
{
    setupGPIO();
    setupEXTI();

    xIntSemaphore = xSemaphoreCreateBinary();
    configASSERT(xIntSemaphore != NULL);

    xTaskCreate(TaskBlink500, "LED500", 128, NULL, 1, &tBlink500);
    xTaskCreate(TaskBlink200, "LED200", 128, NULL, 1, &tBlink200);
    xTaskCreate(TaskInterruptBlink, "INTBLINK", 128, NULL, 1, &tIntBlink);

    vTaskStartScheduler();

    while (1) {}
}

/* ============================================================
   GPIO Setup: PA4, PA5, PA6 outputs and PB8 input with pull-up
============================================================ */
void setupGPIO(void)
{
    RCC->AHBENR |= RCC_AHBENR_GPIOAEN | RCC_AHBENR_GPIOBEN;

    /* PB8 as input with pullup */
    GPIOB->PUPDR |= (1 << (8 * 2));  // Pull-up
}

/* ============================================================
   Configure EXTI for PB8 on falling edge
============================================================ */
void setupEXTI(void)
{
    RCC->APB2ENR |= RCC_APB2ENR_SYSCFGEN;

    /* Map PB8 → EXTI8 */
    SYSCFG->EXTICR[2] &= ~SYSCFG_EXTICR3_EXTI8;
    SYSCFG->EXTICR[2] |= SYSCFG_EXTICR3_EXTI8_PB;

    EXTI->IMR  |= EXTI_IMR_IM8;     /* Unmask interrupt */
    EXTI->FTSR |= EXTI_FTSR_FT8;    /* Falling edge trigger */
    EXTI->PR   |= EXTI_PR_PIF8;     /* Clear pending flag */

    NVIC_SetPriority(EXTI4_15_IRQn, 2);
    NVIC_EnableIRQ(EXTI4_15_IRQn);
}

/* ============================================================
   Interrupt Handler for PB8
============================================================ */
void EXTI4_15_IRQHandler(void)
{
    /* Clear interrupt pending bit */
    EXTI->PR |= EXTI_PR_PIF8;

    BaseType_t xHigherPriorityTaskWoken = pdFALSE;

    /* Give semaphore to wake interrupt task */
    xSemaphoreGiveFromISR(xIntSemaphore, &xHigherPriorityTaskWoken);

    /* Request context switch if needed */
    portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
}
