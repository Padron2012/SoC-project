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
    USER_GPIO_Init();            // Configuración de los GPIOs
    USER_USART1_Init();          // Configuración de la UART1
    USER_USART2_Init();          // Configuración de la UART2
    USER_ADC1_Init();            // Configuración para la conversion ADC
    USER_TIM3_PWM_Init();      // 7. PWM para los 4 LEDs
    USER_TIM4_Init();            // Timer para el modelo
    LCD_Init();                  // Inicializamos el LCD   
    EngTrModel_initialize();           // Configuración del modelo de transmisión

    for(;;){

    }
}

void USER_GPIO_Init(void) {

// ── GPIOA ──

    // reloj GPIOA
    RCC->APB2ENR = RCC->APB2ENR | (0x1UL << 2U);   

    // PA0 → Input analógico (ADC)
    GPIOA->CRL = GPIOA->CRL & ~(0xFUL << 0U);    // limpiar PA0 → 0000 = analog input

    // PA2 → USART2 TX → AF Push-Pull 2MHz → 1010
    GPIOA->CRL = GPIOA->CRL & ~(0xFUL <<  8U);
    GPIOA->CRL = GPIOA->CRL | (0x1UL << 11U) | (0x1UL <<  9U);

    // PA3 → USART2 RX → Input Floating → 0100
    GPIOA->CRL = GPIOA->CRL & ~(0xFUL << 12U);
    GPIOA->CRL = GPIOA->CRL | (0x1UL << 14U);

    // PA6 → TIM3_CH1 → AF Push-Pull 2MHz → 1010
    GPIOA->CRL = GPIOA->CRL & ~(0xFUL << 24U);
    GPIOA->CRL = GPIOA->CRL |  (0x1UL << 27U) | (0x1UL << 25U);

    // PA7 → TIM3_CH2 → AF Push-Pull 2MHz → 1010
    GPIOA->CRL = GPIOA->CRL & ~(0xFUL << 28U);
    GPIOA->CRL = GPIOA->CRL |  (0x1UL << 31U) | (0x1UL << 29U);

    // PA9 → USART1 TX → AF Push-Pull 2MHz → 1010
    GPIOA->CRH = GPIOA->CRH & ~(0xFUL <<  4U);
    GPIOA->CRH |=  (0x1UL <<  7U) | (0x1UL <<  5U);

    // PA10 → USART1 RX → Input Floating → 0100
    GPIOA->CRH = GPIOA->CRH & ~(0xFUL <<  8U);
    GPIOA->CRH = GPIOA->CRH | (0x1UL << 10U);

// ── GPIOB ──
    RCC->APB2ENR = RCC->APB2ENR | (0x1UL << 3U);   // reloj GPIOB

    // PB0 → TIM3_CH3 → AF Push-Pull 2MHz → 1010
    GPIOB->CRL = GPIOB->CRL & ~(0xFUL <<  0U);
    GPIOB->CRL = GPIOB->CRL | (0x1UL <<  3U) | (0x1UL <<  1U);

    // PB1 → TIM3_CH4 → AF Push-Pull 2MHz → 1010
    GPIOB->CRL = GPIOB->CRL & ~(0xFUL <<  4U);
    GPIOB->CRL = GPIOB->CRL | (0x1UL <<  7U) | (0x1UL <<  5U);

// ── GPIOC ──
    RCC->APB2ENR = RCC->APB2ENR | (0x1UL << 4U);   // reloj GPIOC

    // PC6 =  LCD RS → Output Push-Pull 2MHz → 0010
    GPIOC->CRL = GPIOC->CRL & ~(0xFUL << 24U);
    GPIOC->CRL = GPIOC->CRL | (0x1UL << 25U);

    // PC7 = LCD RW → Output Push-Pull 2MHz → 0010
    GPIOC->CRL = GPIOC->CRL & ~(0xFUL << 28U);
    GPIOC->CRL = GPIOC->CRL | (0x1UL << 29U);

    // PC8 = LCD EN → Output Push-Pull 2MHz → 0010
    GPIOC->CRH = GPIOC->CRH & ~(0xFUL <<  0U);
    GPIOC->CRH = GPIOC->CRH | (0x1UL <<  1U);

    // PC9 = LCD D4 → Output Push-Pull 2MHz → 0010
    GPIOC->CRH = GPIOC->CRH & ~(0xFUL <<  4U);
    GPIOC->CRH = GPIOC->CRH | (0x1UL <<  5U);

    // PC10 = LCD D5 → Output Push-Pull 2MHz → 0010
    GPIOC->CRH = GPIOC->CRH & ~(0xFUL <<  8U);
    GPIOC->CRH = GPIOC->CRH | (0x1UL <<  9U);

    // PC11 = LCD D6 → Output Push-Pull 2MHz → 0010
    GPIOC->CRH = GPIOC->CRH & ~(0xFUL << 12U);
    GPIOC->CRH = GPIOC->CRH | (0x1UL << 13U);

    // PC12 = LCD D7 → Output Push-Pull 2MHz → 0010
    GPIOC->CRH = GPIOC->CRH & ~(0xFUL << 16U);
    GPIOC->CRH = GPIOC->CRH | (0x1UL << 17U);

    // PC13 → Botón freno → Input Pull-down → 1000
    GPIOC->CRH = GPIOC->CRH & ~(0xFUL << 20U);
    GPIOC->CRH = GPIOC->CRH | (0x1UL << 23U);
    //GPIOC->ODR = GPIOC->CRH & ~(0x1UL << 13U);   // activar pull-down
    GPIOC->ODR |= (0x1UL << 13U);   // pull-up activado para PC13
}


void USER_SystemClock_Config(void) {

    /* 1. Flash latency: 2 wait states */
    FLASH->ACR = FLASH->ACR & ~(0x7UL << 0U);
    FLASH->ACR = FLASH->ACR | (0x2UL << 0U);

    /* 2. Limpiar fuente PLL, APB2, APB1, multiplicador */
    RCC->CFGR = RCC->CFGR & ~(0x1UL << 16U)   /* PLLSRC */
              &  ~(0x7UL << 11U)   /* PPRE2  */
              &  ~(0x7UL <<  8U)   /* PPRE1  */
              &  ~(0xFUL << 18U);  /* PLLMUL */

    /* 3. PLL × 16: PLLMUL = 1111b (bits [21:18]) */
    RCC->CFGR = RCC->CFGR | (0xFUL << 18U);

    /* 4. APB1 / 2: PPRE1 = 100b (bits [10:8]) */
    RCC->CFGR = RCC->CFGR | (0x4UL << 8U);

    /* 5. Encender PLL y esperar listo */
    RCC->CR = RCC->CR | (0x1UL << 24U);
    while (!(RCC->CR & (0x1UL << 25U)));

    /* 6. Seleccionar PLL como SYSCLK */
    RCC->CFGR = RCC->CFGR & ~(0x3UL << 0U);
    RCC->CFGR = RCC->CFGR | (0x2UL << 0U);
    while ((RCC->CFGR & (0x3UL << 2U)) != (0x2UL << 2U));
}