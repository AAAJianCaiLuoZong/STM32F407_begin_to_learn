#ifndef __US_100_H__
#define __US_100_H__


#include "stm32f4xx.h"
#include "delay.h"

// Trig引脚用于发送触发信号，Echo引脚用于接收回响信号
#define US100_TRIG_PORT         GPIOB           // Trig引脚端口
#define US100_TRIG_PIN          GPIO_Pin_5      // Trig引脚号
#define US100_ECHO_PORT         GPIOB           // Echo引脚端口
#define US100_ECHO_PIN          GPIO_Pin_6      // Echo引脚号
#define US100_TRIG_CLK          RCC_AHB1Periph_GPIOB  // Trig引脚时钟
#define US100_ECHO_CLK          RCC_AHB1Periph_GPIOB  // Echo引脚时钟



void US100_Init(void);              // US-100传感器初始化函数

void TIM14_init(void);               // TIM14定时器初始化函数

uint16_t US100_Get_Distance(void);  // 获取距离值函数

#endif
