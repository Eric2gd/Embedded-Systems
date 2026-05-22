#include "adc_manager.h"

void ADC_Manager_Init(void)
{
    /* Enable ADC clock */
    RCC->APB2ENR |= RCC_APB2ENR_ADCEN;

    /* Calibrate ADC */
    ADC1->CR |= ADC_CR_ADCAL;
    while (ADC1->CR & ADC_CR_ADCAL);

    /* Configure ADC */
    ADC1->CFGR1 &= ~ADC_CFGR1_RES; // 12-bit resolution
    ADC1->CFGR1 &= ~ADC_CFGR1_ALIGN; // Right alignment
    ADC1->CFGR1 &= ~ADC_CFGR1_CONT; // Single conversion mode

    /* Set sampling time to 239.5 cycles for stable readings */
    ADC1->SMPR |= ADC_SMPR_SMP_2 | ADC_SMPR_SMP_1 | ADC_SMPR_SMP_0;

    /* Enable ADC */
    ADC1->CR |= ADC_CR_ADEN;
    while (!(ADC1->ISR & ADC_ISR_ADRDY));
}

uint16_t ADC_ReadChannel(uint8_t channel)
{
    /* Select channel */
    ADC1->CHSELR = (1 << channel);

    /* Start conversion */
    ADC1->CR |= ADC_CR_ADSTART;

    /* Wait for conversion to complete */
    while (!(ADC1->ISR & ADC_ISR_EOC));

    /* Read and return result */
    return ADC1->DR;
}
