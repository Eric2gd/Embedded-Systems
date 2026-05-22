#include "stm32f0xx.h"
#include "system_config.h"
#include "adc_manager.h"
#include "pwm_controller.h"
#include "watchdog_manager.h"
#include "heartbeat.h"
#include "usart_comm.h"
#include "alarm_manager.h"
#include "filter.h"
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"

/* Task handles */
TaskHandle_t xLightSensingTask;
TaskHandle_t xPWMControlTask;
TaskHandle_t xHeartbeatTask;
TaskHandle_t xWatchdogTask;
TaskHandle_t xUSARTTask;

/* Semaphores for watchdog tracking */
SemaphoreHandle_t xWatchdogSem;
SemaphoreHandle_t xADCDataSem;

/* Shared data structure */
typedef struct {
    uint16_t ldr1_raw;
    uint16_t ldr2_raw;
    uint16_t ldr3_raw;
    uint16_t average_light;
    uint8_t pwm_duty;
    SystemState_t system_state;
} SharedData_t;

volatile SharedData_t sharedData = {0};

/* Function prototypes */
void SystemClock_Config(void);
void vLightSensingTask(void *pvParameters);
void vPWMControlTask(void *pvParameters);
void vHeartbeatTask(void *pvParameters);
void vWatchdogTask(void *pvParameters);
void vUSARTTask(void *pvParameters);

int main(void)
{
    /* Configure system clock */
    SystemClock_Config();

    /* Initialize all peripherals */
    GPIO_Init();
    ADC_Manager_Init();
    PWM_Controller_Init();
    USART_Init();
    Watchdog_Init();
    Heartbeat_Init();
    Alarm_Init();
    Filter_Init();

    /* Set initial system state to ACTIVE */
    sharedData.system_state = SYSTEM_ACTIVE;

    /* Create semaphores */
    xWatchdogSem = xSemaphoreCreateCounting(5, 0);
    xADCDataSem = xSemaphoreCreateBinary();

    /* Create tasks */
    xTaskCreate(vLightSensingTask, "LightSense", 256, NULL, 3, &xLightSensingTask);
    xTaskCreate(vPWMControlTask, "PWMControl", 256, NULL, 2, &xPWMControlTask);
    xTaskCreate(vHeartbeatTask, "Heartbeat", 128, NULL, 1, &xHeartbeatTask);
    xTaskCreate(vWatchdogTask, "Watchdog", 128, NULL, 4, &xWatchdogTask);
    xTaskCreate(vUSARTTask, "USART", 256, NULL, 2, &xUSARTTask);

    /* Start scheduler */
    vTaskStartScheduler();

    /* Should never reach here */
    while (1);
}

/* Light sensing task - reads 3 LDRs every 300ms */
void vLightSensingTask(void *pvParameters)
{
    TickType_t xLastWakeTime = xTaskGetTickCount();
    const TickType_t xFrequency = pdMS_TO_TICKS(300);

    while (1)
    {
        if (sharedData.system_state == SYSTEM_ACTIVE)
        {
            /* Read all three LDR channels */
            sharedData.ldr1_raw = ADC_ReadChannel(ADC_CHANNEL_0);
            sharedData.ldr2_raw = ADC_ReadChannel(ADC_CHANNEL_1);
            sharedData.ldr3_raw = ADC_ReadChannel(ADC_CHANNEL_2);

            /* Apply moving average filter to each reading */
            uint16_t ldr1_filtered = Filter_Update(0, sharedData.ldr1_raw);
            uint16_t ldr2_filtered = Filter_Update(1, sharedData.ldr2_raw);
            uint16_t ldr3_filtered = Filter_Update(2, sharedData.ldr3_raw);

            /* Calculate average of three filtered readings */
            sharedData.average_light = (ldr1_filtered + ldr2_filtered + ldr3_filtered) / 3;

            /* Check for low light alarm (threshold ~20% of max) */
            if (sharedData.average_light < 820)
            {
                Alarm_Trigger();
            }

            /* Signal new data available */
            xSemaphoreGive(xADCDataSem);

            /* Signal watchdog - this task is alive */
            xSemaphoreGive(xWatchdogSem);
        }

        vTaskDelayUntil(&xLastWakeTime, xFrequency);
    }
}

/* PWM control task - adjusts LED brightness based on light level */
void vPWMControlTask(void *pvParameters)
{
    while (1)
    {
        /* Wait for new ADC data */
        if (xSemaphoreTake(xADCDataSem, pdMS_TO_TICKS(500)) == pdTRUE)
        {
            if (sharedData.system_state == SYSTEM_ACTIVE)
            {
                /* Invert light reading to PWM duty cycle
                 * More light = lower LED brightness
                 * Less light = higher LED brightness
                 */
                uint32_t inverted = 4095 - sharedData.average_light;
                sharedData.pwm_duty = (inverted * 100) / 4095;

                /* Update PWM duty cycle */
                PWM_SetDutyCycle(sharedData.pwm_duty);

                /* Signal watchdog - this task is alive */
                xSemaphoreGive(xWatchdogSem);
            }
        }
    }
}

/* Heartbeat task - double beat every 2 seconds when active */
void vHeartbeatTask(void *pvParameters)
{
    while (1)
    {
        if (sharedData.system_state == SYSTEM_ACTIVE)
        {
            Heartbeat_DoBeat();

            /* Signal watchdog - this task is alive */
            xSemaphoreGive(xWatchdogSem);
        }

        vTaskDelay(pdMS_TO_TICKS(2000));
    }
}

/* Watchdog task - services IWDG only if all tasks are healthy */
void vWatchdogTask(void *pvParameters)
{
    uint8_t semCount;

    while (1)
    {
        vTaskDelay(pdMS_TO_TICKS(500));

        /* Count how many tasks have checked in */
        semCount = 0;
        while (xSemaphoreTake(xWatchdogSem, 0) == pdTRUE)
        {
            semCount++;
        }

        /* We expect 3 tasks to check in (LightSensing, PWMControl, Heartbeat)
         * If all are healthy, service the watchdog
         */
        if (semCount >= 3 || sharedData.system_state == SYSTEM_STANDBY)
        {
            Watchdog_Refresh();
        }
        /* If not all tasks checked in, watchdog will reset the system */
    }
}

/* USART task - sends status updates to PC */
void vUSARTTask(void *pvParameters)
{
    char buffer[128];

    while (1)
    {
        if (sharedData.system_state == SYSTEM_ACTIVE)
        {
            /* Format status message */
            sprintf(buffer, "LDR1:%d LDR2:%d LDR3:%d AVG:%d PWM:%d%%\r\n",
                    sharedData.ldr1_raw,
                    sharedData.ldr2_raw,
                    sharedData.ldr3_raw,
                    sharedData.average_light,
                    sharedData.pwm_duty);

            USART_SendString(buffer);

            /* Signal watchdog - this task is alive */
            xSemaphoreGive(xWatchdogSem);
        }

        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

/* System clock configuration - 48MHz from HSI with PLL */
void SystemClock_Config(void)
{
    /* Enable HSI */
    RCC->CR |= RCC_CR_HSION;
    while (!(RCC->CR & RCC_CR_HSIRDY));

    /* Configure PLL: HSI/2 * 12 = 48MHz */
    RCC->CFGR |= RCC_CFGR_PLLSRC_HSI_DIV2 | RCC_CFGR_PLLMUL12;

    /* Enable PLL */
    RCC->CR |= RCC_CR_PLLON;
    while (!(RCC->CR & RCC_CR_PLLRDY));

    /* Configure flash latency for 48MHz */
    FLASH->ACR |= FLASH_ACR_LATENCY;

    /* Select PLL as system clock */
    RCC->CFGR |= RCC_CFGR_SW_PLL;
    while ((RCC->CFGR & RCC_CFGR_SWS) != RCC_CFGR_SWS_PLL);

    /* Update SystemCoreClock variable */
    SystemCoreClock = 48000000;
}

/* System health button interrupt (PA15) and shutdown button (PA14) */
void EXTI4_15_IRQHandler(void)
{
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;

    /* Check if PA15 triggered (System Health button) */
    if (EXTI->PR & EXTI_PR_PIF15)
    {
        EXTI->PR = EXTI_PR_PIF15; // Clear flag

        /* Only beep if not in STANDBY mode */
        if (sharedData.system_state != SYSTEM_STANDBY)
        {
            Alarm_BeepTwice();
        }
    }

    /* Check if PA14 triggered (Shutdown button) */
    if (EXTI->PR & EXTI_PR_PIF14)
    {
        EXTI->PR = EXTI_PR_PIF14; // Clear flag

        /* Toggle system state */
        if (sharedData.system_state == SYSTEM_ACTIVE)
        {
            sharedData.system_state = SYSTEM_STANDBY;
            PWM_SetDutyCycle(0); // Turn off LED
            USART_SendString("ENTERING STANDBY MODE\r\n");

            /* Enter low power mode */
            SCB->SCR |= SCB_SCR_SLEEPDEEP_Msk;
            PWR->CR |= PWR_CR_LPDS;
        }
        else
        {
            sharedData.system_state = SYSTEM_ACTIVE;
            USART_SendString("RESUMING ACTIVE MODE\r\n");
        }
    }

    portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
}
