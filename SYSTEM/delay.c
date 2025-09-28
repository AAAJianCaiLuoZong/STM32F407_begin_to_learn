#include "delay.h"

void delay_ms(uint16_t nms)
{
	uint32_t  tmp,n,m,i,k=500;
	n = nms/500;//有多少个500
	m = nms%500;//还剩多少
	n = (m ? n : n-1);//如果m为0，就是刚好是500的倍数，就不需要多循环一次

	for(i=0;i<n+1;i++)
	{
		if(i==n && m)
		{
			k = m;
		}
		SysTick->LOAD = SystemCoreClock/8/1000*k;//设置重装载值
		SysTick->VAL = 0x00;//把计数值清零
		SysTick->CTRL |= SysTick_CTRL_ENABLE_Msk;//嘀嗒定时器开始倒数使能
		do
		{
			tmp = SysTick->CTRL;
		}
		while ((tmp&0x01)&&!(tmp&(1<<16)));//等待时间到达
		SysTick->CTRL &= ~SysTick_CTRL_ENABLE_Msk;//关闭SysTick定时器
		SysTick->VAL = 0x00;	
	}
}

void delay_us(uint16_t ums)
{
	uint32_t  tmp;
	
	SysTick->LOAD = SystemCoreClock/8/1000000*ums;//设置重装载值
	SysTick->VAL = 0x00;//把计数值清零
	SysTick->CTRL |= SysTick_CTRL_ENABLE_Msk;//嘀嗒定时器开始倒数使能
	do
	{
		tmp = SysTick->CTRL;
	}
	while ((tmp&0x01)&&!(tmp&(1<<16)));//等待时间到达
	SysTick->CTRL &= ~SysTick_CTRL_ENABLE_Msk;//关闭SysTick定时器
	SysTick->VAL = 0x00;	
	
}


