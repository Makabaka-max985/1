//Kp	巡线比例系数	增大：转向更灵敏
//                  减小：转向更平缓
//Kd	巡线微分系数	增大：减少振荡
//                  减小：响应更快
//Pwm	基础速度	增大：整体加速
//              减小：整体减速
//Kp_light	光源跟踪系数	增大：绕圈半径小
//                      减小：绕圈半径大
//BRIGHT_THRESHOLD	强光阈值	增大：更易触发
//                          减小：更难触发
//AVOID_DURATION	避障时间	增大：避障旋转时间延长
//RETURN_DURATION	返回时间	增大：返回路径时间延长

#include "stm32f4xx_tim.h"
#include "stm32f4xx_adc.h"
#include "stm32f4xx_rcc.h"
#include "stm32f4xx_gpio.h"
#include "stm32f4xx_syscfg.h"
#include "stm32f4xx_usart.h"
#include "AD.h" 
#include "Motor.h"
#include "PWM.h"
#include "OLED.h"
#include "misc.h"
#include "Delay.h"
#include "math.h"
#include "Car.h"
#include "LED.h"
#include <stdlib.h>

// 定义避障传感器引脚
#define A_L  GPIO_Pin_5
#define A_R GPIO_Pin_4
#define OBSTACLE_PORT      GPIOC

// 全局变量定义
int32_t T_L, T_R;  // 循迹传感器值
float Kp = 2.5
	;    // 巡线PID比例系数
float Kd = 4.5;    // 巡线PID微分系数
float Kp_light = 0.05; // 光源跟踪比例系数
float P, D;        
float PID_value;   
float previous_error = 0.0; 
int16_t Pwm = 30;  // 基础PWM值
int16_t X, Y;      
// 光敏传感器参数
const int BRIGHT_THRESHOLD = 400;    // 强光阈值（值低于此表示强光）
const float LIGHT_SCALE_FACTOR = 2.0; // 光强差值比例因子
// 系统状态枚举（简化避障状态）
typedef enum {
    TRACK_LINE,         // 巡线模式
    AVOID_BACK,         // 避障-后退
    AVOID_TURN_AROUND,  // 避障-原地转向180度（车头朝后）
    AVOID_FORWARD,      // 避障-直行（车头朝后状态下）
    LIGHT_CIRCLE,       // 绕光源转圈模式
    STOP                // 停车状态
} SystemState;
SystemState currentState  = TRACK_LINE;
uint32_t stateCounter = 0;
// 避障各阶段时长（根据实际电机速度调整）
const uint32_t AVOID_BACK_DURATION = 5;     // 后退时间(10*10ms=100ms)
const uint32_t AVOID_TURN_DURATION = 8;     // 转向180度时间(30*10ms=300ms)
const uint32_t AVOID_FORWARD_TIMEOUT = 10;  // 直行超时时间(100*10ms=1000ms)

const float MOTOR_COMPENSATION = 1.2; // 右轮补偿系数
int lastLineState = 0;  // 记录上一次的循迹状态
uint8_t avoidDirection = 0; // 0:无方向, 1:左侧避障, 2:右侧避障
// 避障传感器读取函数
uint8_t readObstacle(void) {
    uint8_t obstacle = 0;
    if(GPIO_ReadInputDataBit(GPIOC, A_L) == 0) obstacle |= 0x01;  // 左侧有障碍
    if(GPIO_ReadInputDataBit(GPIOC, A_R) == 0) obstacle |= 0x02;  // 右侧有障碍
    return obstacle;
}

// 循迹传感器读取函数
int readLine(void) {
    int val = 0;
    
    // 左循迹传感器 (值>4000表示检测到黑线)
    if(AD_Value[0] > 4070) {
        T_L = 1;
		LED_R_ON();
    } else {
        T_L = 0;
		LED_R_OFF();
    }
    
    // 右循迹传感器 (值>4020表示检测到黑线)
    if(AD_Value[1] > 4070) {
        T_R = 1;
		LED_G_ON();
    } else {
        T_R = 0;
		LED_G_OFF();
    }
    
    val = (T_L << 1) | T_R;
    return val;
}

// 光源检测函数
int checkLightSource(void) {
    int32_t Sen_L = AD_Value[3]; // 左前光敏
    int32_t Sen_R = AD_Value[2]; // 右前光敏
    return (Sen_L < BRIGHT_THRESHOLD && Sen_R < BRIGHT_THRESHOLD) ? 1 : 0;
}

// 光源跟踪控制函数
void lightCircleControl(void) {
    int32_t Sen_L = AD_Value[3];
    int32_t Sen_R = AD_Value[2];
    int32_t diff = Sen_R - Sen_L;
    float error = diff * LIGHT_SCALE_FACTOR;
    float turn = Kp_light * error;
    int base_speed = 40;
    int left_speed = base_speed - turn;
    int right_speed = (base_speed + turn) * MOTOR_COMPENSATION;
    // 限幅处理
    left_speed = (left_speed > 100) ? 100 : (left_speed < -100) ? -100 : left_speed;
    right_speed = (right_speed > 100) ? 100 : (right_speed < -100) ? -100 : right_speed;
    motor(left_speed, right_speed);
}

// 巡线控制函数
void lineFollowingControl(int lineState) {
    float error = 0;
    switch (lineState) {
        case 2:  // 10: 左边检测到黑线 (左转)
            error = -4.0; 
            break;
        case 0:  // 00: 都没检测到 (直行)
            error = 0;
            break;
        case 1:  // 01: 右边检测到黑线 (右转)
            error = 4.0;  
            break;
        case 3:  // 11: 两边都检测到
            if(lastLineState == 2) error = 15.0;
            else if(lastLineState == 1) error = -15.0;
            else error = 0;
            break;
        default: error = 0; break;
    }
    lastLineState = lineState;
    // PID计算
    P = error;
    D = error - previous_error;
    PID_value = (Kp * P) + (Kd * D);
    previous_error = error;
    // 电机PWM计算
    X = Pwm + (int16_t)PID_value;
    Y = (Pwm - (int16_t)PID_value) * MOTOR_COMPENSATION;
    // 限幅
    X = (X > 100) ? 100 : ((X < -100) ? -100 : X);
    Y = (Y > 100) ? 100 : ((Y < -100) ? -100 : Y);
    motor(X, Y);
}

int main(void) { 
    // 初始化所有外设
    Car_Init();
    AD_Init();
    LED_Init();
    PWM_Init();
    Motor_Init();
    OLED_Init();
    OLED_Clear();
    
    // 主循环
    while (1) {
        // 读取传感器数据
        uint8_t obstacle = readObstacle();
        int lineState = readLine();
        int lightDetected = checkLightSource();
        
        switch(currentState) {
            case TRACK_LINE:
                // 检测到光源时进入绕圈模式
                if(lightDetected) {
                    currentState = LIGHT_CIRCLE;
                    stateCounter = 0;
                } 
                // 检测到障碍物
                else if(obstacle != 0) {
                    currentState = AVOID_BACK;
                    stateCounter = 0;
                    
                    // 记录避障方向
                    if(obstacle & 0x01) { // 左侧障碍
                        avoidDirection = 1;
                    } else if(obstacle & 0x02) { // 右侧障碍
                        avoidDirection = 2;
                    }
                }
                break;
                
            case AVOID_BACK:  // 避障-后退阶段
                stateCounter++;
                if(stateCounter >= AVOID_BACK_DURATION) {
                    currentState = AVOID_TURN_AROUND;
                    stateCounter = 0;
                }
                break;
                
            case AVOID_TURN_AROUND:  // 避障-原地转向180度（车头朝后）
                stateCounter++;
                if(stateCounter >= AVOID_TURN_DURATION) {
                    currentState = AVOID_FORWARD;
                    stateCounter = 0;
                }
                break;
                
            case AVOID_FORWARD:  // 避障-直行（车头朝后状态下）
                stateCounter++;
                // 退出条件：检测到黑线 或 超时
                if(lineState != 0 || stateCounter >= AVOID_FORWARD_TIMEOUT) {
                    currentState = TRACK_LINE;
                    stateCounter = 0;
                    previous_error = 0; // 重置PID误差
                    avoidDirection = 0; // 重置避障方向
                }
                break;
                
            case LIGHT_CIRCLE:  // 绕光源模式
                if(!lightDetected) {
					Delay_ms(5000);
                    currentState = STOP;
                    previous_error = 0;
                }
                break;
			case STOP:  // 停车状态
                // 在此状态下保持停车
                break;
        }
        
        // 各状态对应的动作
        switch(currentState) {
            case TRACK_LINE:
                lineFollowingControl(lineState);
                break;
                
            case AVOID_BACK:   // 后退一小段
                motor(-40, -47); // 后退（左、右轮反转）
                break;
                
            case AVOID_TURN_AROUND:   // 原地转向180度（车头朝后）
                // 根据避障方向决定转向方向
                if(avoidDirection == 1) { // 左侧避障，原地右转
                    motor(38, -45);  // 左轮转正、右轮反转，实现原地右转
                } else if(avoidDirection == 2) { // 右侧避障，原地左转
                    motor(-40, 45);  // 左轮反转、右轮转正，实现原地左转
                }
                break;
                
            case AVOID_FORWARD: // 直行（此时车头朝后，实际是向原后方移动）
                // 根据避障方向调整直行方向
                if(avoidDirection == 1) { // 左侧避障，直行
                    motor(40, 47);   // 向前直行（相对当前车头方向）
                } else if(avoidDirection == 2) { // 右侧避障，直行
                    motor(40, 47);   // 向前直行（相对当前车头方向）
                }
                break;
                
            case LIGHT_CIRCLE:
                lightCircleControl();
                break;
			case STOP:  // 停车状态
                motor(0, 0);  // 停止所有电机
                break;
        }
        
        // OLED显示当前状态
        OLED_ShowString(1, 1, "State:");
        switch(currentState) {
            case TRACK_LINE:         OLED_ShowString(1, 7, "TRACK "); break;
            case AVOID_BACK:         OLED_ShowString(1, 7, "BACK  "); break;
            case AVOID_TURN_AROUND:  OLED_ShowString(1, 7, "TURN  "); break;
            case AVOID_FORWARD:      OLED_ShowString(1, 7, "FORW  "); break;
            case LIGHT_CIRCLE:       OLED_ShowString(1, 7, "LIGHT "); break;
			case STOP :              OLED_ShowString(1, 7, "STOP "); break;
        }
        
        // 显示避障方向
        OLED_ShowString(2, 1, "Dir:");
        if(avoidDirection == 1) {
            OLED_ShowString(2, 5, "LEFT");
        } else if(avoidDirection == 2) {
            OLED_ShowString(2, 5, "RIGHT");
        } else {
            OLED_ShowString(2, 5, "NONE ");
        }
        
        // 显示传感器值
        OLED_ShowNum(3, 1, AD_Value[3], 4);  // 左光敏
        OLED_ShowNum(3, 7, AD_Value[2], 4);  // 右光敏
        OLED_ShowNum(4, 1, AD_Value[0], 4);  // 左循迹
        OLED_ShowNum(4, 7, AD_Value[1], 4);  // 右循迹
        
        Delay_ms(10);  // 10ms延时
    }
}
