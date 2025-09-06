#ifndef __PWM_H
#define __PWM_H
void PWM_Init(void);
void PWM_SetPWM1(uint8_t pwm);   // AIN1 (TIM2_CH3)
void PWM_SetPWM2(uint8_t pwm);   // BIN1 (TIM3_CH3)
void PWM_SetPWM3(uint8_t pwm);   // AIN2 (TIM2_CH4)
void PWM_SetPWM4(uint8_t pwm);   // BIN2 (TIM3_CH4)
#endif
