/*!
    \file    Uart.c
    \brief   the header file of the ISR

    \version 2025-11-09
*/



#include "Uart.h"
#include <string.h>

#define uart_baud 115200
#define uart_gpio_rcu RCU_GPIOA
#define uart_com0_gpio GPIOA
#define uart_com0_gpio_tx_pin GPIO_PIN_9
#define uart_com0_gpio_rx_pin GPIO_PIN_10

#define uart_com0 USART0
#define uart_dma_tx_ch DMA_CH1
#define uart_dma_tx_ch_IRQn DMA_Channel0_IRQn


#define USART0_TX_FIFO_SIZE		(64)
#define USART0_RX_FIFO_SIZE		(128)
uint8_t Uart0TxFifo[USART0_TX_FIFO_SIZE] = {0};
uint8_t Uart0RxFifo[USART0_RX_FIFO_SIZE] = {0};
//#define USART0_DR	((USART0) + 0x28)
//#define USART0_DATA_REG (*(volatile uint32_t *)(USART0_BASE + 0x28))
//#define USART0_DATA (*(volatile uint32_t *)(0x40013828))
#define USART0_DR	((uint32_t)&USART_TDATA(USART0))


volatile uint16_t Uart0_Rx_Write_Index = 0;
volatile uint16_t Uart0_Rx_Read_Index = 0;

static uint16_t s_flagfst =0;

/******************************************************************************
* Prototype     :  void USART_DMA_Init(void);
* Description   :  
* Calls         :  
* Input param   :  
* Return        :  
* See also 	    :  
*******************************************************************************/
void USART_GPIO_Init(void)
{
    rcu_periph_clock_enable(uart_gpio_rcu);
    
    gpio_af_set(uart_com0_gpio,GPIO_AF_1,uart_com0_gpio_tx_pin);
    gpio_mode_set(uart_com0_gpio,GPIO_MODE_AF,GPIO_PUPD_PULLUP,uart_com0_gpio_tx_pin);
    gpio_output_options_set(uart_com0_gpio,GPIO_OTYPE_PP,GPIO_OSPEED_50MHZ,uart_com0_gpio_tx_pin);
    
    gpio_af_set(uart_com0_gpio,GPIO_AF_1,uart_com0_gpio_rx_pin);
    gpio_mode_set(uart_com0_gpio,GPIO_MODE_AF,GPIO_PUPD_PULLUP,uart_com0_gpio_rx_pin);
    gpio_output_options_set(uart_com0_gpio,GPIO_OTYPE_PP,GPIO_OSPEED_50MHZ,uart_com0_gpio_rx_pin);
    
    
    
}



/******************************************************************************
* Prototype     :  void USART_Init(void);
* Description   :  
* Calls         :  
* Input param   :  
* Return        :  
* See also 	    :  
*******************************************************************************/
void USART_Init(void)
{
    USART_GPIO_Init();
    
    rcu_periph_clock_enable(RCU_USART0);
    
    usart_baudrate_set(uart_com0,uart_baud);
    
    usart_parity_config(uart_com0,USART_PM_NONE);
    
    usart_word_length_set(uart_com0,USART_WL_8BIT);
    
    usart_stop_bit_set(uart_com0,USART_STB_1BIT);
    
    usart_transmit_config(uart_com0,USART_TRANSMIT_ENABLE);
    
    usart_receive_config(uart_com0,USART_RECEIVE_ENABLE);
    
    usart_interrupt_enable(uart_com0,USART_INT_RBNE);
    
    
    nvic_priority_group_set(NVIC_PRIGROUP_PRE2_SUB2);
    
    nvic_irq_enable(USART0_IRQn,2,1);
    
    usart_enable(uart_com0);
    
    USART_DMA_Init();

}





/******************************************************************************
* Prototype     :  void USART_DMA_Init(void);
* Description   :  
* Calls         :  
* Input param   :  
* Return        :  
* See also 	    :  
*******************************************************************************/
void USART_DMA_Init(void)
{
    dma_parameter_struct dma_init_struct;
    
    //USART_GPIO_Init();
    
    rcu_periph_clock_enable(RCU_DMA);
    
    dma_deinit(uart_dma_tx_ch);
    
    dma_init_struct.direction = DMA_MEMORY_TO_PERIPHERAL;
    dma_init_struct.memory_addr = (uint32_t)Uart0TxFifo;
    dma_init_struct.memory_inc = DMA_MEMORY_INCREASE_ENABLE;
    dma_init_struct.memory_width = DMA_MEMORY_WIDTH_8BIT;
    dma_init_struct.number = 0;
    
    
    dma_init_struct.periph_addr = (uint32_t)USART0_DR;
    
    dma_init_struct.periph_inc = DMA_PERIPH_INCREASE_DISABLE;
    dma_init_struct.periph_width = DMA_PERIPHERAL_WIDTH_8BIT;
    dma_init_struct.priority = DMA_PRIORITY_ULTRA_HIGH;
    
    dma_init(uart_dma_tx_ch,&dma_init_struct);
    dma_circulation_disable(uart_dma_tx_ch);
    
    dma_memory_to_memory_disable(uart_dma_tx_ch);
    
    usart_dma_transmit_config(uart_com0,USART_TRANSMIT_DMA_ENABLE);
}




/******************************************************************************
* Prototype     :  uint8_t USART_DMA_Send(uint8_t *data,uint16_t len)
* Description   :  
* Calls         :  
* Input param   :  
* Return        :  
* See also 	    :  
*******************************************************************************/
uint8_t USART_DMA_Send(uint8_t *data,uint16_t len)
{
    //uint16_t i=0;
    
    if((s_flagfst !=0) && USART_Is_TX_Busy())
    {
        return 0;
    }
    
    dma_channel_disable(uart_dma_tx_ch);
    

    
    memcpy(Uart0TxFifo,data,len);
    
    dma_memory_address_config(uart_dma_tx_ch,(uint32_t)Uart0TxFifo);
    dma_transfer_number_config(uart_dma_tx_ch,len);
    
    //dma_flag_clear(uart_dma_tx_ch,DMA_FLAG_FTF);
    
    dma_channel_enable(uart_dma_tx_ch);
    
    usart_dma_transmit_config(uart_com0,USART_TRANSMIT_DMA_ENABLE);
    
    return 1;

}





/******************************************************************************
* Prototype     :  void USART_DMA_Send(void);
* Description   :  
* Calls         :  
* Input param   :  
* Return        :  
* See also 	    :  
*******************************************************************************/
void USART0_IRQHandler(void)
{
    if(usart_interrupt_flag_get(USART0,USART_INT_FLAG_RBNE) != RESET)
    {
        uint8_t received_data = (uint8_t)usart_data_receive(USART0); 
        
        if(((Uart0_Rx_Write_Index + 1) % USART0_RX_FIFO_SIZE) != Uart0_Rx_Read_Index)
        {
            Uart0RxFifo[Uart0_Rx_Write_Index] = received_data;
            Uart0_Rx_Write_Index = (Uart0_Rx_Write_Index + 1)% USART0_RX_FIFO_SIZE;
        }
    
    }
    // 溢出错误处理
                                        
    if(usart_interrupt_flag_get(USART0, USART_INT_FLAG_ERR_ORERR) != RESET) {
        // 读取数据寄存器以清除错误标志
        uint8_t temp = usart_data_receive(USART0);
        (void)temp; // 避免编译器警告
    }    
}





/******************************************************************************
* Prototype     :  void USART_Read_Rx_Data(void);
* Description   :  
* Calls         :  
* Input param   :  
* Return        :  
* See also 	    :  
*******************************************************************************/
uint16_t USART_Read_Rx_Data(uint8_t *buffer,uint16_t max_len)
{
    uint16_t bytes_read = 0;
    
    while ((Uart0_Rx_Read_Index != Uart0_Rx_Write_Index) && (bytes_read < max_len))
    {
        buffer[bytes_read++] = Uart0RxFifo[Uart0_Rx_Read_Index];
        Uart0_Rx_Read_Index = (Uart0_Rx_Read_Index + 1) % USART0_RX_FIFO_SIZE;
    }
    return bytes_read;
}





/******************************************************************************
* Prototype     :  void USART_Rx_Fifo_Read(void);
* Description   :  
* Calls         :  
* Input param   :  1 - success, 0 - fail (no data)
* Return        :  
* See also 	    :  
*******************************************************************************/
uint32_t USART_Rx_Fifo_Read(uint8_t *rData)
{
    if(Uart0_Rx_Write_Index == Uart0_Rx_Read_Index)
    {
        return 0;
    }
    else
    {
        *rData = Uart0RxFifo[Uart0_Rx_Read_Index];
        Uart0_Rx_Read_Index = (Uart0_Rx_Read_Index + 1) % USART0_RX_FIFO_SIZE;
        
        return 1;
    }
        
}    




/******************************************************************************
* Prototype     :  uint16_t USART_Get_RX_Data_Count(void);
* Description   :  
* Calls         :  
* Input param   :  
* Return        :  
* See also 	    :  
*******************************************************************************/
uint16_t USART_Get_RX_Data_Count(void)
{
    if(Uart0_Rx_Write_Index >= Uart0_Rx_Read_Index) {
        return Uart0_Rx_Write_Index - Uart0_Rx_Read_Index;
    } else {
        return USART0_RX_FIFO_SIZE - Uart0_Rx_Read_Index + Uart0_Rx_Write_Index;
    }
}





/******************************************************************************
* Prototype     :  uint8_t USART_Is_TX_Busy(void);
* Description   :  
* Calls         :  
* Input param   :  
* Return        :  
* See also 	    :  
*******************************************************************************/
uint8_t USART_Is_TX_Busy(void)
{
    if(dma_flag_get(uart_dma_tx_ch, DMA_FLAG_FTF) == RESET) {
        return 1; // 传输未完成，DMA繁忙
    }
    return 0; // 传输完成，DMA空闲
}



/******************************************************************************
* Prototype     :  void USART_Process(void);
* Description   :  
* Calls         :  
* Input param   :  
* Return        :  
* See also 	    :  
*******************************************************************************/
void USART_Process(void)
{
    //uint8_t data;
    uint8_t buffer[64];
    uint16_t data_count;
    
    // 方法1：逐个字节处理
    /*while(USART_Rx_Fifo_Read(&data)) {
        // 处理每个接收到的字节
        // 例如：回声测试
        USART_DMA_Send(&data, 1);
    }*/
    
    // 方法2：批量处理
    data_count = USART_Get_RX_Data_Count();
    if(data_count > 0) {
        uint16_t read_count = USART_Read_Rx_Data(buffer, sizeof(buffer));
        if(read_count > 0) {
            // 处理接收到的数据
            // 例如：
            USART_DMA_Send(buffer, read_count);
        }
    }
    
}   


