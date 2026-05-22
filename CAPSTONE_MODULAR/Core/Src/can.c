#include "stm32f407xx.h"
#include "can.h"

#define RX_BUFFER_SIZE 32
static CAN_RxMessage rx_buffer[RX_BUFFER_SIZE];
static volatile uint32_t rx_head = 0;
static volatile uint32_t rx_tail = 0;

void CAN_Init(void)
{
    /* Enable clocks */
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIODEN;
    RCC->APB1ENR |= RCC_APB1ENR_CAN1EN;
    (void)RCC->APB1ENR; /* clock settling */

    /* PD0=CAN1_RX, PD1=CAN1_TX → AF9 */
    GPIOD->MODER &= ~(GPIO_MODER_MODER0 | GPIO_MODER_MODER1);
    GPIOD->MODER |= (2UL << 0) | (2UL << 2);
    GPIOD->AFR[0] &= ~(0xFFUL);
    GPIOD->AFR[0] |= (9UL << 0) | (9UL << 4);
    GPIOD->OSPEEDR |= (3UL << 0) | (3UL << 2);
    GPIOD->PUPDR &= ~(GPIO_PUPDR_PUPDR0 | GPIO_PUPDR_PUPDR1);

    /* Exit sleep mode first */
    CAN1->MCR &= ~CAN_MCR_SLEEP;
    while (CAN1->MSR & CAN_MSR_SLAK);

    /* Enter initialization mode */
    CAN1->MCR |= CAN_MCR_INRQ;
    while (!(CAN1->MSR & CAN_MSR_INAK));

    /* ── BTR for 250kbps @ 16MHz HSI ──────────────────────
     * Prescaler=4(3+1), BS1=13(12+1), BS2=2(1+1), SJW=1(0+1)
     * Bit time = (1+13+2) × (1/16MHz × 4) = 4µs = 250kbps  */
    CAN1->BTR = 0;
    CAN1->BTR |= (3UL  <<  0);   /* BRP-1  = 3  */
    CAN1->BTR |= (12UL << 16);   /* BS1-1  = 12 */
    CAN1->BTR |= (1UL  << 20);   /* BS2-1  = 1  */
    CAN1->BTR |= (0UL  << 24);   /* SJW-1  = 0  */
    /* Normal mode — no loopback */
    CAN1->BTR &= ~(CAN_BTR_LBKM | CAN_BTR_SILM);

    /* Accept ONLY 0x18FEFB10 (speed PGN) */
    CAN1->FMR  |=  CAN_FMR_FINIT;
    CAN1->FA1R &= ~CAN_FA1R_FACT0;
    CAN1->FS1R |=  CAN_FS1R_FSC0;    /* 32-bit scale */
    CAN1->FM1R &= ~CAN_FM1R_FBM0;    /* mask mode */
    CAN1->FFA1R &= ~CAN_FFA1R_FFA0;  /* assign to FIFO0 */

    /* ID  = 0x18FEFB10 << 3 | IDE bit */
    CAN1->sFilterRegister[0].FR1 = (0x18FEFB10UL << 3) | (1UL << 2);
    /* Mask = check all 29 bits + IDE */
    CAN1->sFilterRegister[0].FR2 = (0x1FFFFFFFUL << 3) | (1UL << 2);

    CAN1->FA1R |=  CAN_FA1R_FACT0;
    CAN1->FMR  &= ~CAN_FMR_FINIT;

    /* Enable FIFO0 message pending interrupt */
    CAN1->IER |= CAN_IER_FMPIE0;

    /* Enable in NVIC */
    NVIC_SetPriority(CAN1_RX0_IRQn, 2);
    NVIC_EnableIRQ(CAN1_RX0_IRQn);

    /* Leave initialization mode */
    CAN1->MCR &= ~CAN_MCR_INRQ;
    while (CAN1->MSR & CAN_MSR_INAK);
}

void CAN_Transmit(uint32_t ext_id, uint8_t *data, uint8_t len)
{
    /* Wait for mailbox 0 to be free */
    uint32_t timeout = 100000UL;
    while (!(CAN1->TSR & CAN_TSR_TME0) && timeout--);
    if (timeout == 0) return;

    CAN1->sTxMailBox[0].TIR  = 0;
    CAN1->sTxMailBox[0].TIR  = (ext_id << 3) | CAN_TI0R_IDE;
    CAN1->sTxMailBox[0].TDTR = len & 0x0F;
    CAN1->sTxMailBox[0].TDLR = ((uint32_t)data[3] << 24) |
                                ((uint32_t)data[2] << 16) |
                                ((uint32_t)data[1] <<  8) |
                                ((uint32_t)data[0]);
    CAN1->sTxMailBox[0].TDHR = ((uint32_t)data[7] << 24) |
                                ((uint32_t)data[6] << 16) |
                                ((uint32_t)data[5] <<  8) |
                                ((uint32_t)data[4]);
    CAN1->sTxMailBox[0].TIR |= CAN_TI0R_TXRQ;
}

uint8_t CAN_Receive(CAN_RxMessage *msg)
{
    if (rx_head == rx_tail) return 0;
    *msg = rx_buffer[rx_tail];
    rx_tail = (rx_tail + 1) % RX_BUFFER_SIZE;
    return 1;
}

void CAN1_RX0_IRQHandler(void)
{
    if ((CAN1->RF0R & CAN_RF0R_FMP0) == 0) return;

    uint32_t next_head = (rx_head + 1) % RX_BUFFER_SIZE;
    if (next_head == rx_tail) {
        CAN1->RF0R |= CAN_RF0R_RFOM0;
        return;
    }

    uint32_t rir = CAN1->sFIFOMailBox[0].RIR;

    if (rir & CAN_RI0R_IDE)
        rx_buffer[rx_head].id = (rir >> 3) & 0x1FFFFFFF;
    else
        rx_buffer[rx_head].id = (rir >> 21) & 0x7FF;

    rx_buffer[rx_head].dlc = CAN1->sFIFOMailBox[0].RDTR & 0x0F;

    uint32_t low  = CAN1->sFIFOMailBox[0].RDLR;
    uint32_t high = CAN1->sFIFOMailBox[0].RDHR;

    rx_buffer[rx_head].data[0] = (uint8_t)(low         & 0xFF);
    rx_buffer[rx_head].data[1] = (uint8_t)((low >>  8) & 0xFF);
    rx_buffer[rx_head].data[2] = (uint8_t)((low >> 16) & 0xFF);
    rx_buffer[rx_head].data[3] = (uint8_t)((low >> 24) & 0xFF);
    rx_buffer[rx_head].data[4] = (uint8_t)(high        & 0xFF);
    rx_buffer[rx_head].data[5] = (uint8_t)((high >>  8) & 0xFF);
    rx_buffer[rx_head].data[6] = (uint8_t)((high >> 16) & 0xFF);
    rx_buffer[rx_head].data[7] = (uint8_t)((high >> 24) & 0xFF);

    CAN1->RF0R |= CAN_RF0R_RFOM0;
    rx_head = next_head;

    /* Toggle LED on every received frame */
    GPIOB->ODR ^= (1UL << 0);
}
