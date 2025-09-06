#ifndef __AD_H
#define __AD_H

extern uint16_t AD_Value[4];
void AD_Init(void);
uint16_t AD_GetValue(uint8_t ADC_Channel);//返回0至4095的模拟值
#endif
