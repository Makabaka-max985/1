#ifndef __MOTOR_H
#define __MOTOR_H

void Motor_Init(void);
void Motor_SharpStop(void);    // 急停
void Motor_SmoothStop(void);   // 缓停
void RightMotor_SetPWM(int8_t pwm);
void LeftMotor_SetPWM(int8_t pwm);
#endif
