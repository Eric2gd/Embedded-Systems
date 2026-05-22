#include "stm32f0xx.h"
#include <stdint.h>

#define DMA_REQ_USART2_TX   (9U)

volatile int dma_ready = 1;

char msg[] = "There was an old man named Michael Finnigan\n";


void GPIOA_Init_PA2_USART2_TX(void)
{
    RCC->AHBENR |= (1U << 17);   // GPIOAEN

    // PA2 → Alternate Function mode (10)
    GPIOA->MODER &= ~(3U << (2*2));
    GPIOA->MODER |=  (2U << (2*2));

    // AF1 for USART2 TX
    GPIOA->AFR[0] &= ~(0xF << (2*4));
    GPIOA->AFR[0] |=  (1U << (2*4));
}


void USART2_Init(void)
{
    RCC->APB1ENR |= (1U << 17);    // USART2EN
    USART2->BRR = 0x341;  // ≈ 0x341

    USART2->CR1 |= (1U << 3);      // TE = 1
    USART2->CR3 |= (1U << 7);      // DMAT = 1
    USART2->CR1 |= (1U << 0);      // UE = 1
}


void DMA1_Init(void)
{
    RCC->AHBENR |= (1U << 0);      // DMA1EN

    // Clear all Channel 2 flags (GIF2, TCIF2, HTIF2, TEIF2)
    DMA1->IFCR |= (1U << 4);       // CGIF2 bit position = 4

    NVIC_EnableIRQ(DMA1_Ch2_3_DMA2_Ch1_2_IRQn);
}


void DMA1_CH2_StartTransfer(uint32_t src_addr, uint32_t dst_addr, uint16_t length)
{
    if (!dma_ready) return;
    dma_ready = 0;

    /* -------- 1) Select DMA request: C2S = 1001 (USART2_TX) -------- */
    DMA1->CSELR &= ~(0xF << 4);                // Clear C2S bits (position 4..7)
    DMA1->CSELR |=  (DMA_REQ_USART2_TX << 4);  // Write 1001b into C2S[3:0]

    /* -------- 2) Disable channel before writing to registers -------- */
    DMA1_Channel2->CCR &= ~(1U << 0);          // EN = 0
    while (DMA1_Channel2->CCR & (1U << 0));    // Wait until off

    // Clear any pending flags
    DMA1->IFCR |= (1U << 4);

    /* -------- 3) Set source, destination, length -------- */
    DMA1_Channel2->CPAR  = dst_addr;     // Peripheral register = USART2->TDR
    DMA1_Channel2->CMAR  = src_addr;     // Memory buffer start
    DMA1_Channel2->CNDTR = length;       // Number of bytes to send

    /* -------- 4) Configure Channel 2 Control Register -------- */
    DMA1_Channel2->CCR  = 0;             // Reset everything

    DMA1_Channel2->CCR |= (1U << 4);

    // MINC = 1 (increment memory pointer)
    DMA1_Channel2->CCR |= (1U << 7);

    // PINC = 0 (TDR stays same address)
    // PSIZE = 00 (8-bit)
    // MSIZE = 00 (8-bit)
    // CIRC = 0 (normal mode)

    // Enable interrupts: transfer complete + transfer error
    DMA1_Channel2->CCR |= (1U << 1);  // TCIE
    DMA1_Channel2->CCR |= (1U << 3);  // TEIE

    /* -------- 5) Start transfer -------- */
    DMA1_Channel2->CCR |= (1U << 0);  // EN = 1
}


/* ============================================================
   DMA1 CH2 Interrupt Handler
   ============================================================ */
void DMA1_Ch2_3_DMA2_Ch1_2_IRQHandler(void)
{
    // TCIF2 = bit 5
    if (DMA1->ISR & (1U << 5))
    {
        DMA1->IFCR |= (1U << 4);        // Clear GIF2 (clears TCIF2, TEIF2, HTIF2)
        DMA1_Channel2->CCR &= ~(1U << 0);
        dma_ready = 1;                  // ready for next transfer
    }
}


/* ============================================================
   MAIN
   ============================================================ */
int main(void)
{
    GPIOA_Init_PA2_USART2_TX();
    DMA1_Init();
    USART2_Init();

    uint16_t len = sizeof(msg);

    while (1)
    {
        DMA1_CH2_StartTransfer((uint32_t)msg,
                               (uint32_t)&USART2->TDR,
                               len);
    }
}
