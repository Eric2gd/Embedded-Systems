#define FINAL_TIMER3_ADC
#ifdef FINAL_TIMER3_ADC
#include "stm32f0xx.h"
#include "stdint.h"
#include <stdio.h>

void setupADC();
void setup_USART2(void);
void setup_timer(void);

int main() {
    setup_USART2();
    setup_timer();       //timer first
    setupADC();          //then adc

    while (1) {
        asm("nop");
    }
}

void ADC1_COMP_IRQHandler(void) {  // Correct handler name for STM32F0
    static uint8_t channel = 0;

    if (ADC1->ISR & ADC_ISR_EOC) {  // End of conversion
        uint16_t val = ADC1->DR;    // read ADC value (clears EOC flag)

        if (channel == 0) {
            printf("Potentiometer: %d\n", val);
            channel = 1;

            // Stop ADC before changing channel
            ADC1->CR |= ADC_CR_ADSTP;
            while (ADC1->CR & ADC_CR_ADSTP);

            ADC1->CHSELR = ADC_CHSELR_CHSEL6;  // Switch to PA6 (LDR)
            ADC1->CR |= ADC_CR_ADSTART;  // Restart for next trigger
        } else {
            printf("LDR: %d\n", val);
            channel = 0;

            // Stop ADC before changing channel
            ADC1->CR |= ADC_CR_ADSTP;
            while (ADC1->CR & ADC_CR_ADSTP);

            ADC1->CHSELR = ADC_CHSELR_CHSEL1;  // Switch back to PA1 (Pot)
            ADC1->CR |= ADC_CR_ADSTART;  // Restart for next trigger
        }
    }
}

void setup_timer(void){
    //TIMER:
    //enable clock
    RCC->APB1ENR |= RCC_APB1ENR_TIM3EN;

    //set prescaler to 1kHz
    TIM3->PSC = (8000-1);

    //set reload value 999 (every sec)
    TIM3->ARR = (1000-1);

    //set up channel 1 for PWM
    TIM3->CCMR1 &= ~TIM_CCMR1_CC1S;         //clear to 00 -output mode
    TIM3->CCMR1 &= ~TIM_CCMR1_OC1M_Msk;     //clear the 3 bits to known state
    TIM3->CCMR1 |= (TIM_CCMR1_OC1M_2 | TIM_CCMR1_OC1M_1);   //set to 110 for PWM active high

    //set to 40% duty cycle ie 400/1000
    TIM3->CCR1 = (400-1);                   //compare value: toggle at 40% point. (400-1)

    TIM3->CCER |= TIM_CCER_CC1E;            //enable the CC for channel 1

    //using channel 1 for triggering:
    //update event (010) is used as TRGO master mode
    TIM3->CR2 |= TIM_CR2_MMS_1;             //TIM_CR2_MMS_1 is 010 update event

    //start
    TIM3->CR1 |= TIM_CR1_CEN;               //enable counter/start
    //no interrupts are needed
}

void setupADC()
{
    /***** GPIO analog mode *****/
    RCC->AHBENR |= RCC_AHBENR_GPIOAEN;

    GPIOA->MODER |= GPIO_MODER_MODER1;  //PA1 as analog
    GPIOA->MODER |= GPIO_MODER_MODER6;  //PA6 as analog

    /***** Enable ADC clock *****/
    RCC->APB2ENR |= RCC_APB2ENR_ADCEN;

    ADC1->CR &= ~ADC_CR_ADEN;    //disable ADC before config

    // Calibrate ADC
    ADC1->CR |= ADC_CR_ADCAL;
    while (ADC1->CR & ADC_CR_ADCAL);  // Wait for calibration

    /***** Select starting channel: PA1 *****/
    ADC1->CHSELR = ADC_CHSELR_CHSEL1;

    /***** setting up hardware trigger *****/
    ADC1->CFGR1 |= ADC_CFGR1_EXTEN_0;                        // trigger on rising edge (01)
    ADC1->CFGR1 |= (ADC_CFGR1_EXTSEL_1 | ADC_CFGR1_EXTSEL_0); // TIM3_TRGO (011)

    ADC1->CR |= ADC_CR_ADEN;                                 // enable the ADC
    while (!(ADC1->ISR & ADC_ISR_ADRDY));  // Wait until ADC is ready

    /***** ADC interrupts *****/
    ADC1->IER |= ADC_IER_EOCIE;        // end of conversion

    NVIC_EnableIRQ(ADC1_COMP_IRQn);  // Use correct IRQ name

    ADC1->CR |= ADC_CR_ADSTART; // Start ADC conversion (will wait for trigger)
}

void setup_USART2(void)
{
    RCC->AHBENR |= RCC_AHBENR_GPIOAEN;
    RCC->APB1ENR |= RCC_APB1ENR_USART2EN;

    GPIOA->AFR[0] &= ~0xFF00;
    GPIOA->AFR[0] |= 0x1100;      //AF1

    GPIOA->MODER &= ~0x00F0;
    GPIOA->MODER |= 0x00A0;       //PA2 TX, PA3 RX

    USART2->BRR = 0x0341;         //9600 @ 8MHz
    USART2->CR1 = 0x000C;         //TE + RE
    USART2->CR2 = 0x0000;
    USART2->CR3 = 0x0000;
    USART2->CR1 |= 0x0001;        //UE
}

int write_char(int ch)
{
    while (!(USART2->ISR & 0x0080)) {}
    USART2->TDR = (ch & 0xFF);
    return ch;
}

int _write(int file, char *ptr, int len)
{
    (void)file;
    for (int i=0; i<len; i++) write_char(ptr[i]);
    return len;
}

#endif
