 /**
   Este programa se usa para declarar todo las variables
   y funciones sobre los timers, para generar señales
 */

#ifndef USER_TIMER_H_
#define USER_TIMER_H_

#include <stdint.h>
#include "rtwtypes.h"

/* ─── Estructura de registros TIM2 (general, sin RCR ni BDTR) ─────────── */
typedef struct {
    volatile uint32_t CR1;
    volatile uint32_t CR2;
    volatile uint32_t SMCR;
    volatile uint32_t DIER;
    volatile uint32_t SR;
    volatile uint32_t EGR;
    volatile uint32_t CCMR1;
    volatile uint32_t CCMR2;
    volatile uint32_t CCER;
    volatile uint32_t CNT;
    volatile uint32_t PSC;
    volatile uint32_t ARR;
    volatile uint32_t RESERVED;   // 0x30 — padding (no existe en TIM2)
    volatile uint32_t CCR1;       // 0x34 — duty cycle canal 14
    volatile uint32_t CCR2;       
    volatile uint32_t CCR3;
    volatile uint32_t CCR4;
} TIM_TypeDef;

/* ── Dirección base y puntero ── */
#define TIM2_BASE   0x40000000UL // sirve para lo de las funciones de delay del LCD
#define TIM3_BASE   0x40000400UL // sirve para el ADC y PWM
#define TIM4_BASE   0x40000800UL // sirve para el timer dedicado de 40 ms del modelo

#define TIM2         ((TIM_TypeDef *) TIM2_BASE)
#define TIM3         ((TIM_TypeDef *) TIM3_BASE)
#define TIM4         ((TIM_TypeDef *) TIM4_BASE)


/* ── Bits de control ── */

// TIM Control Registers
#define TIM_CR1_CEN           ( 0x1UL << 0U )
#define TIM_CR1_ARPE          ( 0x1UL << 7U )

// Status Register, una vez que la alarma sonó, se vuelve a limpiar y empieza de nuevo
#define TIM_SR_UIF            ( 0x1UL << 0U )

// DIER, es el que activa la alarma una vez que llego al overflow
#define TIM_DIER_UIE          ( 0x1UL << 0U )

// EGR carga los valores al PSR y ARR desde el primer ciclo 
#define TIM_EGR_UG            ( 0x1UL << 0U )   // update generation

// TIM CCER habilitamos salida por canal
#define TIM_CCER_CC1E         ( 0x1UL << 0U  )
#define TIM_CCER_CC2E         ( 0x1UL << 4U  )
#define TIM_CCER_CC3E         ( 0x1UL << 8U  )
#define TIM_CCER_CC4E         ( 0x1UL << 12U )

// TIM CCMR1 — modo y preload CH1
#define TIM_CCMR1_OC1M_PWM1   ( 0x6UL << 4U )   // OC1M = 110b
#define TIM_CCMR1_OC1PE       ( 0x1UL << 3U )   // preload CCR1

// TIM CCMR1 — modo y preload CH2
#define TIM_CCMR1_OC2M_PWM1   ( 0x6UL << 12U )   // OC1M = 110b
#define TIM_CCMR1_OC2PE       ( 0x1UL << 11U )   // preload CCR1

// TIM CCMR1 — modo y preload CH3
#define TIM_CCMR2_OC3M_PWM1   ( 0x6UL << 4U )   // OC1M = 110b
#define TIM_CCMR2_OC3PE       ( 0x1UL << 3U )   // preload CCR1

// TIM CCMR1 — modo y preload CH4
#define TIM_CCMR2_OC4M_PWM1   ( 0x6UL << 12U )   // OC1M = 110b
#define TIM_CCMR2_OC4PE       ( 0x1UL << 11U )   // preload CCR1


#define TIMER_PSC    63U    // 64 MHz / 64 = 1 MHz tick


// para los timers del lcd
void USER_TIM2_Delay_40ms(void);
void USER_TIM_Delay_4_1ms(void);
void USER_TIM_Delay_53us(void);
void USER_TIM_Delay_100us(void);
void USER_TIM_Delay_10us(void);
void USER_TIM_Delay_1ms(void);

// para el timer del modelo
void USER_TIM4_Init(void);

// TIM3 para el PWM de los LEDs
void USER_TIM3_PWM_Init(void);
void USER_TIM3_PWM_SetSpeed(real_T vehicleSpeed);



#endif /* USER_TIMER_H_ */