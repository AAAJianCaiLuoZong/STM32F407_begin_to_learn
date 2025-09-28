#ifndef __SYSTICK_H__
#define __SYSTICK_H__

#include "basicperiph.h"
#include "stm32f4xx.h"

//SysTick控制与状态寄存器
#define SYSTICKCTRL	*(volatile unsigned long *)0xE000E010

//SysTick自动重装载值寄存器
#define SYSTICKLOAD	*(volatile unsigned long *)0xE000E014

//SYSTICK计数器
#define SYSTICKVAL	*(volatile unsigned long *)0xE000E018

void SysTickInit(void);
void mdelay(int ms);
void udelay(int us);

#endif

