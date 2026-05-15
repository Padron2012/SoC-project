/**
 En este programa se define todo de registros del STM32 que vayas a usar, pines, constantes, ADC
 (probablemente no lo vayamos a tocar asi que asi dejalo)
 */

#ifndef MAIN_H_
#define MAIN_H_

#include <stdint.h>

/* ─── FLASH ──── */
typedef struct {
    volatile uint32_t ACR;
    volatile uint32_t KEYR;
    volatile uint32_t OPTKEYR;
    volatile uint32_t SR;
    volatile uint32_t CR;
    volatile uint32_t AR;
    volatile uint32_t reserved;
    volatile uint32_t OBR;
    volatile uint32_t WRPR;
} FLASH_TypeDef;

/* ─── RCC ───── */
typedef struct {
    volatile uint32_t CR;
    volatile uint32_t CFGR;
    volatile uint32_t CIR;
    volatile uint32_t APB2RSTR;
    volatile uint32_t APB1RSTR;
    volatile uint32_t AHBENR;
    volatile uint32_t APB2ENR;   // relojes APB2: GPIOA,B,C, USART1
    volatile uint32_t APB1ENR;   // relojes APB1: TIM2
    volatile uint32_t BDCR;
    volatile uint32_t CSR;
} RCC_TypeDef;

/* ─── GPIO ───── */
typedef struct {
    volatile uint32_t CRL;   // configuración pines 0-7
    volatile uint32_t CRH;   // configuración pines 8-15
    volatile uint32_t IDR;   // entrada
    volatile uint32_t ODR;   // salida
    volatile uint32_t BSRR;  // set/reset atómico
    volatile uint32_t BRR;   // reset
    volatile uint32_t LCKR;  // lock
} GPIO_TypeDef;

/* ─── USART ──── */
typedef struct {
    volatile uint32_t SR;
    volatile uint32_t DR;
    volatile uint32_t BRR;
    volatile uint32_t CR1;
    volatile uint32_t CR2;
    volatile uint32_t CR3;
    volatile uint32_t GTPR;
} USART_TypeDef;

/* ─── ADC ──── */
typedef struct {
    volatile uint32_t SR;     // status
    volatile uint32_t CR1;    // control 1
    volatile uint32_t CR2;    // control 2
    volatile uint32_t SMPR1;  // sample time canal 10-17
    volatile uint32_t SMPR2;  // sample time canal 0-9
    volatile uint32_t JOFR1;  // offset canal inyectado (no lo usamos)
    volatile uint32_t JOFR2;
    volatile uint32_t JOFR3;
    volatile uint32_t JOFR4;
    volatile uint32_t HTR;    // umbral alto watchdog
    volatile uint32_t LTR;    // umbral bajo watchdog
    volatile uint32_t SQR1;   // secuencia conversión 13-16
    volatile uint32_t SQR2;   // secuencia conversión 7-12
    volatile uint32_t SQR3;   // secuencia conversión 1-6
    volatile uint32_t DR;     // resultado de la conversión ← este es el importante
} ADC_TypeDef;

/* ─── NVIC ─── */
typedef struct {
    volatile uint32_t ISER[8];   // Interrupt Set-Enable Registers
    volatile uint32_t RESERVED0[24];
    volatile uint32_t ICER[8];   // Interrupt Clear-Enable Registers
    volatile uint32_t RESERVED1[24];
    volatile uint32_t ISPR[8];   // Interrupt Set-Pending Registers
    volatile uint32_t RESERVED2[24];
    volatile uint32_t ICPR[8];   // Interrupt Clear-Pending Registers
    volatile uint32_t RESERVED3[24];
    volatile uint32_t IABR[8];   // Interrupt Active Bit Registers
    volatile uint32_t RESERVED4[56];
    volatile uint8_t  IP[240];   // Interrupt Priority Registers (1 byte cada uno)
    volatile uint32_t RESERVED5[644];
    volatile uint32_t STIR;      // Software Trigger Interrupt Register
} NVIC_TypeDef;

/* ─── Direcciones base (RM0008, mapa de memoria) ──── */
#define FLASH_BASE   0x40022000UL
#define RCC_BASE     0x40021000UL

#define GPIOA_BASE   0x40010800UL   // PA0=TIM2_CH1(PWM), PA5=LED placa, PA6=LED Verde, PA7=LED Azul, PA9=TX, PA10=RX
#define GPIOB_BASE   0x40010C00UL   // PB0,1,10,11=cols teclado; PB12-15=filas
#define GPIOC_BASE   0x40011000UL   // PC13=botón B1

#define USART1_BASE  0x40013800UL
#define USART2_BASE  0x40004400UL   // USART2 para la esp6288

#define ADC1_BASE    0x40012400UL  
#define ADC2_BASE    0x40012800UL

/* ─── Punteros a periféricos ─── */
#define FLASH   ((FLASH_TypeDef  *) FLASH_BASE )
#define RCC     ((RCC_TypeDef    *) RCC_BASE   )

#define GPIOA   ((GPIO_TypeDef   *) GPIOA_BASE )
#define GPIOB   ((GPIO_TypeDef   *) GPIOB_BASE )
#define GPIOC   ((GPIO_TypeDef   *) GPIOC_BASE )

#define USART1  ((USART_TypeDef  *) USART1_BASE)
#define USART2  ((USART_TypeDef  *) USART2_BASE)

#define ADC1    ((ADC_TypeDef    *) ADC1_BASE  )
#define ADC2    ((ADC_TypeDef    *) ADC2_BASE  )

/* ─── Parte del NVIC ─── */

#define NVIC_BASE 0xE000E100UL
#define NVIC      ((NVIC_TypeDef *) NVIC_BASE)

#define TIM4_IRQN 30U

/* ─── Prototipos ─── */
void USER_SystemClock_Config(void);
void USER_GPIO_Init(void); 

void USER_USART2_Init(void); // configura USART2 para tX/RX con el ESP8266. 
void USER_ADC1_Init(void);
uint16_t USER_ADC1_Read(void);
void USER_ADC2_Init(void);
uint16_t USER_ADC2_Read(void);

#endif /* MAIN_H_ */