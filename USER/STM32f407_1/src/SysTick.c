#include "systick.h"

static int Count = 0;

/*****************************************************************************
*	SysTickInit：初始化SysTick定时器(定时50ms)
*****************************************************************************/
void SysTickInit(void)
{
	//1.禁止SysTick
	SYSTICKCTRL &= ~(1 << 0);

	//2.指定时钟源:168M
	SYSTICKCTRL |= (1 << 2);

	//3.使能SysTick中断
	SYSTICKCTRL |= (1 << 1);

	//4.初始化自动重装载值寄存器和计数器
	SYSTICKLOAD = SYSTICKVAL = 8400000-1;	//计数次数8400000次，所以定时时长8400000/168M=50ms
	
	//5.使能SysTick
	SYSTICKCTRL |= (1 << 0);
}

/*****************************************************************************
*	SysTick_Handler：SysTick中断服务函数
*****************************************************************************/
void SysTick_Handler(void)
{
	if(Count > 0)
	{
		Count--;
	}

	#if 0
	Count++;
	if(Count == 20)
	{
		GPIO_ToggleBits(INLED0GRP,INLED0PIN);
		Count = 0;
	}
	#endif
}

/*****************************************************************************
*	mdelay：毫秒级别的延时函数
*****************************************************************************/
void mdelay(int ms)
{
	SysTick_Config(SystemCoreClock/1000);		//定时1ms

	Count = ms;		//每隔1ms执行一次中断服务函数，则Count的值每隔1ms就会-1
	while(Count);	//ms毫秒后Count的值变成0
}

/*****************************************************************************
*	udelay：微妙级别的延时函数
*****************************************************************************/
void udelay(int us)
{
	SysTick_Config(SystemCoreClock/1000000);	//定时1us

	Count = us;		//每隔1us执行一次中断服务函数，则Count的值每隔1us就会-1
	while(Count);	//us微妙后Count的值变成0
}

