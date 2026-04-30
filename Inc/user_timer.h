 /**
 ******************************************************************************
 * @file    user_timer.h
 * @author  Equipo 5
 * @board   NUCLEO-F103RB (STM32F103RB)
 ******************************************************************************
 * @brief   Módulo PWM — TIM2_CH1 sobre PA0.
 *
 *  PARTE I  : 1 kHz, 25% duty cycle fijo.
 *  PARTE II : duty cycle variable via USER_Timer2_SetDuty().
 *
 *  Cálculo:
 *    TIM2_CLK = 64 MHz  (APB1=32MHz, divisor≠1 → timer recibe ×2)
 *    PSC = 63  → f_cnt = 64 MHz / 64 = 1 MHz
 *    ARR = 999 → f_PWM = 1 MHz / 1000 = 1 kHz   ✓
 *    CCR1 = 250 → duty = 250/1000 = 25%           ✓
 *
 *  Estructura de registros TIM2 (timer general — RM0008 §15.4):
 *    0x00 CR1  0x04 CR2  0x08 SMCR  0x0C DIER  0x10 SR   0x14 EGR
 *    0x18 CCMR1  0x1C CCMR2  0x20 CCER
 *    0x24 CNT  0x28 PSC  0x2C ARR
 *    0x30 RESERVED  ← sin RCR (solo timers avanzados lo tienen)
 *    0x34 CCR1  ← duty cycle
 ******************************************************************************
 */

#ifndef USER_TIMER_H_
#define USER_TIMER_H_

#include <stdint.h>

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
    volatile uint32_t CCR1;       // 0x34 — duty cycle canal 1
} TIM_TypeDef;

/* ── Dirección base y puntero ── */
#define TIM2_BASE   0x40000000UL
#define TIM2        ((TIM_TypeDef *) TIM2_BASE)

/* ── Bits de control ── */
#define TIM_CR1_CEN           ( 0x1UL << 0U )
#define TIM_CR1_ARPE          ( 0x1UL << 7U )
#define TIM_SR_UIF            ( 0x1UL << 0U )
#define TIM_DIER_UIE          ( 0x1UL << 0U )
#define TIM_CCER_CC1E         ( 0x1UL << 0U )
#define TIM_CCMR1_OC1M_PWM1   ( 0x6UL << 4U )   // OC1M = 110b
#define TIM_CCMR1_OC1PE       ( 0x1UL << 3U )   // preload CCR1

/* ── Parámetros de la señal PWM ── 
#define TIMER_PSC    63U    // 64 MHz / 64 = 1 MHz tick
#define TIMER_ARR   999U    // 1 MHz / 1000 = 1 kHz
#define TIMER_CCR1  250U    // 250/1000 = 25% duty cycle inicial

*/

/* ── Generar una interrupción cada 40 ms ── */

#define TIMER_PSC    6399U   // 64 MHz / 6400 = 10 kHz tick
#define TIMER_ARR    399U    // 10 kHz / 400 = 25 Hz → 40 ms period


/* ── Prototipos ── */
void USER_Timer2_PWM_Init(void);
void USER_Timer2_SetDuty(uint8_t duty_percent);

#endif /* USER_TIMER_H_ */