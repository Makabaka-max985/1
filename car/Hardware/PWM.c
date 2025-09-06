//TIM2和TIM3配置为PWM电机输出（适配DRV8833复用引脚）
//左轮：PA2(TIM2_CH3)、PB2(TIM2_CH4)
//右轮：PB0(TIM3_CH3)、PB1(TIM3_CH4)

#include "stm32f4xx.h"
#include "stm32f4xx_gpio.h"
#include "stm32f4xx_rcc.h"
#include "stm32f4xx_tim.h"
#include "misc.h"

void PWM_Init(void)
{
    // 使能TIM2、TIM3时钟（APB1总线）
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2 | RCC_APB1Periph_TIM3, ENABLE);
    // 使能GPIOA（PA2）和GPIOB（PB0、PB1、PB2）时钟
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA | RCC_AHB1Periph_GPIOB, ENABLE);	
	
    // 配置TIM2、TIM3内部时钟
    TIM_InternalClockConfig(TIM2);
    TIM_InternalClockConfig(TIM3);
    
    // 配置PWM引脚为复用功能
    GPIO_InitTypeDef GPIO_InitStructure;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;      // 复用功能（定时器控制）
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz;
    GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;    // 推挽输出
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL;  // 无上下拉
    
    // 左轮引脚：PA2(TIM2_CH3)、PB2(TIM2_CH4)
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_2;
    GPIO_Init(GPIOA, &GPIO_InitStructure);            // PA2初始化
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_2;
    GPIO_Init(GPIOB, &GPIO_InitStructure);            // PB2初始化
    
    // 右轮引脚：PB0(TIM3_CH3)、PB1(TIM3_CH4)
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_1;
    GPIO_Init(GPIOB, &GPIO_InitStructure);            // PB0、PB1初始化
    
    // 引脚复用映射到定时器
    GPIO_PinAFConfig(GPIOA, GPIO_PinSource2, GPIO_AF_TIM2);  // PA2 -> TIM2_CH3
    GPIO_PinAFConfig(GPIOB, GPIO_PinSource2, GPIO_AF_TIM2);  // PB2 -> TIM2_CH4
    GPIO_PinAFConfig(GPIOB, GPIO_PinSource0, GPIO_AF_TIM3);  // PB0 -> TIM3_CH3
    GPIO_PinAFConfig(GPIOB, GPIO_PinSource1, GPIO_AF_TIM3);  // PB1 -> TIM3_CH4
    
    // 配置TIM2时基参数（PWM频率1kHz）
    TIM_TimeBaseInitTypeDef TIM_TimeBaseStructure;
    TIM_TimeBaseStructure.TIM_ClockDivision = TIM_CKD_DIV1;
    TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;
    TIM_TimeBaseStructure.TIM_Period = 100 - 1;        // ARR=99（占空比0~99%）
    TIM_TimeBaseStructure.TIM_Prescaler = 720 - 1;     // PSC=719（72MHz/720=100kHz计数时钟）
    TIM_TimeBaseStructure.TIM_RepetitionCounter = 0;
    TIM_TimeBaseInit(TIM2, &TIM_TimeBaseStructure);
    TIM_TimeBaseInit(TIM3, &TIM_TimeBaseStructure);     // TIM3复用相同配置
	
    
    // 清除更新标志位
    //TIM_ClearFlag(TIM2, TIM_FLAG_Update);    
	//TIM_ITConfig(TIM2,TIM_IT_Update,ENABLE);//中断使能配置，通向NVIC，中断模式为更新中断
	//TIM_ClearFlag(TIM3, TIM_FLAG_Update);
	//TIM_ITConfig(TIM3,TIM_IT_Update,ENABLE);//中断使能配置，通向NVIC，中断模式为更新中断
    
    // 配置TIM2_CH3（左轮AIN1）
    TIM_OCInitTypeDef TIM_OCInitStructure;
    TIM_OCStructInit(&TIM_OCInitStructure);
    TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM1;      // PWM模式1
    TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High; // 高电平有效
    TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;
    TIM_OCInitStructure.TIM_Pulse = 0;                    // 初始占空比0
    // 配置TIM2_CH3（左轮AIN1）
	TIM_OC3Init(TIM2, &TIM_OCInitStructure);    
    // 配置TIM2_CH4（左轮AIN2）
    TIM_OC4Init(TIM2, &TIM_OCInitStructure);	
    // 配置TIM3_CH3（右轮BIN1）
    TIM_OC3Init(TIM3, &TIM_OCInitStructure);	
    // 配置TIM3_CH4（右轮BIN2）
    TIM_OC4Init(TIM3, &TIM_OCInitStructure);

//	TIM_ITConfig(TIM2,TIM_IT_Update,ENABLE);//中断使能配置，通向NVIC，中断模式为更新中断
//	TIM_ITConfig(TIM3,TIM_IT_Update,ENABLE);//中断使能配置，通向NVIC，中断模式为更新中断    	

//	NVIC_InitTypeDef NVIC_InitStructure;
//	NVIC_InitStructure.NVIC_IRQChannel=TIM2_IRQn;
//	NVIC_InitStructure.NVIC_IRQChannelCmd=ENABLE;//中断通道使能
//	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority=1;
//	NVIC_InitStructure.NVIC_IRQChannelSubPriority=1;
//	NVIC_Init(&NVIC_InitStructure); //使能定时器
//	
//	NVIC_InitStructure.NVIC_IRQChannel=TIM3_IRQn;
//	NVIC_InitStructure.NVIC_IRQChannelCmd=ENABLE;//中断通道使能
//	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority=1;
//	NVIC_InitStructure.NVIC_IRQChannelSubPriority=1;
//	NVIC_Init(&NVIC_InitStructure); //使能定时器
    
	TIM_Cmd(TIM2, ENABLE);
    TIM_Cmd(TIM3, ENABLE);
}

// 左轮AIN1设置（TIM2_CH3）
void PWM_SetPWM1(uint8_t pwm)
{
    if(pwm > 99) pwm = 99;
    TIM_SetCompare3(TIM2, pwm);
}

// 右轮BIN1设置（TIM3_CH3）
void PWM_SetPWM2(uint8_t pwm)
{
    if(pwm > 99) pwm = 99;
    TIM_SetCompare3(TIM3, pwm);
}

// 左轮AIN2设置（TIM2_CH4）
void PWM_SetPWM3(uint8_t pwm)
{
    if(pwm > 99) pwm = 99;
    TIM_SetCompare4(TIM2, pwm);
}

// 右轮BIN2设置（TIM3_CH4）
void PWM_SetPWM4(uint8_t pwm)
{
    if(pwm > 99) pwm = 99;
    TIM_SetCompare4(TIM3, pwm);
}
