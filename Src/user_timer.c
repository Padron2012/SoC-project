/**
 ******************************************************************************
 * @file    user_timer.c
 * @author  Equipo 5
 * @board   NUCLEO-F103RB (STM32F103RB)
 ******************************************************************************
 * @brief   Implementación PWM con TIM2_CH1 sobre PA0.
 *
 *  PARTE I : 1 kHz, 25% duty cycle (CCR1 = 250).
 *  PARTE II: USER_Timer2_SetDuty() ajusta el duty en tiempo real.
 *
 *  Verificado:
 *    TIM2 = 64 MHz → PSC=63 → f_cnt=1 MHz → ARR=999 → f_PWM=1 kHz ✓
 *    CCR1=250 → duty=25% ✓
 ******************************************************************************
 */

#include <stdint.h>
#include "main.h"
#include "user_timer.h"

/* ════════════════════════════════════════════════════════════════════════════
 *  USER_Timer2_PWM_Init
 *
 *  Secuencia (RM0008 §15.3.9 — PWM output mode):
 *   1. Habilitar reloj TIM2 (APB1ENR bit 0)
 *   2. PSC = 63
 *   3. ARR = 999
 *   4. ARPE = 1 (auto-reload preload)
 *   5. CCMR1: OC1M=PWM1 (110b), OC1PE=1
 *   6. CCR1 = 250  (25% duty)
 *   7. CCER: CC1E=1 (habilitar salida CH1)
 *   8. EGR: UG=1  (cargar preloads de PSC, ARR, CCR1)
 *   9. CR1: CEN=1  (arrancar contador)
 * ════════════════════════════════════════════════════════════════════════ */
void USER_Timer2_PWM_Init(void) {

    /* 1. Reloj TIM2 */
    RCC->APB1ENR |= (0x1UL << 0U);

    /* 2. Prescaler: 64 MHz / 64 = 1 MHz */
    TIM2->PSC = TIMER_PSC;   // 63

    /* 3. Auto-Reload: 1 MHz / 1000 = 1 kHz */
    TIM2->ARR = TIMER_ARR;   // 999

    /* 4. Auto-Reload Preload Enable */
    TIM2->CR1 |= TIM_CR1_ARPE;

    /* 5. CCMR1: limpiar canal 1, luego PWM1 + preload */
    TIM2->CCMR1 &= ~(0xFFUL << 0U);
    TIM2->CCMR1 |=  TIM_CCMR1_OC1M_PWM1 | TIM_CCMR1_OC1PE;

    /* 6. Duty cycle inicial: 25% */
    TIM2->CCR1 = TIMER_CCR1;   // 250

    /* 7. Habilitar salida canal 1 */
    TIM2->CCER |= TIM_CCER_CC1E;

    /* 8. Evento de actualización — transfiere preloads */
    TIM2->EGR |= (0x1UL << 0U);

    /* 9. Arrancar el contador */
    TIM2->CR1 |= TIM_CR1_CEN;
}

/* ════════════════════════════════════════════════════════════════════════════
 *  USER_Timer2_SetDuty — cambia duty cycle en tiempo real
 *
 *  CCR1 = duty_percent × 10  (escala: ARR+1 = 1000)
 *   0% → CCR1=0    50% → CCR1=500   100% → CCR1=1000
 * ════════════════════════════════════════════════════════════════════════ */
void USER_Timer2_SetDuty(uint8_t duty_percent) {
    if (duty_percent > 100U) duty_percent = 100U;
    TIM2->CCR1 = (uint32_t)duty_percent * 10U;
}