/*!
    \file    Uart.h
    \brief   the header file of the ISR

    \version 2025-11-09
*/

#ifndef __UART_H__
#define __UART_H__

#include "gd32f3x0.h"

void USART_GPIO_Init(void);

void USART_DMA_Init(void);

void USART_Init(void);

uint8_t USART_DMA_Send(uint8_t *data,uint16_t len);
uint16_t USART_Read_Rx_Data(uint8_t *buffer,uint16_t max_len);
uint32_t USART_Rx_Fifo_Read(uint8_t *rData);
uint16_t USART_Get_RX_Data_Count(void);
uint8_t USART_Is_TX_Busy(void);

void USART_Process(void);
#endif
