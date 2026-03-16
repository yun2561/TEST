/*!
    \file    Adc.c
    \brief   the header file of the ISR

    \version 2025-11-09
*/

#include "Adc.h"
#include <string.h>

#include <stdlib.h>
#include <stdio.h> 

#define ADC_HW_MIN_VAL		(0)
#define ADC_HW_MAX_VAL		(4095 - 10 + 1)

#define ADC_TRIGGER_VAL		(8)	// 判断ADC发生改变的触发容差
#define ADC_MIN_VAL			(0)
#define ADC_MAX_VAL			(ADC_HW_MAX_VAL - ADC_HW_MIN_VAL)

#define adc0_gpio_rcu RCU_GPIOC
#define adc0_gpio GPIOC
#define adc0_pin GPIO_PIN_1

#define adc_dma_ch DMA_CH0

#define ADC_SAMPLE_COUNT 10
__align(4) uint16_t adc_value[ADC_SAMPLE_COUNT];

#define ADC0_DR	(uint32)&ADC_RDATA;	
#define ADC_CHANNEL ADC_CHANNEL_11

//volatile uint16_t new_adc_value;
//volatile uint16_t old_adc_value;

uint16_t new_adc_value;
uint16_t old_adc_value;
float adc0_value;


/******************************************************************************
* Prototype     :  void ADC_GPIO_Init(void);
* Description   :  
* Calls         :  
* Input param   :  
* Return        :  
* See also 	    :  
*******************************************************************************/
void ADC_GPIO_Init(void)
{
    rcu_periph_clock_enable(adc0_gpio_rcu);
    
    gpio_af_set(adc0_gpio,GPIO_AF_1,adc0_pin);
    
    gpio_mode_set(adc0_gpio,GPIO_MODE_ANALOG,GPIO_PUPD_NONE,adc0_pin);
    
    
    gpio_output_options_set(adc0_gpio,GPIO_OTYPE_PP,GPIO_OSPEED_50MHZ,adc0_pin);
        
}


void ADC_Init(void)
{
    ADC_GPIO_Init();
    
    rcu_periph_clock_enable(RCU_ADC);
    
    rcu_adc_clock_config(RCU_ADCCK_APB2_DIV6);
    
    adc_deinit();
    
    adc_data_alignment_config(ADC_DATAALIGN_RIGHT);
    
    adc_special_function_config(ADC_SCAN_MODE,ENABLE);
    
    adc_special_function_config(ADC_CONTINUOUS_MODE,DISABLE); 
    
    adc_channel_length_config(ADC_REGULAR_CHANNEL,1);
    
    

    

    
    //adc_special_function_config(ADC_INSERTED_CHANNEL_AUTO,DISABLE);
    
    adc_resolution_config(ADC_RESOLUTION_12B);
    
    //adc_external_trigger_config(ADC_REGULAR_CHANNEL, ENABLE);					// 规则组触发使能
	
    //adc_external_trigger_source_config(ADC_REGULAR_CHANNEL, ADC_EXTTRIG_REGULAR_NONE);
    
    adc_regular_channel_config(0,ADC_CHANNEL,ADC_SAMPLETIME_239POINT5);
    
    //adc_oversample_mode_config(ADC_OVERSAMPLING_ALL_CONVERT, ADC_OVERSAMPLING_SHIFT_5B,
    //                           ADC_OVERSAMPLING_RATIO_MUL32);
    //adc_oversample_mode_enable();
    
    adc_external_trigger_config(ADC_REGULAR_CHANNEL,ENABLE);
    
    adc_external_trigger_source_config(ADC_REGULAR_CHANNEL,ADC_EXTTRIG_REGULAR_NONE);
    
    //adc_tempsensor_vrefint_enable();
    
    adc_enable();
    
    //adc_special_function_config(ADC_SCAN_MODE, ENABLE);
    //adc_special_function_config(ADC_CONTINUOUS_MODE,ENABLE);
    
    //adc_software_trigger_enable(ADC_REGULAR_CHANNEL);
    
    adc_calibration_enable();
    //adc_dma_mode_enable();
    
    adc_interrupt_enable(ADC_INT_EOC);
    
    nvic_irq_enable(ADC_CMP_IRQn,0,0);
    
    adc_software_trigger_enable(ADC_REGULAR_CHANNEL);
    

}
/******************************************************************************
* Prototype     :  void ADC_DMA_Init(void);
* Description   :  
* Calls         :  
* Input param   :  
* Return        :  
* See also 	    :  
*******************************************************************************/
void ADC_DMA_Init(void)
{
    dma_parameter_struct dma_init_struct;
    
    rcu_periph_clock_enable(RCU_DMA);
    
    dma_deinit(adc_dma_ch);
    
    dma_init_struct.direction = DMA_PERIPHERAL_TO_MEMORY;
    dma_init_struct.memory_addr = (uint32_t)adc_value;;
    dma_init_struct.memory_inc = DMA_MEMORY_INCREASE_ENABLE;
    dma_init_struct.memory_width = DMA_MEMORY_WIDTH_16BIT;
    dma_init_struct.number = ADC_SAMPLE_COUNT;
    
    dma_init_struct.periph_addr = (uint32_t)&ADC_RDATA;
    dma_init_struct.periph_inc = DMA_PERIPH_INCREASE_DISABLE;
    dma_init_struct.periph_width = DMA_PERIPHERAL_WIDTH_16BIT;
    dma_init_struct.priority = DMA_PRIORITY_ULTRA_HIGH;
    
    dma_init(adc_dma_ch,&dma_init_struct);
    dma_circulation_disable(adc_dma_ch);
    
    dma_memory_to_memory_disable(adc_dma_ch);
    
    
    
    
}
    
/******************************************************************************
* Prototype     :  void ADC_CMP_IRQHandler(void);
* Description   :  
* Calls         :  
* Input param   :  
* Return        :                                     
* See also 	    :  
*******************************************************************************/
void ADC_CMP_IRQHandler(void)
{
    //读取注入通道转换结束中断标志
    if(RESET != adc_interrupt_flag_get(ADC_INT_FLAG_EOC))
    {
        //清除注入通道转换结束中断标志
        adc_interrupt_flag_clear(ADC_INT_FLAG_EOC);
        
        new_adc_value = adc_regular_data_read();
        
        adc_software_trigger_enable(ADC_REGULAR_CHANNEL);
    }

}

/******************************************************************************
* Prototype     :  void AdcEventProc(void);
* Description   :  
* Calls         :  
* Input param   :  
* Return        :                                     
* See also 	    :  
*******************************************************************************/
/*void AdcEventProc(void)
{
    

}*/

/******************************************************************************
* Prototype     :  void ADC_Scan(void);
* Description   :  
* Calls         :  
* Input param   :  
* Return        :                                     
* See also 	    :  
*******************************************************************************/
uint16_t ADC_Scan(uint16_t*data)
{
    
    if(data == NULL) 
    {
        return FALSE;  // 安全检查
    }
    

    
    // 赋值
    *data = new_adc_value;
    

    if (abs(new_adc_value-old_adc_value)>10) 
    {
        //adc0_value = ((new_adc_value)*3.3)/4096;  // 更新旧值
        
        old_adc_value = new_adc_value;
        
        return SET;
    }
    else return RESET;
        
}

