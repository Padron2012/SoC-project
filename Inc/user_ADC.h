/**
 * Este programa es todo lo q tenga q ver del ADC 
 * desde strcuts funciones defines etc...
 */

#ifndef user_ADC_H
#define user_ADC_H

#include <stdint.h>

/* ── Bits de control ── */
#define ADC_CR2_ADON      ( 0x1UL <<  0U )  // encender ADC
#define ADC_CR2_SWSTART   ( 0x1UL << 22U )  // iniciar conversión por software
#define ADC_CR2_EXTSEL    ( 0x7UL << 17U )  // fuente trigger externo
#define ADC_CR2_EXTTRIG   ( 0x1UL << 20U )  // habilitar trigger externo
#define ADC_SR_EOC        ( 0x1UL <<  1U )  // End Of Conversion — conversión lista
#define ADC_CR1_SCAN      ( 0x1UL <<  8U )  // modo scan (no lo usamos)

// funciones del ADC
void     USER_ADC1_Init(void);
uint16_t USER_ADC1_Read(void);

#endif