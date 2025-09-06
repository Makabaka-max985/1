// 电机驱动模块（DRV8833专用，相位/使能模式）
#include "stm32f4xx.h"
#include "PWM.h"

void Motor_Init(void)
{
    PWM_Init();  // 初始化PWM模块
    
    // 初始化后制动（全高电平锁定电机）
    PWM_SetPWM1(99); // AIN1 = 1
    PWM_SetPWM3(99); // AIN2 = 1
    PWM_SetPWM2(99); // BIN1 = 1
    PWM_SetPWM4(99); // BIN2 = 1
}

// 右轮PWM控制（BIN1=PB0, BIN2=PB1）
void RightMotor_SetPWM(int8_t pwm)
{
    if(pwm >= 0)  // 正转：BIN1 = PWM, BIN2 = 0
    {
        PWM_SetPWM2(pwm);   // BIN1 = PWM
        PWM_SetPWM4(0);     // BIN2 = 0
    }
    else  // 反转：BIN1 = 0, BIN2 = PWM
    {
        PWM_SetPWM2(0);     // BIN1 = 0
        PWM_SetPWM4(-pwm);  // BIN2 = PWM
    }
}

// 左轮PWM控制（AIN1=PA2, AIN2=PB2）
void LeftMotor_SetPWM(int8_t pwm)
{
    if(pwm >= 0)  // 正转：AIN1 = PWM, AIN2 = 0
    {
        PWM_SetPWM1(pwm);   // AIN1 = PWM
        PWM_SetPWM3(0);     // AIN2 = 0
    }
    else  // 反转：AIN1 = 0, AIN2 = PWM
    {
        PWM_SetPWM1(0);     // AIN1 = 0
        PWM_SetPWM3(-pwm);  // AIN2 = PWM
    }
}

// 急停（强制制动：锁定电机引脚电平）
void Motor_SharpStop(void)
{
    // 全高电平制动
    PWM_SetPWM1(99); // AIN1 = 1
    PWM_SetPWM3(99); // AIN2 = 1
    PWM_SetPWM2(99); // BIN1 = 1
    PWM_SetPWM4(99); // BIN2 = 1
}

// 缓停（释放制动：电机惯性滑行）
void Motor_SmoothStop(void)
{
    // 全低电平释放
    PWM_SetPWM1(0); // AIN1 = 0
    PWM_SetPWM3(0); // AIN2 = 0
    PWM_SetPWM2(0); // BIN1 = 0
    PWM_SetPWM4(0); // BIN2 = 0
}
