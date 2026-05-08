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


void USER_TIM2_Delay_40ms(){

    /* 1. Reloj TIM2 */
    RCC->APB1ENR |= (0x1UL << 0U);

    /* 2. Asegurar que contador esta parado */
    TIM2->CR1 &= ~TIM_CR1_CEN;

    /* 3. Prescaler: 64 MHz / 64 = 1 MHz */
    TIM2->PSC = TIMER_PSC;   // 63

    /* 4. ARR a 40,000 ticks = 40 ms */
    TIM2->ARR = 399U;   // 10 kHz / 400 = 25 Hz → 40 ms period

    /* 5. Limpiar flag UIF */
    TIM2->SR &= ~TIM_SR_UIF;

    /* 6. Generar evento de actualización para cargar PSC y ARR */
    TIM2->EGR |= TIM_EGR_UG;

    /* 7. Arrancar el contador */
    TIM2->CR1 |= TIM_CR1_CEN;

    /* 8. Esperar hasta que se desborde (UIF = 1) */
    while (!(TIM2->SR & TIM_SR_UIF));

    /* 9. Parar el contador y limpiar flag */
    TIM2->CR1 &= ~TIM_CR1_CEN;
    TIM2->SR  &= ~TIM_SR_UIF;
}

void USER_TIM_Delay_4_1ms(void) {

    /* 1. Reloj TIM2 */ 
    RCC->APB1ENR |= (0x1UL << 0U);
    
    /* 2. Asegurar que contador esta parado */
    TIM2->CR1 &= ~TIM_CR1_CEN;

    TIM2->PSC = TIMER_PSC;   // 63

    /* 4. ARR a  4,100 ticks = 4.1 ms */
    TIM2->ARR = 4099;    

    /* 5. Limpiar flag UIF */
    TIM2->SR &= ~TIM_SR_UIF;

    /* 6. Generar evento de actualización para cargar PSC y ARR */
    TIM2->EGR |= TIM_EGR_UG;

    /* 7. Arrancar el contador */
    TIM2->CR1 |= TIM_CR1_CEN;

    /* 8. Esperar hasta que se desborde (UIF = 1) */
    while (!(TIM2->SR & TIM_SR_UIF));

    /* 9. Parar el contador y limpiar flag */
    TIM2->CR1 &= ~TIM_CR1_CEN;
    TIM2->SR  &= ~TIM_SR_UIF;
}

void USER_TIM_Delay_53us(void){

    /*seguir los mismos pasos que los anteriores cambiando el ARR*/

    /* 1. Reloj TIM2 */ 
    RCC->APB1ENR |= (0x1UL << 0U);
    
    /* 2. Asegurar que contador esta parado */
    TIM2->CR1 &= ~TIM_CR1_CEN;

    TIM2->PSC = TIMER_PSC;   // 63

    /* 4. ARR a  53 ticks = 53 us */
    TIM2->ARR = 53;    

    /* 5. Limpiar flag UIF */
    TIM2->SR &= ~TIM_SR_UIF;

    /* 6. Generar evento de actualización para cargar PSC y ARR */
    TIM2->EGR |= TIM_EGR_UG;

    /* 7. Arrancar el contador */
    TIM2->CR1 |= TIM_CR1_CEN;

    /* 8. Esperar hasta que se desborde (UIF = 1) */
    while (!(TIM2->SR & TIM_SR_UIF));

    /* 9. Parar el contador y limpiar flag */
    TIM2->CR1 &= ~TIM_CR1_CEN;
    TIM2->SR  &= ~TIM_SR_UIF;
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
