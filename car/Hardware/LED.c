//用于控制f446核心板的两颗LED和RGB LED
//LED1 PC13
//LED2 PC14
//LED_R PB4
//LED_G PB5
//LED_B PB3
#include "stm32f4xx.h"
#include "stm32f4xx_gpio.h"
#include "stm32f4xx_rcc.h"


void LED_Init(void)
{
	// 使能GPIOC时钟
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOC, ENABLE);		
	// 使能GPIOB时钟
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOB, ENABLE);		
	
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL;
	
	// 配置PC13和PC14
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_13 | GPIO_Pin_14;
	GPIO_Init(GPIOC, &GPIO_InitStructure);						
	
	// 配置PB3、PB4和PB5
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_3 | GPIO_Pin_4 | GPIO_Pin_5;
	GPIO_Init(GPIOB, &GPIO_InitStructure);						
	
	// 初始时关闭所有LED
	GPIO_SetBits(GPIOC, GPIO_Pin_13 | GPIO_Pin_14);				
	GPIO_SetBits(GPIOB, GPIO_Pin_3 | GPIO_Pin_4 | GPIO_Pin_5);		
}


void LED1_ON(void)
{
	GPIO_ResetBits(GPIOC, GPIO_Pin_13);	
}


void LED1_OFF(void)
{
	GPIO_SetBits(GPIOC, GPIO_Pin_13);	
}


void LED1_Turn(void)
{
	if (GPIO_ReadOutputDataBit(GPIOC, GPIO_Pin_13) == 0)
	{
		GPIO_SetBits(GPIOC, GPIO_Pin_13);				
	}
	else												
	{
		GPIO_ResetBits(GPIOC, GPIO_Pin_13);				
	}
}

void LED2_ON(void)
{
	GPIO_ResetBits(GPIOC, GPIO_Pin_14);		
}


void LED2_OFF(void)
{
	GPIO_SetBits(GPIOC, GPIO_Pin_14);		
}


void LED2_Turn(void)
{
	if (GPIO_ReadOutputDataBit(GPIOC, GPIO_Pin_14) == 0)		
	{                                                  
		GPIO_SetBits(GPIOC, GPIO_Pin_14);               		
	}                                                  
	else                                               		
	{                                                  
		GPIO_ResetBits(GPIOC, GPIO_Pin_14);             		
	}
}

// LED_R (PB4) 控制函数
void LED_R_ON(void)
{
	GPIO_ResetBits(GPIOB, GPIO_Pin_4);	
}


void LED_R_OFF(void)
{
	GPIO_SetBits(GPIOB, GPIO_Pin_4);	
}


void LED_R_Turn(void)
{
	if (GPIO_ReadOutputDataBit(GPIOB, GPIO_Pin_4) == 0)
	{
		GPIO_SetBits(GPIOB, GPIO_Pin_4);				
	}
	else												
	{
		GPIO_ResetBits(GPIOB, GPIO_Pin_4);				
	}
}

// LED_G (PB5) 控制函数
void LED_G_ON(void)
{
	GPIO_ResetBits(GPIOB, GPIO_Pin_5);		
}


void LED_G_OFF(void)
{
	GPIO_SetBits(GPIOB, GPIO_Pin_5);		
}


void LED_G_Turn(void)
{
	if (GPIO_ReadOutputDataBit(GPIOB, GPIO_Pin_5) == 0)		
	{                                                  
		GPIO_SetBits(GPIOB, GPIO_Pin_5);               		
	}                                                  
	else                                               		
	{                                                  
		GPIO_ResetBits(GPIOB, GPIO_Pin_5);             		
	}
}

// LED_B (PB3) 控制函数
void LED_B_ON(void)
{
	GPIO_ResetBits(GPIOB, GPIO_Pin_3);	
}


void LED_B_OFF(void)
{
	GPIO_SetBits(GPIOB, GPIO_Pin_3);	
}


void LED_B_Turn(void)
{
	if (GPIO_ReadOutputDataBit(GPIOB, GPIO_Pin_3) == 0)
	{
		GPIO_SetBits(GPIOB, GPIO_Pin_3);				
	}
	else												
	{
		GPIO_ResetBits(GPIOB, GPIO_Pin_3);				
	}
}
