/**
 ******************************************************************************
 * @file    main.h
 * @author  Equipo 5
 * @board   NUCLEO-F103RB (STM32F103RB)
 ******************************************************************************
 * @brief   Definición de estructuras y punteros a periféricos del STM32F103RB.
 *          Actividad M2.8 — PWM con STM32
 *
 *          Periféricos cubiertos: FLASH, RCC, GPIO, USART
 ******************************************************************************
 */

#ifndef MAIN_H_
#define MAIN_H_

#include <stdint.h>

/* ─── FLASH ─────────────────────────────────────────────────────────────── */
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

/* ─── RCC ────────────────────────────────────────────────────────────────── */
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

/* ─── GPIO ───────────────────────────────────────────────────────────────── */
typedef struct {
    volatile uint32_t CRL;   // configuración pines 0-7
    volatile uint32_t CRH;   // configuración pines 8-15
    volatile uint32_t IDR;   // entrada
    volatile uint32_t ODR;   // salida
    volatile uint32_t BSRR;  // set/reset atómico
    volatile uint32_t BRR;   // reset
    volatile uint32_t LCKR;  // lock
} GPIO_TypeDef;

/* ─── USART ──────────────────────────────────────────────────────────────── */
typedef struct {
    volatile uint32_t SR;
    volatile uint32_t DR;
    volatile uint32_t BRR;
    volatile uint32_t CR1;
    volatile uint32_t CR2;
    volatile uint32_t CR3;
    volatile uint32_t GTPR;
} USART_TypeDef;

/* ─── Direcciones base (RM0008, mapa de memoria) ────────────────────────── */
#define FLASH_BASE   0x40022000UL
#define RCC_BASE     0x40021000UL
#define GPIOA_BASE   0x40010800UL   // PA0=TIM2_CH1(PWM), PA5=LED placa,
                                     // PA6=LED Verde, PA7=LED Azul,
                                     // PA9=TX, PA10=RX
#define GPIOB_BASE   0x40010C00UL   // PB0,1,10,11=cols teclado; PB12-15=filas
#define GPIOC_BASE   0x40011000UL   // PC13=botón B1
#define USART1_BASE  0x40013800UL

/* ─── Punteros a periféricos ─────────────────────────────────────────────── */
#define FLASH   ((FLASH_TypeDef  *) FLASH_BASE )
#define RCC     ((RCC_TypeDef    *) RCC_BASE   )
#define GPIOA   ((GPIO_TypeDef   *) GPIOA_BASE )
#define GPIOB   ((GPIO_TypeDef   *) GPIOB_BASE )
#define GPIOC   ((GPIO_TypeDef   *) GPIOC_BASE )
#define USART1  ((USART_TypeDef  *) USART1_BASE)

/* ─── Prototipos ─────────────────────────────────────────────────────────── */
void USER_SystemClock_Config(void);
void USER_GPIO_Init(void);

#endif /* MAIN_H_ */