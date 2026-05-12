/**
 * 
 * Aqui va la logica de las funciones declaradas en el .h
 */

#include <stdint.h>
#include "main.h"
#include "user_timer.h"


// de lineas a 12 a 103 son funciones con el TIM2 para el LCD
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

//aqui esta la funcion que necesita el modelo de 40 ms con TIM4

void USER_TIM4_Init(void){

    /* 1. Reloj TIM4 — APB1ENR bit 2 para el TIM4*/
    RCC->APB1ENR |= (0x1UL << 2U);

    /* 2. Asegurar que contador esta parado */
    TIM4->CR1 &= ~TIM_CR1_CEN;

    TIM4->PSC = TIMER_PSC; // 63

    /* 4. ARR: 1MHz / 40000 = 25Hz → 40ms */
    TIM4->ARR = 39999U;

    /* 5. Limpiar flag UIF*/
    TIM4->SR &= ~TIM_SR_UIF;

    /* 6. Habilitar interrupción por overflow */
    TIM4->DIER |= TIM_DIER_UIE;

    /* 6. Generar evento de actualización para cargar PSC y ARR */
    TIM4->EGR |= TIM_EGR_UG;

    /* 8. Arrancar */
    TIM4->CR1 |= TIM_CR1_CEN;
}

/* ════════════════════════════════════════════════════════════════════════════
 *  USER_Timer2_SetDuty — cambia duty cycle en tiempo real
 *
 *  CCR1 = duty_percent × 10  (escala: ARR+1 = 1000)
 *   0% → CCR1=0    50% → CCR1=500   100% → CCR1=1000
 * ════════════════════════════════════════════════════════════════════════ */
// void USER_Timer2_SetDuty(uint8_t duty_percent) {
//     if (duty_percent > 100U) duty_percent = 100U;
//     TIM2->CCR1 = (uint32_t)duty_percent * 10U;
// }
