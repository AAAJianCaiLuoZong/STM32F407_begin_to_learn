#include "basicperiph.h"

/*****************************************************************************
*	LedInitReg：初始化与LED灯相关的GPIO口
*		Note:	LED0->PF9	初始化为输出推挽
*				LED1->PF10	初始化为输出推挽
*****************************************************************************/
void LedInitReg(void)
{
	//1.使能GPIOF分组时钟(RCC_AHB1ENR)
	RCC_AHB1ENR |= (1 << 5);
	
	//2.配置GPIO功能模式(GPIOx_MODER)
	GPIOF_MODER &= ~(1 << 19);
	GPIOF_MODER |= (1 << 18);	//PF9输出模式
	GPIOF_MODER &= ~(1 << 21);
	GPIOF_MODER |= (1 << 20);	//PF10输出模式

	//3.配置GPIO输出类型(GPIOx_OTYPER)
	GPIOF_OTYPER &= ~(3 << 9);	//PF9和PF10推挽
	
	//4.配置GPIO输出速率(GPIOx_OSPEEDR)
	GPIOF_OSPEEDR |= (0xF << 18);	//PF9和PF10输出速率100MHz
	
	//5.配置GPIO上下拉选择(GPIOx_PUPDR)
	GPIOF_PUPDR &= ~(0xF << 18);	//PF9和PF10悬空

	LED0_OFF;
}

/*****************************************************************************
*	InLedInit：初始化与内部(开发板集成的)LED灯相关的GPIO口
*		Note:	LED0->PF9	初始化为输出推挽
*				LED1->PF10	初始化为输出推挽
*****************************************************************************/
void InLedInit(void)
{
	//1.使能GPIO分组时钟
	RCC_AHB1PeriphClockCmd(INLEDCLKGRP,ENABLE);

	//2.初始化GPIO
	GPIO_InitTypeDef g;
	g.GPIO_Mode		= GPIO_Mode_OUT;	//输出模式
	g.GPIO_OType	= GPIO_OType_PP;	//推挽
	g.GPIO_Pin		= INLED0PIN;
	g.GPIO_PuPd		= GPIO_PuPd_NOPULL;	//悬空
	g.GPIO_Speed	= GPIO_Speed_100MHz;	
	GPIO_Init(INLED0GRP,&g);
	
	g.GPIO_Pin		= INLED1PIN;
	GPIO_Init(INLED1GRP,&g);

	//3.默认让LED灯灭
	InLedControl(INLED0,LEDOFF);
	InLedControl(INLED1,LEDOFF);
}

/*****************************************************************************
*	KeyInit：初始化与按键相关的GPIO口
*		Note:	KEYUP->PA0	初始化为下拉输入
*				KEY0->PE4	初始化上拉输入
*				KEY1->PE3	初始化上拉输入
*				KEY2->PE2	初始化上拉输入
*****************************************************************************/
void KeyInit(void)
{
	//1.使能GPIO分组时钟
	RCC_AHB1PeriphClockCmd(KEYCLKGRP,ENABLE);

	//2.初始化GPIO
	GPIO_InitTypeDef g;
	g.GPIO_Mode		= GPIO_Mode_IN;		//输入模式
	g.GPIO_OType	= GPIO_OType_PP;	//推挽
	g.GPIO_Pin		= KEYUPPIN;
	g.GPIO_PuPd		= GPIO_PuPd_DOWN;	//下拉
	g.GPIO_Speed	= GPIO_Speed_100MHz;	
	GPIO_Init(KEYUPGRP,&g);

	g.GPIO_PuPd		= GPIO_PuPd_UP;		//上拉
	g.GPIO_Pin		= KEY0PIN;
	GPIO_Init(KEY0GRP,&g);

	g.GPIO_Pin		= KEY1PIN;
	GPIO_Init(KEY1GRP,&g);
	
	g.GPIO_Pin		= KEY2PIN;
	GPIO_Init(KEY2GRP,&g);
}

/*****************************************************************************
*	BeepInit：初始化与蜂鸣器相关的GPIO口
*		Note:	BEEP->PF8	初始化为输出推挽
*****************************************************************************/
void BeepInit(void)
{
	//1.使能GPIO分组时钟
	RCC_AHB1PeriphClockCmd(BEEPCLKGRP,ENABLE);

	//2.初始化GPIO
	GPIO_InitTypeDef g;
	g.GPIO_Mode		= GPIO_Mode_OUT;		//输入模式
	g.GPIO_OType	= GPIO_OType_PP;		//推挽
	g.GPIO_Pin		= BEEPPIN;
	g.GPIO_PuPd		= GPIO_PuPd_NOPULL;		//下拉
	g.GPIO_Speed	= GPIO_Speed_100MHz;	
	GPIO_Init(BEEPGRP,&g);
}

/*****************************************************************************
*	ExLedInit：初始化与外部(外接LED灯模块)LED灯相关的GPIO口
*		Note:	LED1-LED8:PD0-PD7
*****************************************************************************/
void ExLedInit(void)
{
	//1.使能GPIO分组时钟
	RCC_AHB1PeriphClockCmd(EXLEDCLKGRP,ENABLE);

	//2.初始化GPIO
	GPIO_InitTypeDef g;
	g.GPIO_Mode		= GPIO_Mode_OUT;	//输出模式
	g.GPIO_OType	= GPIO_OType_PP;	//推挽
	g.GPIO_Pin		= EXLED1PIN;
	g.GPIO_PuPd		= GPIO_PuPd_NOPULL;	//悬空
	g.GPIO_Speed	= GPIO_Speed_100MHz;	
	GPIO_Init(EXLED1GRP,&g);
	
	g.GPIO_Pin		= EXLED2PIN;
	GPIO_Init(EXLED2GRP,&g);	

	g.GPIO_Pin		= EXLED3PIN;
	GPIO_Init(EXLED3GRP,&g);
	
	g.GPIO_Pin		= EXLED4PIN;
	GPIO_Init(EXLED4GRP,&g);	

	g.GPIO_Pin		= EXLED5PIN;
	GPIO_Init(EXLED5GRP,&g);

	g.GPIO_Pin		= EXLED6PIN;
	GPIO_Init(EXLED6GRP,&g);	

	g.GPIO_Pin		= EXLED7PIN;
	GPIO_Init(EXLED7GRP,&g);	

	g.GPIO_Pin		= EXLED8PIN;
	GPIO_Init(EXLED8GRP,&g);
}

/*****************************************************************************
*	InLedControl：控制内部LED灯
*		@lednum			指定要控制的LED灯的编号0,1
*		@ledcmd			指定灯的控制命令0灯亮 1灯灭
*****************************************************************************/
void InLedControl(int lednum,int ledcmd)
{
	if(lednum == INLED0)		//控制第一个内部LED灯
	{
		GPIO_WriteBit(INLED0GRP,INLED0PIN,(BitAction)ledcmd);
	}
	else if(lednum == INLED1)	//控制第二个内部LED灯
	{
		GPIO_WriteBit(INLED1GRP,INLED1PIN,(BitAction)ledcmd);
	}
}

/*****************************************************************************
*	ExLedControl：控制外部LED灯
*		@lednum			指定要控制的LED灯的编号1-8
*		@ledcmd			指定灯的控制命令0灯亮 1灯灭
*****************************************************************************/
void ExLedControl(int lednum,int ledcmd)
{
	if(lednum == EXLED1)
	{
		GPIO_WriteBit(EXLED1GRP,EXLED1PIN,(BitAction)!ledcmd);
	}
	else if(lednum == EXLED2)
	{
		GPIO_WriteBit(EXLED2GRP,EXLED2PIN,(BitAction)!ledcmd);
	}
	else if(lednum == EXLED3)
	{
		GPIO_WriteBit(EXLED3GRP,EXLED3PIN,(BitAction)!ledcmd);
	}
	else if(lednum == EXLED4)
	{
		GPIO_WriteBit(EXLED4GRP,EXLED4PIN,(BitAction)!ledcmd);
	}
	else if(lednum == EXLED5)
	{
		GPIO_WriteBit(EXLED5GRP,EXLED5PIN,(BitAction)!ledcmd);
	}
	else if(lednum == EXLED6)
	{
		GPIO_WriteBit(EXLED6GRP,EXLED6PIN,(BitAction)!ledcmd);
	}
	else if(lednum == EXLED7)
	{
		GPIO_WriteBit(EXLED7GRP,EXLED7PIN,(BitAction)!ledcmd);
	}
	else if(lednum == EXLED8)
	{
		GPIO_WriteBit(EXLED8GRP,EXLED8PIN,(BitAction)!ledcmd);
	}
}

/*****************************************************************************
*	HualaHualaLight：流水灯
*****************************************************************************/
void HualaHualaLight(void)
{
	while(1)
	{
		for(int i = INLED0;i <= INLED1;i++)
		{
			InLedControl(i,LEDON);
			//Delay();
			mdelay(100);
			InLedControl(i,LEDOFF);
			//Delay();
			udelay(100*1000);
		}

		for(int i = EXLED1;i <= EXLED8;i++)
		{
			ExLedControl(i,LEDON);
			//Delay();
			ExLedControl(i,LEDOFF);
			//Delay();
		}
	}
}

