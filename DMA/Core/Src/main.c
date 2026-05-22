#define USART_TX_ORIGINAL

#define USART_NATHAN
#ifdef USART_TX
#include "stm32f0xx.h"
#include <stdint.h>

#define TX (2) //PA2 for USART2, PA9 for USART1

void configure_PA2_USART2();
void configure_PA9_USART1();
void configure_USART1();
void configure_USART2();
void configure_DMA();
void setup_DMA_copy(uint32_t src, uint32_t dest, int num_bytes);
void send_char(char c);

char buff[] = "There was an old man named Michael Finnegan "
              "He had whiskers on his chinnegan "
              "The wind came along and blew them in again "
              "Poor old Michael Finnegan\n";

int g_start_new_transfer = 1;

int main() {
    configure_PA9_USART1();  // USART1 TX on PA9 (DMA transmission)
    configure_PA2_USART2();  // USART2 TX on PA2 (for monitoring)
    configure_USART1();      // USART1 with DMA
    configure_USART2();      // USART2 for send_char
    configure_DMA();

    int num_bytes = sizeof(buff) - 1; // exclude null terminator

    while(1) {
        // Send via USART1 using DMA (Channel 2)
        setup_DMA_copy((uint32_t)buff, (uint32_t)&USART1->TDR, num_bytes);

        // Also send to USART2 for monitoring (optional - sends character by character)
        // Comment out if you don't want to mirror to USART2
        for(int i = 0; i < num_bytes; i++) {
            send_char(buff[i]);
        }

        // Add delay if needed
//        for(volatile int i = 0; i < 1000000; i++);
    }
}

void configure_PA9_USART1() {
    // Configure PA9 as USART1 TX
    RCC->AHBENR |= RCC_AHBENR_GPIOAEN;

    // PA9 alternate function mode
    GPIOA->MODER &= ~GPIO_MODER_MODER9_0;
    GPIOA->MODER |= GPIO_MODER_MODER9_1;  // Set to 10 (alternate function)

    // Set alternate function 1 for PA9 (USART1_TX)
    GPIOA->AFR[1] &= ~GPIO_AFRH_AFSEL9_Msk;
    GPIOA->AFR[1] |= (1 << GPIO_AFRH_AFSEL9_Pos);  // AF1
}

void configure_PA2_USART2() {
    // Configure PA2 as USART2 TX (for monitoring)
    RCC->AHBENR |= RCC_AHBENR_GPIOAEN;

    GPIOA->MODER &= ~GPIO_MODER_MODER2_0;
    GPIOA->MODER |= GPIO_MODER_MODER2_1;  // Set to 10 (alternate function)

    GPIOA->AFR[0] &= ~GPIO_AFRL_AFSEL2_Msk;
    GPIOA->AFR[0] |= (1 << GPIO_AFRL_AFSEL2_Pos);  // AF1
}

void configure_USART1() {
    // Enable USART1 clock
    RCC->APB2ENR |= RCC_APB2ENR_USART1EN;

    // Set baud rate 9600
    USART1->BRR = 0x341;  // 8MHz / 9600

    // Enable DMA for transmitter
    USART1->CR3 |= USART_CR3_DMAT;

    // Enable transmitter and USART
    USART1->CR1 |= USART_CR1_TE;
    USART1->CR1 |= USART_CR1_UE;
}

void configure_USART2() {
    // Enable USART2 clock
    RCC->APB1ENR |= RCC_APB1ENR_USART2EN;

    // Set baud rate 9600
    USART2->BRR = 0x341;

    // Enable transmitter and USART (no DMA for USART2)
    USART2->CR1 |= USART_CR1_TE;
    USART2->CR1 |= USART_CR1_UE;
}

void send_char(char c) {
    while (!(USART2->ISR & USART_ISR_TXE)) {}
    USART2->TDR = (0xFF & c);
}

void configure_DMA() {
    RCC->AHBENR |= RCC_AHBENR_DMA1EN;

    // Clear all channel 2 flags (USART1_TX uses DMA1 Channel 2)
    DMA1->IFCR |= 0xF0;  // Clear flags for channel 2

    // Enable DMA1 Channel 2/3 interrupt
    NVIC_EnableIRQ(DMA1_Ch2_3_DMA2_Ch1_2_IRQn);
    __enable_irq();
}

void setup_DMA_copy(uint32_t src, uint32_t dest, int num_bytes) {
    if (g_start_new_transfer) {
        // Clear transmission complete flag
        USART1->ICR |= USART_ICR_TCCF;

        // Disable DMA channel 2
        DMA1_Channel2->CCR &= ~DMA_CCR_EN;
        while (DMA1_Channel2->CCR & DMA_CCR_EN) {}

        // Clear all channel 2 flags
        DMA1->IFCR |= DMA_IFCR_CGIF2;

        // Configure DMA
        DMA1_Channel2->CPAR = dest;              // Peripheral address (USART1->TDR)
        DMA1_Channel2->CMAR = src;               // Memory address (buff)
        DMA1_Channel2->CNDTR = num_bytes;        // Number of bytes

        DMA1_Channel2->CCR |= DMA_CCR_DIR;       // Memory to peripheral
        DMA1_Channel2->CCR |= DMA_CCR_MINC;      // Increment memory address
        DMA1_Channel2->CCR &= ~DMA_CCR_MSIZE;    // 8-bit memory size
        DMA1_Channel2->CCR &= ~DMA_CCR_PSIZE;    // 8-bit peripheral size
        DMA1_Channel2->CCR |= DMA_CCR_TCIE;      // Transfer complete interrupt
        DMA1_Channel2->CCR |= DMA_CCR_TEIE;      // Transfer error interrupt

        // Enable DMA channel 2
        DMA1_Channel2->CCR |= DMA_CCR_EN;

        g_start_new_transfer = 0;
    }
}

void DMA1_Ch2_3_DMA2_Ch1_2_IRQHandler() {
    // Check if DMA1 Channel 2 transfer complete (USART1 TX)
    if (DMA1->ISR & DMA_ISR_TCIF2) {
        // Clear all flags for channel 2
        DMA1->IFCR |= DMA_IFCR_CGIF2;

        // Disable transfer complete interrupt
        DMA1_Channel2->CCR &= ~DMA_CCR_TCIE;

        // Allow new transfer
        g_start_new_transfer = 1;
    }

    // Check for transfer error
    if (DMA1->ISR & DMA_ISR_TEIF2) {
        DMA1->IFCR |= DMA_IFCR_CTEIF2;
        // Handle error if needed
    }
}

#endif


#ifdef USART_NATHAN
//#ifdef USART_TX_DMA_CxS_CH2
/**
 * Do not use CxS 0000. Use Channel 2 (though Ch4 and Ch7 could be possiblities)
 * OK
 */
#include "stm32f0xx.h"
#include <stdint.h>
#include <string.h>

#define TX	(2)		//PA2,

void configure_PA2();
void configure_UART();
void enable_tx_interrupts(void);
void configure_DMA();
void setup_DMA_copy(uint32_t src,  uint32_t dest, int num_bytes );

char buff[]="There was an old man named Michael Finnegan "
		"He had whiskers on his chinnegan "
		"The wind came along and blew them in again "
		"Poor old Michael Finnegan\n";

int g_start_new_transfer=1;

int main(){

	configure_PA2();
	configure_DMA();		//testing sequence of function calls
	configure_UART();

	int num_bytes=sizeof(buff);

	while(1){
		setup_DMA_copy((uint32_t)buff, (uint32_t)&USART2->TDR, num_bytes );
		//nb: above fxn runs conditionally even though called often.
	}
}


void configure_PA2(){		//to configure  PA2 (TX)
	//enable GPIOA clock
	RCC->AHBENR |= RCC_AHBENR_GPIOAEN;
	//set up PA2 as UART in TX mode
	GPIOA->MODER&= ~GPIO_MODER_MODER2_0;
	GPIOA->MODER|= GPIO_MODER_MODER2_1;		//set to 10 as Alt function
	GPIOA->AFR[0] &= ~GPIO_AFRL_AFSEL2_Msk;			//clear field for PA2
	GPIOA->AFR[0] |= (1<< GPIO_AFRL_AFSEL2_Pos);	//set to alt 1
}

void configure_UART(){	//configure TX,RX
	//turn on the UART clock
	RCC->APB1ENR |= RCC_APB1ENR_USART2EN;

	//configure for Tx:  9600, 8N1
	int USARTDIV=0x341; //8000000/(9600);		//0x341
	USART2->BRR=USARTDIV;


	//----------------ENABLE DMA-----------------------
	//Todo 1: enable DMA for transmitter, hint: see USART2 contol register
	USART2->CR3 |= USART_CR3_DMAT;

	USART2->CR1 |=USART_CR1_TE;	//enable tx
	USART2->CR1 |=USART_CR1_UE;  //enable UART
	//not using any interrupts on USART

}


void configure_DMA(){
	RCC->AHBENR |=RCC_AHBENR_DMA1EN;		//bit 0, enable DMA1
	//TODo 2: clear all channel 2 flags (on DMA1). Transfer error, Half Trans, Trans Complete ,Global Int
	DMA1->IFCR |= DMA_IFCR_CGIF2;

	NVIC_EnableIRQ(DMA1_Ch2_3_DMA2_Ch1_2_IRQn);//enable interrupts on DMA
	__enable_irq();				//enable system-wide IRQs

}
void setup_DMA_copy(uint32_t src, uint32_t dest, int num_bytes ){
	if (g_start_new_transfer){
		//TODO: 3: configure for channel 2 in CSELR
		volatile uint32_t *DMA1_CSELR = (volatile uint32_t *)(DMA1_BASE + 0xA8);
		*DMA1_CSELR &= ~(0xF << 4);
		*DMA1_CSELR |= (2 << 4);

		//clear tx complete interrupt (because of previous calls)
		USART2->ICR|= USART_ICR_TCCF;		//clear tx complete flag[Note to self: works w/o this]
		//this function is called repeatedly.
		//TODO 4: need to disable DMA1 channel 2 before configuring..
		DMA1_Channel2->CCR &= ~DMA_CCR_EN;

		while (DMA1_Channel2->CCR & DMA_CCR_EN){}//wait till it is diabled.
		DMA1->IFCR |=DMA_IFCR_CGIF2;//	clear general flag to clear all others. <<<<<<<<<<<<<<<<<
		//TODO 5:
		//a: specify desintation address
		DMA1_Channel2->CPAR = dest;

		//b: source address
		DMA1_Channel2->CMAR = src;

		//c: num of bytes to copy
		DMA1_Channel2->CNDTR = num_bytes;

		//d: direction of copy (from mem to peripheral)
		DMA1_Channel2->CCR |= DMA_CCR_DIR;

		//e: increase memmory address on each dma copy event
		DMA1_Channel2->CCR |= DMA_CCR_MINC;

		//f: copy one byte at a time
		DMA1_Channel2->CCR &= ~DMA_CCR_MSIZE;
		DMA1_Channel2->CCR &= ~DMA_CCR_PSIZE;


		DMA1_Channel2->CCR  |=DMA_CCR_TCIE;		//enable transfer complete int.
		DMA1_Channel2->CCR  |=DMA_CCR_TEIE;		//enable transfer error int.

		DMA1_Channel2->CCR |= DMA_CCR_EN;
		g_start_new_transfer=0;		//do not send a new tx until DMA completed
	}
}



void DMA1_Ch2_3_DMA2_Ch1_2_IRQHandler(){
//usart2 is set to CH2 on DMA1
	if (DMA1->ISR & DMA_ISR_TCIF2){	//channel4 transmission complete?
		//clear the interrupts
		DMA1->IFCR |= DMA_IFCR_CGIF2;//clear global flag to clear all the flags
		DMA1_Channel2->CCR &=~DMA_CCR_TCIE;//disable transmit complete interrupts. bc its finsihed
		g_start_new_transfer=1;		//can start a new transfer now
	}
}
#endif
