#include "main.h"
#include "user_ADC.h"

void USER_ADC1_Init(void){
    // activamos el clock del ADC1
    RCC->APB2ENR = RCC->APB2ENR | (0x1UL << 9UL);

    // encendemos el ADC
    ADC1->CR2 = ADC1->CR2 | ADC_CR2_ADON;

    // esperar que el ADC estabilice
    for(volatile int i = 0; i < 10000; i++);

    // en el canal 0 (PA0)
    ADC1->SQR3 = 0U; 
    ADC1->SQR1 = 0U;

    // la conversion tarda 55.5 ciclos de reloj del ADC
    ADC1->SMPR2 = ADC1->SMPR2 | (0x5UL << 0U);

    // conversion por software
    ADC1->CR2 = ADC1->CR2 | ADC_CR2_EXTSEL;
    ADC1->CR2 = ADC1->CR2 | ADC_CR2_EXTTRIG;

    // segundo ADON → arranca calibración
    ADC1->CR2 = ADC1->CR2 | ADC_CR2_ADON; 

    // esperar que calibre
    for(volatile int i = 0; i < 10000; i++);
}

void USER_ADC2_Init(void){
    // activamos el clock del ADC2
    RCC->APB2ENR = RCC->APB2ENR | (0x1UL << 10UL);

    // encendemos el ADC
    ADC2->CR2 = ADC2->CR2 | ADC_CR2_ADON;

    // en el canal 0 (PA0)
    ADC2->SQR3 = 0U; 

    // cuantos canales son en total
    ADC2->SQR1 = 0U;

    // la conversion tarda 55.5 ciclos de reloj del ADC
    ADC2->SMPR2 = ADC2->SMPR2 | (0x5UL << 0U);


    // conversion de analogo a digital
    ADC2->CR2 = ADC2->CR2 | ADC_CR2_EXTSEL;
    ADC2->CR2 = ADC2->CR2 | ADC_CR2_EXTTRIG; // habilita el trigger para que el ADC haga su chamba

    // calibración para lectura de potenciometro
    ADC2->CR2 = ADC2->CR2 | ADC_CR2_ADON; 
}

uint16_t USER_ADC2_Read(void){

    // iniciamos la conversion
    ADC2->CR2 = ADC2->CR2 | ADC_CR2_SWSTART;

    //esperamos a que termine el proceso
    while(!(ADC2->SR & ADC_SR_EOC));

    // resultado
    return (uint16_t)(ADC2->DR);
}

uint16_t USER_ADC1_Read(void){

    // iniciamos la conversion
    ADC1->CR2 = ADC1->CR2 | ADC_CR2_SWSTART;

    //esperamos a que termine el proceso
    while(!(ADC1->SR & ADC_SR_EOC));

    // resultado
    return (uint16_t)(ADC1->DR);
}