#include "Interrupt.h"


static u8 WWDGCnt = 0;

void Interrupt_Init(void)
{
    // 初始化中断
    KeyInit();

    // 使能SYSCFG时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_SYSCFG, ENABLE);

    // 4. 配置中断线
    SYSCFG_EXTILineConfig(EXTI_PortSourceGPIOE,EXTI_PinSource4);

    // 5. 初始化外部中断
    EXTI_InitTypeDef e;
				e.EXTI_Line		= EXTI_Line4;
				e.EXTI_Mode		= EXTI_Mode_Interrupt;
				e.EXTI_Trigger	= EXTI_Trigger_Falling;	//下降沿触发外部中断
				e.EXTI_LineCmd	= ENABLE;
				EXTI_Init(&e);

    // 配置中断优先级
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
    NVIC_SetPriority(EXTI4_IRQn,5);

    NVIC_InitTypeDef  n;
			n.NVIC_IRQChannel	= EXTI4_IRQn;
			n.NVIC_IRQChannelPreemptionPriority = 2;
			n.NVIC_IRQChannelSubPriority		= 2;
			n.NVIC_IRQChannelCmd	= ENABLE;
			NVIC_Init(&n);
    // 使能中断
}


/*****************************************************************************
*	TIM8_UP_TIM13_IRQHandler：定时器13中断服务函数
*****************************************************************************/
void EXTI4_IRQHandler(void)
{
    //判断引出中断的原因是什么
    if(EXTI_GetITStatus(EXTI_Line4) == SET)
    {
        delay_ms(10); // 软件消抖，延时10ms
        if(GPIO_ReadInputDataBit(GPIOE, GPIO_Pin_4) == 0) // 再次确认按键状态
        {
            //处理中断
            static uint8_t led_state = 0;
            led_state = !led_state;
            if(led_state) {
                PDout(0) = 1; // 点亮LED
            } else {
                PDout(0) = 0; // 熄灭LED
            }
        }
    }
    //清除中断标志位
    EXTI_ClearITPendingBit(EXTI_Line4);
}


/*****************************************************************************
*	TIM14PWMInit：初始化定时器14通道1输出PWM波到PF9控制LED0灯
*		@prescale 	 	指定定时器14预分频系数
*						84		Tcnt = 1us
*						840		Tcnt = 10us
*						8400 	Tcnt = 100us
*		@arrvalue		指定自动重装载值寄存器的值(指定计数次数)
*		@ccrvalue		指定输出比较寄存器的值
*		@Note			PWM波的周期 = (prescale + 1) / Fin * (arrvalue + 1)

*****************************************************************************/
void TIM14PWMInit(u16 prescale,u16 arrvalue,u16 ccrvalue)
{
	//1.配置GPIO
	//1.1 使能GPIO分组时钟
	RCC_AHB1PeriphClockCmd(INLEDCLKGRP,ENABLE);

	//1.2 初始化GPIO
	GPIO_InitTypeDef g;
	g.GPIO_Mode		= GPIO_Mode_AF;	//复用模式
	g.GPIO_OType	= GPIO_OType_PP;
	g.GPIO_Pin		= INLED0PIN;
	g.GPIO_PuPd		= GPIO_PuPd_NOPULL;
	g.GPIO_Speed	= GPIO_Speed_100MHz;
	GPIO_Init(INLED0GRP,&g);

	//1.3 指定GPIO复用功能
	GPIO_PinAFConfig(GPIOF,GPIO_PinSource9,GPIO_AF_TIM14);

	//2.配置定时器
	//2.1 使能定时器时钟
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM14,ENABLE);

	//2.2 初始化定时器时基单元
	TIM_TimeBaseInitTypeDef t;
	t.TIM_CounterMode		= TIM_CounterMode_Up;	//递增计数
	t.TIM_Period			= arrvalue - 1;			//计数值
	t.TIM_Prescaler			= prescale - 1;			//预分频系数
	TIM_TimeBaseInit(TIM14,&t);

	//2.3 初始化输出比较单元
	TIM_OCInitTypeDef o;
	o.TIM_OCMode			= TIM_OCMode_PWM1;		//CCR > CNT 输出有效电平
	o.TIM_OCPolarity		= TIM_OCPolarity_High;	//有效电平为高电平
	o.TIM_OutputState		= TIM_OutputState_Enable;	//使能信号输出
	o.TIM_Pulse				= ccrvalue - 1;			//输出比较寄存器的值
	TIM_OC1Init(TIM14,&o);

	//3.使能定时器
	TIM_Cmd(TIM14,ENABLE);
}

/*****************************************************************************
*	TIM13PWMInit：初始化定时器13通道1输出PWM波到PF8控制蜂鸣器
*		@prescale 	 	指定定时器13预分频系数
*						84		Tcnt = 1us
*						840		Tcnt = 10us
*						8400 	Tcnt = 100us
*		@arrvalue		指定自动重装载值寄存器的值(指定计数次数)
*		@ccrvalue		指定输出比较寄存器的值
*		@Note			PWM波的周期 = (prescale + 1) / Fin * (arrvalue + 1)

*****************************************************************************/
void TIM13PWMInit(u16 prescale,u16 arrvalue,u16 ccrvalue)
{
	//1.配置GPIO
	//1.1 使能GPIO分组时钟
	RCC_AHB1PeriphClockCmd(BEEPCLKGRP,ENABLE);

	//1.2 初始化GPIO
	GPIO_InitTypeDef g;
	g.GPIO_Mode		= GPIO_Mode_AF;	//复用模式
	g.GPIO_OType	= GPIO_OType_PP;
	g.GPIO_Pin		= BEEPPIN;
	g.GPIO_PuPd		= GPIO_PuPd_NOPULL;
	g.GPIO_Speed	= GPIO_Speed_100MHz;
	GPIO_Init(BEEPGRP,&g);

	//1.3 指定GPIO复用功能
	GPIO_PinAFConfig(GPIOF,GPIO_PinSource8,GPIO_AF_TIM13);

	//2.配置定时器
	//2.1 使能定时器时钟
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM13,ENABLE);

	//2.2 初始化定时器时基单元
	TIM_TimeBaseInitTypeDef t;
	t.TIM_CounterMode		= TIM_CounterMode_Up;	//递增计数
	t.TIM_Period			= arrvalue - 1;			//计数值
	t.TIM_Prescaler			= prescale - 1;			//预分频系数
	TIM_TimeBaseInit(TIM13,&t);

	//2.3 初始化输出比较单元
	TIM_OCInitTypeDef o;
	o.TIM_OCMode			= TIM_OCMode_PWM1;		//CCR > CNT 输出有效电平
	o.TIM_OCPolarity		= TIM_OCPolarity_High;	//有效电平为高电平
	o.TIM_OutputState		= TIM_OutputState_Enable;	//使能信号输出
	o.TIM_Pulse				= ccrvalue - 1;			//输出比较寄存器的值
	TIM_OC1Init(TIM13,&o);

	//3.使能定时器
	TIM_Cmd(TIM13,ENABLE);
}

/*****************************************************************************
*	Tim12Init：初始化定时器12（用于控制US100超声波传感器）
*		@prescale 	 	指定定时器12预分频系数
*						84		Tcnt = 1us
*						840		Tcnt = 10us
*						8400 	Tcnt = 100us
*		@arrvalue		指定自动重装载值寄存器的值(指定计数次数)
*****************************************************************************/
void TIM12_init( uint16_t prescale,uint16_t arrvalue)
{
    //使能TIM12时钟
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM12, ENABLE);
    //配置TIM12
    TIM_TimeBaseInitTypeDef TIM_TimeBaseInitstruct;
    TIM_TimeBaseInitstruct.TIM_CounterMode 		= TIM_CounterMode_Up;  //递增
    /*定时时长 = (prescale + 1) / Fin（40MHz） * (arrvalue + 1）*/
    TIM_TimeBaseInitstruct.TIM_Prescaler 		= prescale - 1;
    TIM_TimeBaseInitstruct.TIM_Period    		= arrvalue - 1;
    TIM_TimeBaseInitstruct.TIM_ClockDivision 	= TIM_CKD_DIV1;
    TIM_TimeBaseInit(TIM12, &TIM_TimeBaseInitstruct);
}

/*****************************************************************************
*	IWDGInit：独立看门狗初始化函数
*		@prescale		设置独立看门狗分频系数,取值范围[0,6]
*						0(IWDG_Prescaler_4)		代表4分频
*						1(IWDG_Prescaler_8)		代表8分频

*						2(IWDG_Prescaler_16)	代表16分频
*						3(IWDG_Prescaler_32)	代表32分频
*						4(IWDG_Prescaler_64)	代表64分频

*						5(IWDG_Prescaler_128)	代表128分频
*						6(IWDG_Prescaler_256)	代表256分频
*		@rlrvalue		设置自动重装载值,用来指定计数次数
*						独立看门狗为12位的递减计数器,rlrvalue取值范围[0,0xFFF]
*****************************************************************************/
void IWDGInit(u8 prescale,u16 rlrvalue)
{
	IWDG_WriteAccessCmd(IWDG_WriteAccess_Enable);		//取消寄存器写保护(寄存器写使能)
	IWDG_SetPrescaler(prescale);						//设置预分频系数
	IWDG_SetReload(rlrvalue);							//设置重装载值
	IWDG_ReloadCounter();								//喂狗
	IWDG_Enable();										//使能独立看门狗开始计数
}

/*****************************************************************************
*	IWDGFeedDog：喂狗
*****************************************************************************/
void IWDGFeedDog(void)
{
	IWDG_ReloadCounter();
}

/*****************************************************************************
*	WWDGInit：窗口看门狗初始化函数
*		@prescale		指定窗口看门狗的分频系数,还会固定进行4096分频
*						WWDG_Prescaler_1	1分频,Tcnt = 1/Fcnt = 1*4096/42M
*						WWDG_Prescaler_2	2分频,Tcnt = 1/Fcnt = 2*4096/42M
*						WWDG_Prescaler_4	4分频,Tcnt = 1/Fcnt = 4*4096/42M
*						WWDG_Prescaler_8	8分频,Tcnt = 1/Fcnt = 8*4096/42M
*		@winvalue		设置上限值,取值范围[0x7F,0x40]
*		@cntvalue		设置计数器的值,取值范围[0x7F,0x40]
*****************************************************************************/
void WWDGInit(u16 prescale,u8 winvalue,u8 cntvalue)
{
	//1.使能窗口看门狗时钟
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_WWDG,ENABLE);

	//2.配置窗口看门狗
	WWDGCnt = cntvalue;
	WWDG_SetPrescaler(prescale);		//设置分频系数
	WWDG_SetWindowValue(winvalue);		//设置窗口值(上限值)
	//WWDG_SetCounter(cntvalue);		//设置计数器的值
	WWDG_Enable(cntvalue);				//配置计数器的值并且使能窗口看门狗开始计数

	//3.配置NVIC
	NVIC_InitTypeDef n;
	n.NVIC_IRQChannel		= WWDG_IRQn;	//窗口看门狗中断编号
	n.NVIC_IRQChannelCmd	= ENABLE;
	n.NVIC_IRQChannelPreemptionPriority	= 2;
	n.NVIC_IRQChannelSubPriority		= 2;
	NVIC_Init(&n);		

	//4.配置提前唤醒中断
	WWDG_ClearFlag();					//清除提前中断标志位
	WWDG_EnableIT();					//使能提前唤醒中断
	
}

/*****************************************************************************
*	WWDG_IRQHandler：窗口看门狗中断服务函数
*****************************************************************************/
void WWDG_IRQHandler(void)
{

	WWDG_SetCounter(WWDGCnt);	//喂狗
	WWDG_ClearFlag();			//清除提前唤醒中断标志
	GPIO_ToggleBits(INLED1GRP,INLED1PIN);
	
}
