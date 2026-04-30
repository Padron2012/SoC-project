 /**
 ******************************************************************************
 * @file    user_uart.h
 * @author  Equipo 5
 * @board   NUCLEO-F103RB (STM32F103RB)
 ******************************************************************************
 * @brief   Interfaz del módulo USART1 — 115200 bps, 8N1.
 *          Redirige printf() al puerto serie mediante _write().
 *
 *  Pines: PA9 → TX (AF PP)   PA10 → RX (Input Floating)
 *
 *  Cálculo BRR para 115200 @ 64 MHz:
 *    USARTDIV = 64 000 000 / (16 × 115 200) = 34.722
 *    Mantisa  = 34   = 0x22
 *    Fracción = round(0.722 × 16) = 12 = 0xC
 *    BRR = 0x22C
 ******************************************************************************
 */

#ifndef USER_UART_H_
#define USER_UART_H_

#include <stdint.h>
#include <stdio.h>

/* ── BRR para 115200 bps a 64 MHz ── */
#define USARTDIV   0x22C

/* ── Bits de control ── */
#define USART_CR1_UE    ( 0x1UL << 13U )
#define USART_CR1_M     ( 0x1UL << 12U )
#define USART_CR1_TE    ( 0x1UL <<  3U )
#define USART_CR1_RE    ( 0x1UL <<  2U )
#define USART_CR2_STOP  ( 0x3UL << 12U )
#define USART_SR_TXE    ( 0x1UL <<  7U )
#define USART_SR_RXNE   ( 0x1UL <<  5U )

/* ── Prototipos ── */
int     _write(int file, char *ptr, int len);
void    USER_USART1_Init(void);
void    USER_USART1_Transmit(uint8_t *pData, uint16_t size);
uint8_t USER_UART1_Receive_8bit(void);

#endif /* USER_UART_H_ */