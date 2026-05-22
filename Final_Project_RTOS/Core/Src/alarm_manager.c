#include "alarm_manager.h"

static volatile uint8_t alarm_active = 0;

void Alarm_Init(void)
{
    /* GPIO already configured in system_config.c */
    /* PB0 is configured as output */

    /* Initialize buzzer to OFF */
    GPIOB->BSRR = GPIO_BSRR_BR_0;
}

void Alarm_Trigger(void)
{
    /* Only trigger if not already active (prevent spam) */
    if (!alarm_active)
    {
        alarm_active = 1;

        /* Beep for 500ms */
        GPIOB->BSRR = GPIO_BSRR_BS_0; // Buzzer ON
        vTaskDelay(pdMS_TO_TICKS(500));
        GPIOB->BSRR = GPIO_BSRR_BR_0; // Buzzer OFF

        alarm_active = 0;
    }
}

void Alarm_BeepTwice(void)
{
    /* System health response - always execute */

    /* First beep */
    GPIOB->BSRR = GPIO_BSRR_BS_0; // Buzzer ON
    vTaskDelay(pdMS_TO_TICKS(200));
    GPIOB->BSRR = GPIO_BSRR_BR_0; // Buzzer OFF

    /* Short pause */
    vTaskDelay(pdMS_TO_TICKS(100));

    /* Second beep */
    GPIOB->BSRR = GPIO_BSRR_BS_0; // Buzzer ON
    vTaskDelay(pdMS_TO_TICKS(200));
    GPIOB->BSRR = GPIO_BSRR_BR_0; // Buzzer OFF
}

