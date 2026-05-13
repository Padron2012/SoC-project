#include "main.h"
#include "user_ADC.h"

void USER_ADC1_Init(void){
    // activamos el clock del ADC1
    RCC->APB2ENR = RCC->APB2ENR | (0x1UL << 9UL);

    // encendemos el ADC
    ADC1->CR2 = ADC1->CR2 | ADC_CR2_ADON;

    // en el canal 0 (PA0)
    ADC1->SQR3 = 0U; 

    // cuantos canales son en total
    ADC1->SQR1 = 0U;

    // la conversion tarda 55.5 ciclos de reloj del ADC
    ADC1->SMPR2 = ADC1->SMPR2 | (0x5UL << 0U);


    // conversion de analogo a digital
    ADC1->CR2 = ADC1->CR2 | ADC_CR2_EXTSEL;
    ADC1->CR2 = ADC1->CR2 | ADC_CR2_EXTTRIG; // habilita el trigger para que el ADC haga su chamba

    // calibración para lectura de potenciometro
    ADC1->CR2 = ADC1->CR2 | ADC_CR2_ADON; 
}

uint16_t USER_ADC1_Read(void){

    // iniciamos la conversion
    ADC1->CR2 = ADC1->CR2 | ADC_CR2_SWSTART;

    //esperamos a que termine el proceso
    while(!(ADC1->SR & ADC_SR_EOC));

    // resultado
    return (uint16_t)(ADC1->DR);
}
