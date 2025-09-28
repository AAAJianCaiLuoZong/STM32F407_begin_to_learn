#ifndef __INTERRUPT_H__
#define __INTERRUPT_H__

#include "basicperiph.h"
#include "delay.h"
#include "bitband.h"



void Interrupt_Init(void);

void TIM14PWMInit(u16 prescale,u16 arrvalue,u16 ccrvalue);

void TIM13PWMInit(u16 prescale,u16 arrvalue,u16 ccrvalue);
//独立看门狗初始化函数
void IWDGInit(u8 prescale,u16 rlrvalue);

void IWDGFeedDog(void);

void WWDGInit(u16 prescale,u8 winvalue,u8 cntvalue);

void WWDG_IRQHandler(void);

#endif	//__INTERRUPT_H__
