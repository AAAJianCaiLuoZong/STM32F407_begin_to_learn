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

/**
 * @brief  初始化US-100超声波传感器
 */
void US100_Init(void)
{
    // 初始化定时器
    RCC_APB2PeriphClockCmd(US100_TRIG_CLK | US100_ECHO_CLK, ENABLE);

    GPIO_InitTypeDef GPIO_InitStructure;
    // 配置Trig引脚为推挽输出模式
    GPIO_InitStructure.GPIO_Pin = US100_TRIG_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;
    GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz;
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL;
    GPIO_Init(US100_TRIG_PORT, &GPIO_InitStructure);
    // 配置Echo引脚为悬空输入模式
    GPIO_InitStructure.GPIO_Pin = US100_ECHO_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN;
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL;
    GPIO_Init(US100_ECHO_PORT, &GPIO_InitStructure);
    // 初始化Trig和Echo引脚
    // 初始化Trig引脚为低电平
    GPIO_ResetBits(US100_TRIG_PORT, US100_TRIG_PIN);
}

/**
 * @brief  初始化TIM14定时器用于测量时间
 */
void TIM14_init(void)
{
    //使能TIM14时钟
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM14, ENABLE);
    //配置TIM14
    TIM_TimeBaseInitTypeDef TIM_TimeBaseInitstruct;
    TIM_TimeBaseInitstruct.TIM_Prescaler = 84 - 1;
    TIM_TimeBaseInitstruct.TIM_CounterMode = TIM_CounterMode_Up;
    TIM_TimeBaseInitstruct.TIM_Period = 0xFFFF;
    TIM_TimeBaseInitstruct.TIM_ClockDivision = TIM_CKD_DIV1;
    TIM_TimeBaseInit(TIM14, &TIM_TimeBaseInitstruct);

    //配置定时器中断
    TIM_ITConfig(TIM14, TIM_IT_Update, ENABLE);

    //使能TIM14
    TIM_Cmd(TIM14, ENABLE);
    
    
}

/**
 * @brief  获取US-100超声波传感器测距值（单位：厘米）
 * @return 距离值（厘米）
 */
uint16_t US100_Get_Distance(void)
{
    //发送起始信号,Trig引脚输出12us的高电平脉冲
    GPIO_SetBits(US100_TRIG_PORT, US100_TRIG_PIN);
    delay_us(12);

    while(GPIO_ReadInputDataBit(US100_ECHO_PORT, US100_ECHO_PIN) == 0);

    //等待echo输出高电平,然后定时器计时
    TIM_Cmd(TIM14, ENABLE);
    while(GPIO_ReadInputDataBit(US100_ECHO_PORT, US100_ECHO_PIN) == 1);
    //停止定时器计时
    TIM_Cmd(TIM14, DISABLE);
    //计算距离
    uint16_t distance = TIM_GetCounter(TIM14) / 58;
    TIM_SetCounter(TIM14, 0);
    return distance;
}

