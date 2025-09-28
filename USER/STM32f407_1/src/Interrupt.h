#ifndef __INTERRUPT_H__
#define __INTERRUPT_H__

#include "basicperiph.h"
#include "delay.h"
#include "bitband.h"


// 中断初始化函数（忘记干什么的了）
void Interrupt_Init(void);
// TIM14定时器初始化函数(PWM波控制LED用)
void TIM14PWMInit(u16 prescale,u16 arrvalue,u16 ccrvalue);
// TIM13定时器初始化函数(PWM波控制蜂鸣器用)
void TIM13PWMInit(u16 prescale,u16 arrvalue,u16 ccrvalue);
// TIM12定时器初始化函数(US100测距离用)
void TIM12_init( uint16_t prescale,uint16_t arrvalue);

//独立看门狗初始化函数
void IWDGInit(u8 prescale,u16 rlrvalue);
//独立看门狗喂狗函数（目前是按键喂狗）
void IWDGFeedDog(void);
//窗口看门狗初始化函数
void WWDGInit(u16 prescale,u8 winvalue,u8 cntvalue);
//窗口看门狗喂狗函数（中断服务程序喂狗）
void WWDG_IRQHandler(void);

#endif	//__INTERRUPT_H__
