#include "US-100.h"

// 7.声波测距代码步骤
// (1)初始化定时器
// (2)发送起始信号
// ①Trig == 0
// ②Echo == 1
// ③定时12us
// (3)等待echo输出高电平
// ①While(echo == 0);
// ②等到echo == 1，然后定时器计时
// (4)直到echo输出低电平
// ①While(Echo == 1);
// ②然后立刻停止定时器计时
// (5)然后用得到的时间与标准声速相乘除以2就完成了声波测距


/*****************************************************************************
*	US100Init：初始化US100相关的GPIO口
*		@note	需将US100背部的跳线帽拔下才是IO测距模式
*****************************************************************************/
void US100_Init(void)
{
    // 使能GPIO时钟
    RCC_AHB1PeriphClockCmd(US100_TRIG_CLK | US100_ECHO_CLK, ENABLE);

    //初始化GPIO
    GPIO_InitTypeDef GPIO_InitStructure;
    // 配置Trig引脚为推挽输出模式
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;  //输出模式
    GPIO_InitStructure.GPIO_Pin = US100_TRIG_PIN;
    GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz;
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL;
    GPIO_Init(US100_TRIG_PORT, &GPIO_InitStructure);
    // 配置Echo引脚为悬空输入模式
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN;
    GPIO_InitStructure.GPIO_Pin = US100_ECHO_PIN;
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL;
    GPIO_Init(US100_ECHO_PORT, &GPIO_InitStructure);
    // 初始化Trig和Echo引脚
    // 初始化Trig引脚为低电平
    GPIO_ResetBits(US100_TRIG_PORT, US100_TRIG_PIN);
}


/*****************************************************************************
*	US100SetTrig：设置US100的Trig引脚的输入状态
*****************************************************************************/
static void US100SetTrig(u8 val)
{
	GPIO_WriteBit(US100_TRIG_PORT,US100_TRIG_PIN,(BitAction)val);
}

/*****************************************************************************
*	US100GetEcho：获取US100的Echo引脚的输出状态
*****************************************************************************/
static u8 US100GetEcho(void)
{
	return GPIO_ReadInputDataBit(US100_ECHO_PORT,US100_ECHO_PIN);
}

/*****************************************************************************
*	US100GetDistance：US100 IO测距
*		@retval		返回测距结果,单位cm
*****************************************************************************/
u16 US100GetDistance(void)
{
	/*TRIG产生10us的高电平*/
	US100SetTrig(0);
	US100SetTrig(1);
	delay_us(12);
	US100SetTrig(0);

	/*获取ECHO输出高电平的时间长短*/
	TIM_SetCounter(TIM12,0);	//清空计数器的值为0
	while(US100GetEcho() == 0);	//等待ECHO引脚输出高电平

	TIM_Cmd(TIM12,ENABLE);	//定时器12开始计数

	while(US100GetEcho() == 1);	//等待ECHO引脚停止输出高电平
	
	TIM_Cmd(TIM12,DISABLE);	//定时器12停止计数

	/*通过ECHO输出的高电平时间长短测算距离值*/
	u16 time = TIM_GetCounter(TIM12);
	u16 distance = (u16)(1.0 * time / 1000 * 17);

	return distance;
}

