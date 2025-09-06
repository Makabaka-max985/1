
//TIM4定时器不用作PWM、编码器，仅作为系统定时

#include "stm32f4xx.h" 
#include "stm32f4xx_gpio.h"
#include "stm32f4xx_rcc.h"
#include "stm32f4xx_tim.h"
#include "misc.h"

uint16_t num=0;

void Timer_Init(void)
{
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM4,ENABLE);
	TIM_InternalClockConfig(TIM4);//可以不写，定时器上电后默认使用内部时钟
	
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure;
	TIM_TimeBaseInitStructure.TIM_ClockDivision=TIM_CKD_DIV1;//滤波
	TIM_TimeBaseInitStructure.TIM_CounterMode=TIM_CounterMode_Up;//向上计数
	TIM_TimeBaseInitStructure.TIM_Period=57600-1;//ARR自动重装器的值
	TIM_TimeBaseInitStructure.TIM_Prescaler=20000-1;//PSC预分频器的值,定时器频率=时钟源频率/（ARR自动重装器的值+1）/（PSC预分频器的值+1）
	TIM_TimeBaseInitStructure.TIM_RepetitionCounter=0;//重复计数器的值，高级定时器才有，不需要用直接给0
	TIM_TimeBaseInit(TIM4, &TIM_TimeBaseInitStructure);
	
//	TIM_SelectOutputTrigger(TIM4,TIM_TRGOSource_Update);//TRGO触发选择
	
	TIM_ClearFlag(TIM4,TIM_FLAG_Update);//手动清除更新中断标志位，避免刚初始化就进中断。由于初始化后TIM_TimeBaseInit会立刻产生更新事件使预分频值生效
	TIM_ITConfig(TIM4,TIM_IT_Update,ENABLE);//中断使能配置，通向NVIC，中断模式为更新中断
	
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);//中断优先级分组
	
	NVIC_InitTypeDef NVIC_InitStructure;
	NVIC_InitStructure.NVIC_IRQChannel=TIM4_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelCmd=ENABLE;//中断通道使能
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority=1;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority=1;
	NVIC_Init(&NVIC_InitStructure);
	
	TIM_Cmd(TIM4,ENABLE);//开启定时
}



void TIM4_IRQHandler(void)
{
if(TIM_GetITStatus(TIM4,TIM_IT_Update)==SET)
	{
		
	}
	TIM_ClearITPendingBit(TIM4,TIM_IT_Update);

}
