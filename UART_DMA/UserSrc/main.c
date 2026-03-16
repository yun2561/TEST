/*!
    \file    main.c
    \brief   UART_DMA

    \version 2025-11-08, V1.0.0, firmware for GD32F3x0
*/

#include "main.h"

#include <stdio.h>
#include <string.h>



int main(void)
{
    uint16_t adc;
    int flag=0;
    
    
    systick_config();
    
    USART_Init();
    ADC_Init();
    
    while(1)
    {
        char buffer[16];
        float value;
        int len;
        flag=ADC_Scan(&adc);
        value = ((adc)*3.3)/4096;
            // dtostrf参数: 值, 总宽度, 小数位数, 缓冲区
            //dtostrf(adc, 8, 3, buffer);  // 总宽度8，3位小数
             //int len = 0;
             //    
         len = sprintf(buffer, "%.3f\r\n", value);    
            
        if(flag == SET)
        {
            
            
            USART_DMA_Send((uint8_t *)buffer, len);
            
            flag = RESET;
           
            
        ;;
        }
    }
    //return 0;
}

