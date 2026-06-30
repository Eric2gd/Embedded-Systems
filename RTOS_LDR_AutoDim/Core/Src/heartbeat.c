#include "heartbeat.h"

void Heartbeat_Init(void)
{
    /* GPIO already configured in system_config.c */
    /* PA8 is configured as output */

    /* Initialize LED to OFF */
    GPIOA->BSRR = GPIO_BSRR_BR_8;
}

void Heartbeat_DoBeat(void)
{
    /* First beat */
    GPIOA->BSRR = GPIO_BSRR_BS_8; // LED ON
    vTaskDelay(pdMS_TO_TICKS(100));
    GPIOA->BSRR = GPIO_BSRR_BR_8; // LED OFF

    /* Short pause between beats */
    vTaskDelay(pdMS_TO_TICKS(200));

    /* Second beat */
    GPIOA->BSRR = GPIO_BSRR_BS_8; // LED ON
    vTaskDelay(pdMS_TO_TICKS(100));
    GPIOA->BSRR = GPIO_BSRR_BR_8; // LED OFF
}
