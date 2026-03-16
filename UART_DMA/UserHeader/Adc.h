/*!
    \file    Adc.h
    \brief   the header file of the ISR

    \version 2025-11-09
*/

#ifndef __ADC_H__
#define __ADC_H__


#include "gd32f3x0.h"

void ADC_GPIO_Init(void);

void ADC_Init(void);

void ADC_DMA_Init(void);

uint16_t ADC_Scan(uint16_t*data);


#endif 

