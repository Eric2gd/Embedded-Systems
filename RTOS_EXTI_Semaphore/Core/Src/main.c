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
  this just does its thing forever.
============================================================ */
void TaskBlink500(void *p)
{
    RCC->AHBENR |= RCC_AHBENR_GPIOAEN; //configure gpioa clock
    GPIOA->MODER |= GPIO_MODER_MODER5_0; //output mode

    while (1)
    {
        GPIOA->ODR ^= GPIO_ODR_5; //toggles the pa5 output bit
        vTaskDelay(pdMS_TO_TICKS(500)); //put this task to sleep for 500 ms
    }
}

/* ============================================================
   Task 2 — PA4 blinks every 200 ms
============================================================ */
void TaskBlink200(void *p)
{
    RCC->AHBENR |= RCC_AHBENR_GPIOAEN; //enable gpioa
    GPIOA->MODER |= GPIO_MODER_MODER4_0; //output mode on pin 4

    while (1)
    {
        GPIOA->ODR ^= GPIO_ODR_4; //toggle pa4
        vTaskDelay(pdMS_TO_TICKS(200)); //go to sleep for 200ms
    }
}

/* ============================================================
   Interrupt Task — deterministic blink x5 every trigger
   Humany comment: before blinking, we flush ALL pending
   semaphore signals so we don’t get half-blinks or extra blinks.
============================================================ */
void TaskInterruptBlink(void *p)
{
    RCC->AHBENR |= RCC_AHBENR_GPIOAEN; //enable gpioa clock
    GPIOA->MODER |= GPIO_MODER_MODER6_0; //output mode on pa6

    while (1)
    {
        /* Wait for ISR signal */
        xSemaphoreTake(xIntSemaphore, portMAX_DELAY); //blocks task till isr gives semaphore

        /* Drain ANY extra pending ISR wakeups */
        while (xSemaphoreTake(xIntSemaphore, 0) == pdTRUE)
        { }

        /* Blink exactly 5 times, no matter how spammed EXTI gets */
        for (int i = 0; i < 5; i++)
        {
            GPIOA->ODR ^= GPIO_ODR_6; //toggles gpioa
            vTaskDelay(pdMS_TO_TICKS(200)); //waits 200ms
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

    xTaskCreate(TaskBlink500,      "LED500",   128, NULL, 1, &tBlink500);
    xTaskCreate(TaskBlink200,      "LED200",   128, NULL, 1, &tBlink200);
    xTaskCreate(TaskInterruptBlink,"INTBLINK", 128, NULL, 2, &tIntBlink);

    vTaskStartScheduler();

    while (1) {}
}

/* ============================================================
   GPIO: PB8 input + pull-up, PA4/PA5/PA6 already handled
============================================================ */
void setupGPIO(void)
{
    RCC->AHBENR |= RCC_AHBENR_GPIOAEN | RCC_AHBENR_GPIOBEN; //configure gpioa and b clocks

    /* PB8 pull-up */
    GPIOB->PUPDR &= ~(3 << (8 * 2));
    GPIOB->PUPDR |=  (1 << (8 * 2)); //set pb8 to pull up
}

/* ============================================================
   EXTI for PB8: falling edge
============================================================ */
void setupEXTI(void)
{
    RCC->APB2ENR |= RCC_APB2ENR_SYSCFGEN; //need syscfg to route gpio pin to exti line

    SYSCFG->EXTICR[2] &= ~SYSCFG_EXTICR3_EXTI8;
    SYSCFG->EXTICR[2] |=  SYSCFG_EXTICR3_EXTI8_PB; //exti for pb8

    EXTI->IMR  |= EXTI_IMR_IM8;//unmasking exti line 8
    EXTI->FTSR |= EXTI_FTSR_FT8; //trigger on falling edge
    EXTI->PR   |= EXTI_PR_PIF8; //clear the pending bit

    NVIC_SetPriority(EXTI4_15_IRQn, 2); //given a priority of 2
    NVIC_EnableIRQ(EXTI4_15_IRQn); //enable the interrupt
}

/* ============================================================
   Interrupt Handler for PB8
   tiny and predictable.
============================================================ */
void EXTI4_15_IRQHandler(void) //runs when interrupt from 4 to 15 is triggered
{
    EXTI->PR |= EXTI_PR_PIF8; //clear pending interrupt flag for lie 8

    BaseType_t xHigherPriorityTaskWoken = pdFALSE; //variable to tell if isr should switch tasks before exiting

    xSemaphoreGiveFromISR(xIntSemaphore, &xHigherPriorityTaskWoken); //gives the semaphore from inside the isr

    portYIELD_FROM_ISR(xHigherPriorityTaskWoken);//triggers immediate context switch if higherpriority task has awoken
}
