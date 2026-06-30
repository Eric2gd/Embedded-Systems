//#define IWDG_DEMO		//ok
//#define IWDG2			//ok. Gets stuck on Green after blinking RY 10x. with WDG, it resets and resumes.
#define SLEEP

#ifdef IWDG_DEMO
/**
 * Connect external LEDs PA9, PB7 and PC6 (next to each other in middle)
 * LEDs flash in sequence.
 *  when setup_WDT is run will, because of NOT servicing of WDT, it will reset the board
 *  enable servicing at regular intervals in the RYG_sequence() fxn.
 *  Step 1: run code with "setup_wdt()" commented, and all SERVICE_WDG also commented
 *  Step 2: include setup_wdt() included, but all  SERVICE_WDG also commented
 *  Step 3: include setup_wdt(), also include SERVICE_WDG
 */
#include "stm32f0xx.h"

#define RED				(9)		//as output
#define YELLOW			(7)
#define GREEN			(6)




void delay(int n);
void setup_GPIOs();
void RYG_sequence(void);
void setup_WDT();
#define SERVICE_WDG()	IWDG->KR = 0xAAAA

int main(void) {

	setup_WDT();		//comment this to disable WDT, comment for step 1
	setup_GPIOs();
	while (1) {
		RYG_sequence();
	}
}


void setup_WDT(){
	//internal LSI =40kHz
	IWDG->KR = 0xCCCC; //start
	IWDG->KR = 0x5555;	//enable WRITE_ACCESS;
	IWDG->PR = (IWDG_PR_PR_1 | IWDG_PR_PR_0);	//prescael value 011 (= /32)
	IWDG->RLR = 1250; //625;	//set RELOAD, corresponds to 1sec/ 0.5 sec
	while (IWDG->SR) {}		//wait for flag to be zero
	IWDG->KR = 0xAAAA;	//service REFRESH;
}


void setup_GPIOs(){
	RCC->AHBENR|= RCC_AHBENR_GPIOAEN | RCC_AHBENR_GPIOBEN | RCC_AHBENR_GPIOCEN;		//enable A,B,C

	GPIOA->MODER |=(1<<(2*RED));	//set PA9 as output		R	default push-pull, low speed,
	GPIOC->MODER |=(1<<(2*YELLOW));	//set PC7 as output		Y
	GPIOB->MODER |=(1<<(2*GREEN));	//set PB6 as output		G
}

void RYG_sequence(void){
	int duration=5;
	GPIOA->BSRR |=(1<<RED);		//red ON
	GPIOC->BRR |=(1<<YELLOW);	//yellow OFF
	GPIOB->BRR |=(1<<GREEN);	//green OFF
	delay(duration);
	SERVICE_WDG();							//uncomment for step 3
	GPIOA->BRR |=(1<<RED);		//red OFF
	GPIOC->BSRR |=(1<<YELLOW);	//yellow ON
	GPIOB->BRR |=(1<<GREEN);	//green OFF
	delay(duration);
	SERVICE_WDG();							//uncomment for step 3
	GPIOA->BRR |=(1<<RED);		//red OFF
	GPIOC->BRR |=(1<<YELLOW);	//yellow OFF
	GPIOB->BSRR |=(1<<GREEN);	//green ON
	delay(duration);
//	SERVICE_WDG();							//uncomment for step 3
	GPIOB->BRR |=(1<<GREEN);	//green OFF		//making sure all are off at the end
}

void delay(int n)
{
	for(int i=0; i<n; i++){
		for(int j=0; j<64000;j++){
			asm("nop");
		}
	}
}

#endif




#ifdef IWDG2		//more interesting. Will toggle RED & YELLOW alternately 10x and
					//get into infinite loop. WDOG wont get serviced in systick.
					//will show GREEN when frozen
					//test this initially with setup_WDT() disabled.

/*
 * step 1: exclude setup_wdt()
 * step 2: include setup_wdt(), but keep SERVICE_WDG() commented
 * step 3:	uncomment SERVICE_WDG()
 */
#include "stm32f0xx.h"


#define RED				(9)		//as output
#define YELLOW			(7)
#define GREEN			(6)
#define MASK(X)			(1<<X)


#define SERVICE_WDG()	IWDG->KR = 0xAAAA



void setup_WDT();
void setup_GPIOs();
void task();
void delay(int n);

int main(void){
	setup_WDT();		//comment this to disable WDT
	setup_GPIOs();

    while(1)
    {
    	task();

    }
}

void task(){		//this task gets stuck after 10 sec. It displays both RED+GREEN. a "fault condition"
					//recoverable fault condition by reseting the board.
	static unsigned long times=0;

	SERVICE_WDG();
		times++;
		GPIOA->ODR ^=(1<<RED);		//toggle RED
		GPIOC->ODR ^=(1<<YELLOW);	//Toggle Green
		delay(8);

	if (times>=10)
		while(1){
			GPIOB->ODR |=MASK(GREEN);	//turn on green
		}
}

void setup_WDT(){
	//internal LSI =40kHz
	IWDG->KR = 0xCCCC; //start
	IWDG->KR = 0x5555;	//enable WRITE_ACCESS;
	IWDG->PR = (IWDG_PR_PR_1 | IWDG_PR_PR_0);	//prescael value 011 (= /32)
	IWDG->RLR = 1250; //625;	//set RELOAD, corresponds to 1sec/ 0.5 sec
	while (IWDG->SR) {}		//wait for flag to be zero
	IWDG->KR = 0xAAAA;	//service REFRESH;
}


void setup_GPIOs(){
	RCC->AHBENR|= RCC_AHBENR_GPIOAEN | RCC_AHBENR_GPIOBEN | RCC_AHBENR_GPIOCEN;		//enable A,B,C

	GPIOA->MODER |=(1<<(2*RED));	//set PA9 as output		R	default push-pull, low speed,
	GPIOC->MODER |=(1<<(2*YELLOW));	//set PC7 as output		Y
	GPIOB->MODER |=(1<<(2*GREEN));	//set PB6 as output		G

	GPIOA->ODR |=(1<<RED);	//turn ON RED initially
	GPIOC->ODR &= ~(YELLOW);	//turn OFF yellow initially. They will thus alternate later
}


void delay(int n)
{
	for(int i=0; i<n; i++){
		for(int j=0; j<64000;j++){
			asm("nop");
		}
	}
}
/**
 * TODO: create updated example with longer time, that will get into a loop after blining 5x
 */
#endif


//will need to measure currents as proof
#ifdef SLEEP
#include "stm32f0xx.h"
/**
 * uses onboard LED and onboard blue push button
 * already blinks slowly then interrupt makes a fast blink
 */

void delay(int n);
void setup_deep_sleep(void);
void setup_stop_mode(void);
void setup_sleep_mode(void);
void setup_standby_sleep(void);

int main(){
	__disable_irq();
//configure PA5 as output
RCC->AHBENR|= RCC_AHBENR_GPIOAEN;		//enable A

GPIOA->MODER |= GPIO_MODER_MODER5_0;
GPIOA->MODER &= ~GPIO_MODER_MODER5_1;	//set for output 01
GPIOA->BSRR |= GPIO_BSRR_BS_5;	//set bit, turns on the LED , it is active high

//Configure  PC13 as input
RCC->AHBENR |= RCC_AHBENR_GPIOCEN;	//activate peripheral clock
GPIOC->MODER &= ~GPIO_MODER_MODER13_0;	//set for input (00)
GPIOC->MODER &= ~GPIO_MODER_MODER13_1;
//pull up pull down  .//set to 01 as pull up
												//<<<<<<<<<<<<<recently enabled
GPIOC->PUPDR |= GPIO_PUPDR_PUPDR13_0;
GPIOC->PUPDR &= ~GPIO_PUPDR_PUPDR13_1;	// set 01

//configuration clock for SYSCFG/EXTI
RCC->APB2ENR |= RCC_APB2ENR_SYSCFGEN;

//set up for interrupts for PC13 (actually setting up EXTICR4 (but indexing starts from 0)
SYSCFG->EXTICR[3] &=~ SYSCFG_EXTICR4_EXTI13_Msk;	//0xF0; //for #13. //NB: the index is 3 but refers to CR4
SYSCFG->EXTICR[3] |= SYSCFG_EXTICR4_EXTI13_PC;		//setting bits 7654 to 0010

//set up EXTI IMR & RTSR/FTSR (rising/falling trigger selection (see section 11.3)
EXTI->IMR |= EXTI_IMR_IM13;  //enable interrupts, Line 13 is not masked
EXTI->FTSR |= EXTI_FTSR_FT13;	//enable falling trigger for line 13
//EXTI->PR |= EXTI_PR_PIF13;

NVIC_SetPriority(EXTI4_15_IRQn, 0);	//set priority of IRQ
NVIC_EnableIRQ(EXTI4_15_IRQn);		//enable IRQs on this line
__enable_irq();				//enable system-wide IRQs



while (1){
	//slow blink
	int duration=5;
	GPIOA->BSRR |= GPIO_BSRR_BS_5;
	delay(duration);
//	setup_sleep_mode();	//ok 	-light
	setup_stop_mode();	//ok	-medium
//	setup_standby_sleep();// ok, wake up pending		-deepest
	GPIOA->BSRR |= GPIO_BSRR_BR_5;
	delay(duration);

}
}

//write the handler for the IRQ
//void EXTI4_15_IRQHandler(void){
void EXTI4_15_IRQHandler(void){
	//the activity here should be quick.
	//This is illustrative, and will be refactored subsequently
	int duration =5;
	GPIOA->BSRR |= GPIO_BSRR_BS_5;
	delay(duration);
	GPIOA->BSRR |= GPIO_BSRR_BR_5;
	delay(duration);
	GPIOA->BSRR |= GPIO_BSRR_BS_5;
	delay(duration);
	GPIOA->BSRR |= GPIO_BSRR_BR_5;
	delay(duration);
	GPIOA->BSRR |= GPIO_BSRR_BS_5;
	EXTI->PR |= EXTI_PR_PIF13; 	//clear pending interrupt flag

}


void delay(int n)
{
	for(int i=0; i<n; i++){
		for(int j=0; j<64000;j++)
			asm("nop");
	}
}

//-ok. Litrally needs only __WFI() (chk: after enabling PWR)
void setup_sleep_mode(void){		//light sleep
	//enable the PWR control clock
	RCC->APB1ENR |= RCC_APB1ENR_PWREN;			//no needed in this fxn as PWR register not used.
	// clear SLEEPDEEP bit of Cortex System Control Register
	SCB->SCR &= ~SCB_SCR_SLEEPDEEP_Msk;	//cleared- not sleep deep. see ref man
	SCB->SCR &= ~SCB_SCR_SLEEPONEXIT_Msk;	//cleared (as directed in ref man)
	__WFI() ;

}



void setup_standby_sleep(void){		//lowest power (deepest sleep)
	//enable the PWR control clock
	RCC->APB1ENR |= RCC_APB1ENR_PWREN;
	// Set SLEEPDEEP bit of Cortex System Control Register
	SCB->SCR |= SCB_SCR_SLEEPDEEP_Msk;	//bit 2	-set for deep sleep
	PWR->CR |= PWR_CR_PDDS;	//enter standby mode (not stop)
	PWR->CR |= PWR_CR_CWUF;	//clear wake up flag in CSR
	__WFI() ;

}

void setup_stop_mode(void){		//lowest power (deepest sleep)
	//enable the PWR control clock
	RCC->APB1ENR |= RCC_APB1ENR_PWREN;
	// Set SLEEPDEEP bit of Cortex System Control Register
	SCB->SCR |= SCB_SCR_SLEEPDEEP_Msk;	//bit 2	-set for deep sleep
	PWR->CR &= ~PWR_CR_PDDS;	//enter standby mode (not stop)
	PWR->CR |= PWR_CR_CWUF;	//clear wake up flag in CSR
	__WFI() ;

}

#endif
