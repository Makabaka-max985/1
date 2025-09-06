/*对射式红外管-循迹*/
//PC0 ADC1_IN10 
//PC1 ADC1_IN11
/*光敏电阻*/
//PC3 ADC1_IN3 右
//PC2 ADC1_IN2 左
//使用DMA转运
#include "stm32f4xx.h"
#include "stm32f4xx_gpio.h"
#include "stm32f4xx_rcc.h"
#include "stm32f4xx_tim.h"
#include "stm32f4xx_adc.h"
#include "misc.h"
#include "stm32f4xx_dma.h"
#include "Delay.h"
#include "LED.h"
uint16_t AD_Value[4];
void AD_Init(void)
{
	// 1. 时钟使能
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_ADC1, ENABLE);    
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOC, ENABLE); // 只需要GPIOC
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_TIM8, ENABLE);
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_DMA2, ENABLE); // DMA是AHB1总线的设备
	
 // 配置 TIM8 为 ADC 触发源（TRGO）
    TIM_TimeBaseInitTypeDef TIM_InitStruct;
    TIM_InitStruct.TIM_Prescaler = 8400 - 1;  // 84MHz / 8400 = 10kHz
    TIM_InitStruct.TIM_Period = 200 - 1;      // 10kHz / 200 = 50Hz（ADC采样率）
    TIM_InitStruct.TIM_CounterMode = TIM_CounterMode_Up;
    TIM_InitStruct.TIM_ClockDivision = TIM_CKD_DIV1;
    TIM_TimeBaseInit(TIM8, &TIM_InitStruct);

// 选择 TIM8 的更新事件（Update Event）作为 TRGO
    TIM_SelectOutputTrigger(TIM8, TIM_TRGOSource_Update);
	TIM_Cmd(TIM8, ENABLE);  // 启动 TIM8
	
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode=GPIO_Mode_AN;//ADC专属模式，AIN模式下，GPIO口无效，防止GPIO输入输出对模拟电压造成干扰
	GPIO_InitStructure.GPIO_Pin=GPIO_Pin_0|GPIO_Pin_1|GPIO_Pin_2|GPIO_Pin_3;
	GPIO_InitStructure.GPIO_PuPd=GPIO_PuPd_NOPULL;
	GPIO_InitStructure.GPIO_Speed= GPIO_Speed_100MHz;
	GPIO_Init(GPIOC,&GPIO_InitStructure);
	
	
	 // 5. ADC通道配置 - 只配置4个通道
    ADC_RegularChannelConfig(ADC1, ADC_Channel_10, 1, ADC_SampleTime_480Cycles); // PC0 - ADC1_IN10 (循迹左)
    ADC_RegularChannelConfig(ADC1, ADC_Channel_11, 2, ADC_SampleTime_480Cycles); // PC1 - ADC1_IN11 (循迹右)
    ADC_RegularChannelConfig(ADC1, ADC_Channel_12, 3, ADC_SampleTime_480Cycles); // PC2 - ADC1_IN12 (光敏右)
    ADC_RegularChannelConfig(ADC1, ADC_Channel_13, 4, ADC_SampleTime_480Cycles); // PC3 - ADC1_IN13 (光敏左)
	
	
 // 6. ADC基本配置
    ADC_InitTypeDef ADC_InitStructure;
    ADC_InitStructure.ADC_Resolution = ADC_Resolution_12b;
    ADC_InitStructure.ADC_DataAlign = ADC_DataAlign_Right;
    ADC_InitStructure.ADC_ExternalTrigConv = ADC_ExternalTrigConv_T8_TRGO; // TIM8触发
    ADC_InitStructure.ADC_ExternalTrigConvEdge = ADC_ExternalTrigConvEdge_Rising;
    ADC_InitStructure.ADC_ContinuousConvMode = DISABLE; // 外部触发单次转换
    ADC_InitStructure.ADC_ScanConvMode = ENABLE;        // 扫描模式
    ADC_InitStructure.ADC_NbrOfConversion = 4;          // 4个通道
    ADC_Init(ADC1, &ADC_InitStructure);
    ADC_Cmd(ADC1, ENABLE); // 启用ADC

//	// === 添加ADC校准 ===
//    ADC_ResetCalibration(ADC1);
//    while(ADC_GetResetCalibrationStatus(ADC1));
//    
//    ADC_StartCalibration(ADC1);
//    while(ADC_GetCalibrationStatus(ADC1));
//	//在避障状态下，才使能看门狗
//	ADC_AnalogWatchdogSingleChannelConfig(ADC1,ADC_Channel_6);//避障-PA6 ADC1_IN6 左
//	ADC_AnalogWatchdogSingleChannelConfig(ADC1,ADC_Channel_7);//避障-PA7 ADC1_IN7 右//看门狗配置,用于避障
//	ADC_AnalogWatchdogThresholdsConfig(ADC1,11451,2000);//高低阈值选择,对射红外管AD值低了会狗叫
//	ADC_AnalogWatchdogCmd(ADC1,ADC_AnalogWatchdog_AllRegEnable);//看门狗多通道
//	ADC_ITConfig(ADC1,ADC_IT_AWD,ENABLE);//使能ADC中断输出控制，中断处理看门狗事件
//	
//	
//	NVIC_InitTypeDef NVIC_InitStructure;
//	NVIC_InitStructure.NVIC_IRQChannel=ADC_IRQn;//ADC中断通道
//	NVIC_InitStructure.NVIC_IRQChannelCmd=ENABLE;//中断通道使能
//	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority=2;
//	NVIC_InitStructure.NVIC_IRQChannelSubPriority=2;//注意：看门狗中断的优先级必须最低
//	NVIC_Init(&NVIC_InitStructure);
//	
//	ADC_ClearITPendingBit(ADC1,ADC_IT_AWD);
	
	DMA_InitTypeDef DMA_InitStructure;
    DMA_InitStructure.DMA_Channel = DMA_Channel_0;
    DMA_InitStructure.DMA_PeripheralBaseAddr = (uint32_t)&ADC1->DR;
    DMA_InitStructure.DMA_Memory0BaseAddr = (uint32_t)AD_Value;
    DMA_InitStructure.DMA_DIR = DMA_DIR_PeripheralToMemory;
    DMA_InitStructure.DMA_BufferSize = 4; // 4个通道
    DMA_InitStructure.DMA_PeripheralInc = DMA_PeripheralInc_Disable;
    DMA_InitStructure.DMA_MemoryInc = DMA_MemoryInc_Enable;
    DMA_InitStructure.DMA_PeripheralDataSize = DMA_PeripheralDataSize_HalfWord;
    DMA_InitStructure.DMA_MemoryDataSize = DMA_MemoryDataSize_HalfWord;
    DMA_InitStructure.DMA_Mode = DMA_Mode_Circular; // 循环模式
    DMA_InitStructure.DMA_Priority = DMA_Priority_High;
    DMA_InitStructure.DMA_FIFOMode = DMA_FIFOMode_Disable;
    DMA_InitStructure.DMA_FIFOThreshold = DMA_FIFOThreshold_HalfFull;
    DMA_InitStructure.DMA_MemoryBurst = DMA_MemoryBurst_Single;
    DMA_InitStructure.DMA_PeripheralBurst = DMA_PeripheralBurst_Single;
    DMA_Init(DMA2_Stream0, &DMA_InitStructure); // 使用DMA2 Stream0
	
	ADC_Cmd(ADC1, ENABLE);// 启用ADC
	DMA_Cmd(DMA2_Stream0, ENABLE);	// 启用DMA
	ADC_DMARequestAfterLastTransferCmd(ADC1, ENABLE); //单次转换禁用此功能，F4新增
	ADC_DMACmd(ADC1, ENABLE);
//	ADC_SoftwareStartConv(ADC1);
}
	



