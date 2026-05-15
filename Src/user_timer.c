/**
 * 
 * Aqui va la logica de las funciones declaradas en el .h
 */

#include <stdint.h>
#include "main.h"
#include "user_timer.h"
#include "EngTrModel.h"
#include "rtwtypes.h"
#include "stdio.h"
#include "lcd.h"
#include "user_uart.h"


// de lineas a 12 a 103 son funciones con el TIM2 para el LCD
void USER_TIM2_Delay_40ms(){

    // 1. Reloj TIM2 
    RCC->APB1ENR = RCC->APB1ENR | (0x1UL << 0U);

    // 2. Asegurar que contador esta parado 
    TIM2->CR1 = TIM2->CR1 & ~TIM_CR1_CEN;

    // 3. Prescaler: 64 MHz / 64 = 1 MHz 
    TIM2->PSC = TIMER_PSC;   // 63

    // 4. ARR a 40,000 ticks = 40 ms 
    TIM2->ARR = 399U;   // 10 kHz / 400 = 25 Hz → 40 ms period

    // 5. Limpiar flag UIF */
    TIM2->SR = TIM2->SR & ~TIM_SR_UIF;

    // 6. Generar evento de actualización para cargar PSC y ARR 
    TIM2->EGR = TIM2->EGR |  TIM_EGR_UG;

    // 7. Arrancar el contador */
    TIM2->CR1 = TIM2->CR1 |  TIM_CR1_CEN;

    // 8. Esperar hasta que se desborde (UIF = 1) 
    while (!(TIM2->SR & TIM_SR_UIF));

    // 9. Parar el contador y limpiar flag 
    TIM2->CR1 = TIM2->CR1 & ~TIM_CR1_CEN;
    TIM2->SR  = TIM2->SR & ~TIM_SR_UIF;
}


// Hacemos todas las funciones para el timer4
void USER_TIM_Delay_4_1ms(void) {

    // 1. Reloj TIM2 
    RCC->APB1ENR = RCC->APB1ENR |  (0x1UL << 0U);
    
    // 2. Asegurar que contador esta parado
    TIM2->CR1 = TIM2->CR1 & ~TIM_CR1_CEN;

    TIM2->PSC = TIMER_PSC;   // 63

    // 4. ARR a  4,100 ticks = 4.1 ms */
    TIM2->ARR = 4099;    

    // 5. Limpiar flag UIF
    TIM2->SR = TIM2->SR & ~TIM_SR_UIF;

    // 6. Generar evento de actualización para cargar PSC y ARR
    TIM2->EGR = TIM2->EGR |  TIM_EGR_UG;

    // 7. Arrancar el contador */
    TIM2->CR1 = TIM2->CR1 |  TIM_CR1_CEN;

    // 8. Esperar hasta que se desborde (UIF = 1)
    while (!(TIM2->SR & TIM_SR_UIF));

    // 9. Parar el contador y limpiar flag
    TIM2->CR1 = TIM2->CR1 & ~TIM_CR1_CEN;
    TIM2->SR  = TIM2->SR & ~TIM_SR_UIF;
}

void USER_TIM_Delay_53us(void){

    // seguir los mismos pasos que los anteriores cambiando el ARR

    // 1. Reloj TIM2 */ 
    RCC->APB1ENR = RCC->APB1ENR | (0x1UL << 0U);
    
    // 2. Asegurar que contador esta parado 
    TIM2->CR1 = TIM2->CR1 & ~TIM_CR1_CEN;

    TIM2->PSC = TIMER_PSC;   // 63

    // 4. ARR a  53 ticks = 53 us 
    TIM2->ARR = 53;    

    // 5. Limpiar flag UIF */
    TIM2->SR = TIM2->SR & ~TIM_SR_UIF;

    // 6. Generar evento de actualización para cargar PSC y ARR 
    TIM2->EGR = TIM2->EGR | TIM_EGR_UG;

    // 7. Arrancar el contador */
    TIM2->CR1 = TIM2->CR1 | TIM_CR1_CEN;

    // 8. Esperar hasta que se desborde (UIF = 1) 
    while (!(TIM2->SR & TIM_SR_UIF));

    // 9. Parar el contador y limpiar flag 
    TIM2->CR1 = TIM2->CR1 & ~TIM_CR1_CEN;
    TIM2->SR  = TIM2->SR & ~TIM_SR_UIF;
}

// Hacemos todas las funciones para el timer3

void USER_TIM3_PWM_Init(void){

    // Inicializamos el reloj del timer 3
    //RCC->APB1ENR = RCC->APB1ENR | (0x1UL << 0U);
    RCC->APB1ENR = RCC->APB1ENR | (0x1UL << 1U);  // bit 1 = TIM3

    // Aseguramos que el contador este parado
    TIM3->CR1 = TIM3->CR1 & ~TIM_CR1_CEN;
    
    TIM3->PSC = TIMER_PSC; //64

    TIM3->ARR = 999U;

    // Duties cycles en 0's
    TIM3->CCR1 = 0U; // LED 1
    TIM3->CCR2 = 0U; // LED 2
    TIM3->CCR3 = 0U; // LED 3
    TIM3->CCR4 = 0U; // LED 4

    // Modo PWM en canales 1 y 2

    TIM3->CCMR1 |= TIM_CCMR1_OC1M_PWM1 | TIM_CCMR1_OC1PE;
    TIM3->CCMR1 |= TIM_CCMR1_OC2M_PWM1 | TIM_CCMR1_OC2PE;

    // Modo PWM en canales 3 y 4
    TIM3->CCMR2 |= TIM_CCMR2_OC3M_PWM1 | TIM_CCMR2_OC3PE;
    TIM3->CCMR2 |= TIM_CCMR2_OC4M_PWM1 | TIM_CCMR2_OC4PE;

    // Habilitamos las salidas d todos los canales
    TIM3->CCER = TIM3->CCER | TIM_CCER_CC1E | TIM_CCER_CC2E | TIM_CCER_CC3E | TIM_CCER_CC4E;

    // Auto Reload Pre load
    TIM3->CR1 |= TIM_CR1_ARPE;

    // Cargamos valores
    TIM3->EGR |= TIM_EGR_UG;

    // Arranca
    TIM3->CR1 |= TIM_CR1_CEN;

}

void USER_TIM3_PWM_SetSpeed(real_T vehicleSpeed) {

    // velocidad maxima del modelo es ~100 km/h
    // cada LED se enciende cada 25 km/h
    uint32_t duty = (uint32_t)(vehicleSpeed * 10U);  // escalar a 0-1000
    if (duty > 999U) duty = 999U;

    if (vehicleSpeed >= 75.0) {
        // todos prendidos
        TIM3->CCR1 = duty;
        TIM3->CCR2 = duty;
        TIM3->CCR3 = duty;
        TIM3->CCR4 = duty;
    } else if (vehicleSpeed >= 50.0) {
        TIM3->CCR1 = duty;
        TIM3->CCR2 = duty;
        TIM3->CCR3 = duty;
        TIM3->CCR4 = 0U;
    } else if (vehicleSpeed >= 25.0) {
        TIM3->CCR1 = duty;
        TIM3->CCR2 = duty;
        TIM3->CCR3 = 0U;
        TIM3->CCR4 = 0U;
    } else {
        TIM3->CCR1 = duty;
        TIM3->CCR2 = 0U;
        TIM3->CCR3 = 0U;
        TIM3->CCR4 = 0U;
    }
}

//aqui esta la funcion que necesita el modelo de 40 ms con TIM4

void USER_TIM4_Init(void){

    // 1. Reloj TIM4 — APB1ENR bit 2 para el TIM4 
    RCC->APB1ENR = RCC->APB1ENR | (0x1UL << 2U);

    // 2. Asegurar que contador esta parado 
    TIM4->CR1 = TIM4->CR1 & ~TIM_CR1_CEN;

    TIM4->PSC = TIMER_PSC; // 63

    // 4. ARR: 1MHz / 40000 = 25Hz → 40ms 
    TIM4->ARR = 39999U;

    // 5. Limpiar flag UIF
    TIM4->SR = TIM4->SR & ~TIM_SR_UIF;
    //TIM4->SR = TIM4->SR & ~TIM_SR_UIF;
    
    // 6. Habilitar interrupción por overflow 
    TIM4->DIER = TIM4->DIER | TIM_DIER_UIE;

    // 7. Generar evento de actualización para cargar PSC y ARR 
    TIM4->EGR = TIM4->EGR | TIM_EGR_UG;

    // 8. Arrancar 
    TIM4->CR1 = TIM4->CR1 | TIM_CR1_CEN;

    // 9. Habilitar interrupción TIM4 
    NVIC->ISER[0] = (0x1UL << 30U);

}

void TIM4_IRQHandler(void){
    // Variable estática para contar cuántas veces entra a la interrupción
    static uint8_t uart_counter = 0; 

    if(TIM4 -> SR & TIM_SR_UIF){  
        TIM4-> SR = TIM4-> SR & ~TIM_SR_UIF;

        // --- Lectura de Freno ---
        if(!(GPIOC -> IDR & (0x1UL << 13U))){  // LOW = presionado = frenar
            EngTrModel_U.BrakeTorque = 80.0;
        } else {
            EngTrModel_U.BrakeTorque = 0.0;
        }
    }
    
    // --- Lectura de Acelerador ---
    uint16_t adc = USER_ADC1_Read();
    //EngTrModel_U.Throttle = (double)adc / 4095.0;
    EngTrModel_U.Throttle = 1.5 + ((double)adc / 4095.0) * 98.5;


    // --- Ejecución del Modelo Físico ---
    EngTrModel_step();

    // --- Actualización de Salidas (PWM y LCD) ---
    USER_TIM3_PWM_SetSpeed(EngTrModel_Y.VehicleSpeed);
    
    LCD_Set_Cursor(1, 1);
    LCD_Put_Str("RPM:");
    LCD_Put_Num((int16_t)EngTrModel_Y.EngineSpeed);  

    LCD_Set_Cursor(2, 1);
    LCD_Put_Str("VEL:");
    LCD_Put_Num((int16_t)EngTrModel_Y.VehicleSpeed); 

    LCD_Set_Cursor(2, 9);
    LCD_Put_Str("GEAR:");
    LCD_Put_Num((int16_t)EngTrModel_Y.Gear);

    // --- NUEVO: Transmisión UART hacia la ESP8266 ---
    uart_counter++;
    if (uart_counter >= 25) {  // 25 ciclos * 40ms = 1000ms = 1 segundo
        uart_counter = 0;
        
        char buffer_tx[64];
        // Formatear estrictamente como lo pide tu Arduino: "RPM:1500,VEL:12.3,GEAR:2\n"
        sprintf(buffer_tx, "RPM:%d,VEL:%.1f,GEAR:%d\n",
                (int)EngTrModel_Y.EngineSpeed,
                EngTrModel_Y.VehicleSpeed,
                (int)EngTrModel_Y.Gear);
                
        USER_USART2_SendString(buffer_tx); // Enviar por PA2 a la ESP8266
    }
}










void USER_TIM_Delay_100us(void){
    // 1. Reloj TIM2
    RCC->APB1ENR = RCC->APB1ENR | (0x1UL << 0U);
    // 2. Asegurar que contador esta parado 
    TIM2->CR1 = TIM2->CR1 & ~TIM_CR1_CEN;
    TIM2->PSC = TIMER_PSC;   // 63
    // 4. ARR a 100 ticks = 100 us 
    TIM2->ARR = 100;
    // 5. Limpiar flag UIF
    TIM2->SR = TIM2->SR & ~TIM_SR_UIF;
    // 6. Generar evento de actualización
    TIM2->EGR = TIM2->EGR | TIM_EGR_UG;
    // 7. Arrancar el contador
    TIM2->CR1 = TIM2->CR1 | TIM_CR1_CEN;
    // 8. Esperar desborde
    while (!(TIM2->SR & TIM_SR_UIF));
    // 9. Parar y limpiar
    TIM2->CR1 = TIM2->CR1 & ~TIM_CR1_CEN;
    TIM2->SR  = TIM2->SR & ~TIM_SR_UIF;
}

void USER_TIM_Delay_10us(void){
    // 1. Reloj TIM2
    RCC->APB1ENR = RCC->APB1ENR | (0x1UL << 0U);
    // 2. Asegurar que contador esta parado 
    TIM2->CR1 = TIM2->CR1 & ~TIM_CR1_CEN;
    TIM2->PSC = TIMER_PSC;   // 63
    // 4. ARR a 10 ticks = 10 us 
    TIM2->ARR = 10;
    // 5. Limpiar flag UIF
    TIM2->SR = TIM2->SR & ~TIM_SR_UIF;
    // 6. Generar evento de actualización
    TIM2->EGR = TIM2->EGR | TIM_EGR_UG;
    // 7. Arrancar el contador
    TIM2->CR1 = TIM2->CR1 | TIM_CR1_CEN;
    // 8. Esperar desborde
    while (!(TIM2->SR & TIM_SR_UIF));
    // 9. Parar y limpiar
    TIM2->CR1 = TIM2->CR1 & ~TIM_CR1_CEN;
    TIM2->SR  = TIM2->SR & ~TIM_SR_UIF;
}

void USER_TIM_Delay_1ms(void){
    // 1. Reloj TIM2
    RCC->APB1ENR = RCC->APB1ENR | (0x1UL << 0U);
    // 2. Asegurar que contador esta parado 
    TIM2->CR1 = TIM2->CR1 & ~TIM_CR1_CEN;
    TIM2->PSC = TIMER_PSC;   // 63
    // 4. ARR a 1000 ticks = 1 ms 
    TIM2->ARR = 1000;
    // 5. Limpiar flag UIF
    TIM2->SR = TIM2->SR & ~TIM_SR_UIF;
    // 6. Generar evento de actualización
    TIM2->EGR = TIM2->EGR | TIM_EGR_UG;
    // 7. Arrancar el contador
    TIM2->CR1 = TIM2->CR1 | TIM_CR1_CEN;
    // 8. Esperar desborde
    while (!(TIM2->SR & TIM_SR_UIF));
    // 9. Parar y limpiar
    TIM2->CR1 = TIM2->CR1 & ~TIM_CR1_CEN;
    TIM2->SR  = TIM2->SR & ~TIM_SR_UIF;
}

/* ════════════════════════════════════════════════════════════════════════════
 *  USER_Timer2_SetDuty — cambia duty cycle en tiempo real
 *
 *  CCR1 = duty_percent × 10  (escala: ARR+1 = 1000)
 *   0% → CCR1=0    50% → CCR1=500   100% → CCR1=1000
 * 
 * Borrarlo al final
 * ════════════════════════════════════════════════════════════════════════ */
// void USER_Timer2_SetDuty(uint8_t duty_percent) {
//     if (duty_percent > 100U) duty_percent = 100U;
//     TIM2->CCR1 = (uint32_t)duty_percent * 10U;
// }
