/*

Este archivo va TODOS los prototipos relacionados con la UART, 
así como las macros necesarias para configurar el periférico.

*/

#ifndef USER_UART_H_
#define USER_UART_H_

#include <stdint.h>
#include <stdio.h>


/* ── BRR para 9600 bps a 32 MHz ── */
#define USARTDIV   0x0D05;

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
void    USER_USART1_Send_8bit(uint8_t Data);


void USER_USART2_Init(void);
void USER_USART2_SendString(char *str);

#endif /* USER_UART_H_ */