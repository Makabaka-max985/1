#include "stm32f4xx.h"// Device header
#include "Motor.h"
#include "Delay.h"
void Car_Init(){
	Motor_Init();
	Motor_SmoothStop(); // 添加此行，解除制动
}
void Go_Ahead(){	
	LeftMotor_SetPWM(30);
	RightMotor_SetPWM (30);
}
void Go_Back(){
	LeftMotor_SetPWM(-30);
	RightMotor_SetPWM (-30);
}
void Turn_Left(){
	LeftMotor_SetPWM(10);
	RightMotor_SetPWM (30);
}

void Turn_Right(){
	LeftMotor_SetPWM(30);
	RightMotor_SetPWM (10);
	
}

void Self_Left(){
	LeftMotor_SetPWM(-50);
	RightMotor_SetPWM (50);
}
void Self_Right(){
	LeftMotor_SetPWM(50);
	RightMotor_SetPWM (-50);
}
void Car_Stop(){
	LeftMotor_SetPWM(0);
	RightMotor_SetPWM (0);
}
void motor(int16_t X, int16_t Y) {
    // 根据传入的X、Y值设置左右电机速度
    // X: 左轮PWM值，Y: 右轮PWM值
    // 正值表示正转，负值表示反转（根据Motor.h中的定义）
    
    // 限幅处理（确保在-100到100之间）
    if (X > 100) X = 100;
    if (X < -100) X = -100;
    if (Y > 100) Y = 100;
    if (Y < -100) Y = -100;
    
    // 设置左右电机速度
	LeftMotor_SetPWM(X);   // 注意符号：根据Motor.h定义调整
	RightMotor_SetPWM (Y); // 注意符号：根据Motor.h定义调整
}
