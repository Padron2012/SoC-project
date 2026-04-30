/**
 ******************************************************************************
 * @file    user_uart.c
 * @author  Equipo 5
 * @board   NUCLEO-F103RB (STM32F103RB)
 ******************************************************************************
 * @brief   Implementación USART1 — 115200 bps, 8N1.
 *          _write() redirige printf() al puerto serie (newlib syscall).
 ******************************************************************************
 */

#include <stdint.h>
#include "main.h"
#include "user_uart.h"

static void USER_USART1_Send_8bit(uint8_t Data);

/* ── _write: syscall que redirige printf() → USART1 ── */
int _write(int file, char *ptr, int len) {
    for (int i = 0; i < len; i++) {
        while (!(USART1->SR & USART_SR_TXE));
        USART1->DR = *ptr++;
    }
    return len;
}

/* ── USER_USART1_Init — configura USART1 a 115200 bps, 8N1 ── */
void USER_USART1_Init(void) {
    /* 1. Habilitar reloj USART1 (APB2ENR bit 14) */
    RCC->APB2ENR |= (0x1UL << 14U);

    /* 2. USART Enable */
    USART1->CR1 |= USART_CR1_UE;

    /* 3. 8 bits de datos (M = 0) */
    USART1->CR1 &= ~USART_CR1_M;

    /* 4. 1 stop bit (STOP = 00) */
    USART1->CR2 &= ~USART_CR2_STOP;

    /* 5. Baud rate = 115200 @ 64 MHz → BRR = 0x22C */
    USART1->BRR = USARTDIV;

    /* 6-7. Habilitar TX y RX */
    USART1->CR1 |= USART_CR1_TE;
    USART1->CR1 |= USART_CR1_RE;
}

/* ── USER_UART1_Receive_8bit — recibe un byte (bloqueante) ── */
uint8_t USER_UART1_Receive_8bit(void) {
    while (!(USART1->SR & USART_SR_RXNE));
    return (uint8_t)(USART1->DR);
}

/* ── USER_USART1_Transmit — envía N bytes ── */
void USER_USART1_Transmit(uint8_t *pData, uint16_t size) {
    for (int i = 0; i < size; i++) {
        USER_USART1_Send_8bit(*pData++);
    }
}

static void USER_USART1_Send_8bit(uint8_t Data) {
    while (!(USART1->SR & USART_SR_TXE));
    USART1->DR = Data;
}