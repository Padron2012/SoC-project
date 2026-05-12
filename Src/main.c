/**
 *  Main actual asi todo poderoso q tiene todo todote 
 * (ojalá no se me olvide borrar esto antes de enviar el proyecto)
 * El main2.c es el main de la act pasada aun no se borra
 * pq capaz q nos funciona algo para acá
 * 
 */

 
#include <stdint.h>
#include <stdio.h>
#include "main.h"
#include "user_uart.h"
#include "user_timer.h"
#include "EngTrModel.h"   // el archivo de transmisión
#include "lcd.h"          // el archivo de la LCD

int main(void){

    USER_SystemClock_Config();   // Configuración del reloj del sistema
    USER_GPIO_Init();              // Configuración de los GPIOs
    USER_USART1_Init();            // Configuración de la UART1
    EngTrModel_Init();             // Configuración del modelo de transmisión

    for(;;){

    }
}

void USER_GPIO_Init(void)
{
    // aquí van los pines — los vamos agregando uno por uno
}

void USER_SystemClock_Config(void) {

    /* 1. Flash latency: 2 wait states */
    FLASH->ACR &= ~(0x7UL << 0U);
    FLASH->ACR |=  (0x2UL << 0U);

    /* 2. Limpiar fuente PLL, APB2, APB1, multiplicador */
    RCC->CFGR &= ~(0x1UL << 16U)   /* PLLSRC */
              &  ~(0x7UL << 11U)   /* PPRE2  */
              &  ~(0x7UL <<  8U)   /* PPRE1  */
              &  ~(0xFUL << 18U);  /* PLLMUL */

    /* 3. PLL × 16: PLLMUL = 1111b (bits [21:18]) */
    RCC->CFGR |= (0xFUL << 18U);

    /* 4. APB1 / 2: PPRE1 = 100b (bits [10:8]) */
    RCC->CFGR |= (0x4UL << 8U);

    /* 5. Encender PLL y esperar listo */
    RCC->CR |= (0x1UL << 24U);
    while (!(RCC->CR & (0x1UL << 25U)));

    /* 6. Seleccionar PLL como SYSCLK */
    RCC->CFGR &= ~(0x3UL << 0U);
    RCC->CFGR |=  (0x2UL << 0U);
    while ((RCC->CFGR & (0x3UL << 2U)) != (0x2UL << 2U));
}