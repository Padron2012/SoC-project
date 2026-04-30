    /**
     ******************************************************************************
    * @file           : main_uart.c
    * @author         : Equipo 5
    * @board          : NUCLEO-F103RB
    ******************************************************************************
    * Funcionalidad:
    * - Transmite mensaje por UART pidiendo presionar 't'
    * - Espera recibir un caracter por UART
    * - Si el caracter es 't', hace toggle del LED en PA5 (LD2)
    * - Repite indefinidamente
    ******************************************************************************
    */

    #include <stdint.h>
    #include "main.h"
    #include "user_uart.h"

    int main(void)
    {
        uint8_t received;

        USER_SystemClock_Config( );
        USER_GPIO_Init( );
        USER_USART1_Init( );

        for(;;){
            printf("Presiona la tecla 't' para intercambiar el estado del LED...\r\n");
            received = USER_UART1_Receive_8bit( );
            if( received == 't' ){
                GPIOA->ODR ^= ( 0x1UL << 5U );  //toggle PA5 = LD2
            }
        }
    }

    void USER_GPIO_Init( void ){
        // ---- Puerto A: TX (PA9), RX (PA10) y LED (PA5) ----
        RCC->APB2ENR    |=  ( 0x1UL <<  2U );  //GPIOA clock enable

        //PA5 como Output Push-Pull 2MHz (LD2, activo en alto)
        //CRL bits [23:20] controlan PA5
        GPIOA->CRL      &= ~( 0xFUL << 20U );  //limpiar bits de PA5
        GPIOA->CRL      |=  ( 0x2UL << 20U );  //PA5: Output Push-Pull 2MHz
        GPIOA->ODR      &= ~( 0x1UL <<  5U );  //LED apagado al inicio

        //PA9 como Alternate Function Push-Pull (USART1_TX)
        //CRH bits [7:4] controlan PA9
        GPIOA->CRH      &= ~( 0xFUL <<  4U );  //limpiar bits de PA9
        GPIOA->CRH      |=  ( 0xAUL <<  4U );  //PA9: AF Push-Pull 2MHz

        //PA10 como Input Floating (USART1_RX)
        //CRH bits [11:8] controlan PA10
        GPIOA->CRH      &= ~( 0xFUL <<  8U );  //limpiar bits de PA10
        GPIOA->CRH      |=  ( 0x4UL <<  8U );  //PA10: Input Floating
    }

    void USER_SystemClock_Config( void ){
        FLASH->ACR  &= ~( 0x5UL <<  0U );
        FLASH->ACR  |=  ( 0x2UL <<  0U );
        RCC->CFGR   &= ~( 0x1UL << 16U )
                    &  ~( 0x7UL << 11U )
                    &  ~( 0x3UL <<  8U );
        RCC->CFGR   |=  ( 0xFUL << 18U )
                    |   ( 0x4UL <<  8U );
        RCC->CR     |=  ( 0x1UL << 24U );
        while( !(RCC->CR & ~( 0x1UL << 25U )));
        RCC->CFGR   &= ~( 0x1UL <<  0U );
        RCC->CFGR   |=  ( 0x2UL <<  0U );
        while( 0x8UL != ( RCC->CFGR & 0xCUL ));
    }