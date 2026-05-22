/**
 * exercices for students
 */

//#define UART_SENDING_POLLING_EXERCISE
#define UART_RECEIVING_POLLING_EXERCISE
//#define UART_BLUETOOTH
//#define SENDING_RECEIVING_LAB_original
//#define fake

#ifdef fake

#include "stm32f0xx.h"

void UART1_Init(void);
char UART1_ReadChar(void);
void UART1_SendChar(char c);
void UART1_SendString(const char *s);

int main(void)
{
    UART1_Init();
    char c;

    while (1)
    {
        c = UART1_ReadChar();
        UART1_SendChar(c); // Echo back
    }
}

void UART1_Init(void)
{
    // 1. Enable clocks
    RCC->AHBENR |= RCC_AHBENR_GPIOAEN;
    RCC->APB2ENR |= RCC_APB2ENR_USART1EN;

    // 2. Configure PA9 (TX) and PA10 (RX) as AF1
    GPIOA->MODER &= ~((3U << (9 * 2)) | (3U << (10 * 2)));
    GPIOA->MODER |= (2U << (9 * 2)) | (2U << (10 * 2));
    GPIOA->AFR[1] &= ~((0xF << ((9 - 8) * 4)) | (0xF << ((10 - 8) * 4)));
    GPIOA->AFR[1] |= (1U << ((9 - 8) * 4)) | (1U << ((10 - 8) * 4));

    // 3. Configure USART1
    USART1->BRR = 8000000 / 9600; // 8 MHz clock
    USART1->CR1 = USART_CR1_TE | USART_CR1_RE | USART_CR1_UE; // Enable TX, RX, and USART
}

char UART1_ReadChar(void)
{
    while (!(USART1->ISR & USART_ISR_RXNE)); // wait until data received
    return (char)(USART1->RDR & 0xFF);
}

void UART1_SendChar(char c)
{
    while (!(USART1->ISR & USART_ISR_TXE)); // wait until ready
    USART1->TDR = c;
}

void UART1_SendString(const char *s)
{
    while (*s)
        UART1_SendChar(*s++);
}
#endif





#ifdef SENDING_RECEIVING_LAB_original
#include "main.h"

#define RX (10)
#define TX (9)

void configure_UART();
void send_char(char c);
char receive_char();
void delay(int n);
void send_string(char *s);
void receive_string(char *buffer);

int main() {
    configure_UART();
    char buffer[100];  // Allocate space for received text

    while (1) {
        send_string("Heyaaaa this is Eric\r\n");

        receive_string(buffer); // wait for message

        send_string("Received: ");
        send_string(buffer);
        send_string("\r\n");
    }

    return 0;
}



void configure_UART(){
	RCC->AHBENR |= (1UL<<17);
	GPIOA->MODER |= (2UL<<18);
	GPIOA->MODER |= (2UL<<20);

	RCC->APB2ENR |= (1UL<<14);
	GPIOA -> AFR[0] &= ~(15UL<<4);
	GPIOA -> AFR[0] |= (1UL<<4);

	USART1->BRR = 0x341;

	USART1 -> CR1 &= ~((1UL << 28) | (1UL<<12));
	USART1 -> CR1 &= ~(1UL<<10);
	USART1 -> CR2 |= (3UL<<12);

	USART1 -> CR1 |= (1UL << 0);
	USART1 -> CR1 |= (1UL<<3);
	USART1 -> CR1 |= (1UL<<2);


}

void receive_string(char *buffer) {
    char c;
    int i = 0;

    do {
        c = receive_char();   // read one char
        buffer[i++] = c;      // store it
    } while (c != '\0');      // stop at null terminator
}



void send_string(char *s) {
    while (*s) {
        send_char(*s++);
    }
}

void send_char(char c){
	//write char to TDR if TDR is empty
	while (!(USART1->ISR & USART_ISR_TXE)){}  //wait while not empty
	USART1->TDR = (0xFF & c);	//send the bottom 8 bits of c
}

char receive_char(){
	while(!(USART1->ISR & USART_ISR_RXNE)){};

	char rec = (char)(USART1->RDR & 0xFF);
	return rec;
}


void delay(int n)
{
	for(int i=0; i<n; i++){
		for(int j=0; j<64000;j++)
			asm("nop");
	}
}

#endif

#ifdef UART_SENDING_POLLING_EXERCISE

/*
 * to be completed by students: Goal is to configure USART to send characters.
 * sends alphabets A-Z and a-z to terminal
 * use cool term, default setting to observe
 */
#include "main.h"


#define TX	(2)		//PA2

void configure_UART();
void send_char(char c);
void delay(int n);

int main(){

	configure_UART();

	while(1){		//print upper and lower case chars
//		for (int i=65; i<91; i++ ){ //this is equivalent to the next line
		for (int i='A'; i<'Z'; i++ ){
			send_char(i);
		}
		send_char('\n');
		delay (5);
		for (int i='a'; i< 'z'; i++ ){
			send_char(i);
		}
		send_char('\n');
		delay (5);
	}
}

void configure_UART(){

	//overview: set up PA2 as UART in TX mode
	//TODO: enable GPIOA clock
	//...
	RCC-> AHBENR |= RCC_AHBENR_GPIOAEN;

	//TODO: make mode ALT function
	//...
	GPIOA->MODER |= (2UL<<4);


	//Making mode as ALT1
	GPIOA->AFR[0] &= ~(15UL<<8);		//clear field for PA2
	GPIOA->AFR[0] |= (1<<8);	//set to alt 1


	//TODO: turn on the UART clock
	RCC->APB1ENR |= RCC_APB1ENR_USART2EN;

	//TODO: Goal is to set baud rate 9600, Calculate USARTDIV,
	//assume clock is 8MHz

//	USART2->CR1 &= ~USART_CR1_UE; //look into this

	USART2->BRR=0x341;
	//some of the following need to be cleared or set.
	//set 8 bit.
	USART2->CR1 &= ~((1UL<<28) | (1UL<<12)); //see M0 and M1 in CR1
	//No parity
	USART2->CR1 &= ~(1UL<<10);
	//1 stop bit
	USART2->CR2 &= ~(3UL<<12);

	//enable transmitter
	USART2->CR1 |=USART_CR1_TE;	//enable transmitter
	USART2->CR1 |=USART_CR1_UE;  //enable UART


}

void send_char(char c){
	//write char to TDR if TDR is empty
	while (!(USART2->ISR & USART_ISR_TXE)){}  //wait while not empty
	USART2->TDR = (0xFF & c);	//send the bottom 8 bits of c
}

void delay(int n)
{
	for(int i=0; i<n; i++){
		for(int j=0; j<64000;j++)
			asm("nop");
	}
}

#endif


#ifdef UART_RECEIVING_POLLING_EXERCISE
#include "main.h"
#include <stdio.h>

void delay(int n) {
    for(int i=0; i<n; i++) {
        for(int j=0; j<1000; j++)
            asm("nop");
    }
}

char receive_char(void) {
    while(!(USART1->ISR & USART_ISR_RXNE)) {}
    return (char)(USART1->RDR & 0xFF);
}

void configure_UART(void) {
    RCC->AHBENR |= RCC_AHBENR_GPIOAEN;
    GPIOA->MODER &= ~((1<<20) | (1<<21));
    GPIOA->MODER |= (1<<21);
    GPIOA->AFR[1] &= ~(0xF << 8);
    GPIOA->AFR[1] |= (0x1 << 8);
    RCC->APB2ENR |= RCC_APB2ENR_USART1EN;
    USART1->BRR = 0x341;
    USART1->CR1 &= ~(1 << 12);
    USART1->CR1 &= ~(1 << 10);
    USART1->CR2 &= ~(3 << 12);
    USART1->CR1 |= (1 << 2);
    USART1->CR1 |= (1 << 0);
}

void configure_UARTTWO(void) {
    RCC->AHBENR |= (1 << 17);
    GPIOA->MODER &= ~((1 << 4) | (1 << 5));
    GPIOA->MODER |= (1 << 5);
    GPIOA->AFR[0] &= ~(0xF << (2*4));
    GPIOA->AFR[0] |= (0x1 << 8);
    RCC->APB1ENR |= RCC_APB1ENR_USART2EN;
    USART2->BRR = 0x341;
    USART2->CR1 &= ~(1 << 12);
    USART2->CR1 &= ~(1 << 10);
    USART2->CR2 &= ~(3 << 12);
    USART2->CR1 |= (1 << 3);
    USART2->CR1 |= (1 << 0);
}

void send_char(char c) {
    while (!(USART2->ISR & USART_ISR_TXE)) {}
    USART2->TDR = (0xFF & c);
}

void initialize_LED(void) {
    RCC->AHBENR |= RCC_AHBENR_GPIOAEN;
    GPIOA->MODER |= GPIO_MODER_MODER5_0;
    GPIOA->MODER &= ~GPIO_MODER_MODER5_1;
    GPIOA->OTYPER &= ~GPIO_OTYPER_OT_5;
    GPIOA->OSPEEDR &= ~GPIO_OSPEEDR_OSPEEDR5_0;
    GPIOA->PUPDR &= ~GPIO_PUPDR_PUPDR5;
}

void blink_LED(int num, int duration) {
    for (int i=0; i<num; i++) {
        GPIOA->BSRR |= GPIO_BSRR_BS_5;
        delay(duration);
        GPIOA->BSRR |= GPIO_BSRR_BR_5;
        delay(duration);
    }
}

int main(void) {
    initialize_LED();
    blink_LED(2, 5);
    configure_UART();
    configure_UARTTWO();

    while(1) {
        char x = receive_char();
        switch (x) {
            case 'a': blink_LED(5, 2); send_char('a'); break;
            case 'b': blink_LED(4, 2); send_char('b'); break;
            case 'c': blink_LED(3, 2); send_char('c'); break;
            case 'd': blink_LED(2, 2); send_char('d'); break;
            case 'e': blink_LED(1, 2); send_char('e'); break;
            case 'f': blink_LED(5, 3); send_char('f'); break;
            case 'g': blink_LED(4, 3); send_char('g'); break;
            case 'h': blink_LED(3, 3); send_char('h'); break;
            case 'i': blink_LED(2, 3); send_char('i'); break;
            case 'j': blink_LED(1, 3); send_char('j'); break;
            case 'k': blink_LED(5, 4); send_char('k'); break;
            case 'l': blink_LED(4, 4); send_char('l'); break;
            case 'm': blink_LED(3, 4); send_char('m'); break;
            case 'n': blink_LED(2, 4); send_char('n'); break;
            case 'o': blink_LED(1, 4); send_char('o'); break;
            case 'p': blink_LED(5, 5); send_char('p'); break;
            case 'q': blink_LED(4, 5); send_char('q'); break;
            case 'r': blink_LED(3, 5); send_char('r'); break;
            case 's': blink_LED(2, 5); send_char('s'); break;
            case 't': blink_LED(1, 5); send_char('t'); break;
            case 'u': blink_LED(5, 6); send_char('u'); break;
            case 'v': blink_LED(4, 6); send_char('v'); break;
            case 'w': blink_LED(3, 6); send_char('w'); break;
            case 'x': blink_LED(2, 6); send_char('x'); break;
            case 'y': blink_LED(1, 6); send_char('y'); break;
            case 'z': blink_LED(5, 7); send_char('z'); break;
            case '0': blink_LED(3, 7); send_char('0'); break;
            case '1': blink_LED(1, 7); send_char('1'); break;
            case '2': blink_LED(2, 7); send_char('2'); break;
            case '3': blink_LED(3, 7); send_char('3'); break;
            case '4': blink_LED(4, 7); send_char('4'); break;
            case '5': blink_LED(5, 7); send_char('5'); break;
            case '6': blink_LED(2, 8); send_char('6'); break;
            case '7': blink_LED(3, 8); send_char('7'); break;
            case '8': blink_LED(4, 8); send_char('8'); break;
            case '9': blink_LED(5, 8); send_char('9'); break;
            default: blink_LED(3, 1); send_char('#'); break;
        }
    }
}
#endif




#ifdef UART_BLUETOOTH
/*
 * prints alphabets A-Z and a-z
 * use cool term, default setting to observe
 * Using differnt pins as PA2 and 3 are connected to USB to PC
 */
#include "main.h"

//#define RX	(15)		//PA3, not used.
#define TX	(9)		//PA9

void configure_UART();
void send_char(char c);
void delay(int n);

int main(){

	configure_UART();

	while(1){		//print uppper and lower case chars
		for (int i=65; i<91; i++ ){
			send_char(i);
		}
		send_char('\n');
		delay (5);
		for (int i=97; i<122; i++ ){
			send_char(i);
		}
		send_char('\n');
		delay (5);
	}
}

void configure_UART(){

	//set up PA2 as UART in TX mode
	//enable GPIOA clock
	RCC->AHBENR |= RCC_AHBENR_GPIOAEN;
	GPIOA->MODER&= ~GPIO_MODER_MODER9_0;
	GPIOA->MODER|= GPIO_MODER_MODER9_1;		//set to 10 as Alt function
	GPIOA->AFR[1] &= ~GPIO_AFRH_AFSEL9_Msk;			//clear field for PA9 in AFH
	GPIOA->AFR[1] |= (1<< GPIO_AFRH_AFSEL9_Pos);					//set to alt 1 in pos 4


	//configure for Tx:  9600, 8N1
	//turn on the UART clock
	RCC->APB2ENR |= RCC_APB2ENR_USART1EN;

	//set baud rate 9600
	int USARTDIV=0x341; //8000000/(9600);		//0x341
	USART1->BRR=USARTDIV;
	//set 8 bit
	USART1->CR1 &=~USART_CR1_M; //clear both M0 and M1 in one step
	//No parity
	USART1->CR1 &=~USART_CR1_PCE;	//parity control disabled -no parity
	//1 stop bit
	USART1->CR2 &=~USART_CR2_STOP;	//clear both stop bits in one step

	//enable transmitter
	USART1->CR1 |=USART_CR1_TE;	//enable transmitter
	USART1->CR1 |=USART_CR1_UE;  //enable UART


}

void send_char(char c){
	//write char to TDR if TDR is empty
	while (!(USART1->ISR & USART_ISR_TXE)){}  //wait while not empty
	USART1->TDR = (0xFF & c);	//send the bottom 8 bits of c
}

void delay(int n)
{
	for(int i=0; i<n; i++){
		for(int j=0; j<64000;j++)
			asm("nop");
	}
}
#endif

