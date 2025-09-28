#ifndef __BASICPERIPH_H__
#define __BASICPERIPH_H__

#include "stm32f4xx.h"
#include "delay.h"
#include "systick.h"

//RCC_AHB1ENR寄存器
#define RCC_AHB1ENR		*((volatile unsigned long *)(0x40023800 + 0x30))

#if 0
//GPIO组的基址
#define GPIOA_BASE		0x40020000
#define GPIOB_BASE		0x40020400
#define GPIOC_BASE		0x40020800
#define GPIOD_BASE		0x40020C00
#define GPIOE_BASE		0x40021000
#define GPIOF_BASE		0x40021400
#define GPIOG_BASE		0x40021800
#define GPIOH_BASE		0x40021C00
#define GPIOI_BASE		0x40022000
#endif

//GPIOF_MODER-GPIOF组的模式选择寄存器
#define GPIOF_MODER		*((volatile unsigned long *)(GPIOF_BASE + 0x00))

//GPIOF_OTYPER-GPIOF组的输出类型选择寄存器
#define GPIOF_OTYPER	*((volatile unsigned long *)(GPIOF_BASE + 0x04))

//GPIOF_OSPEEDR-GPIOF组的输出速率选择寄存器
#define GPIOF_OSPEEDR	*((volatile unsigned long *)(GPIOF_BASE + 0x08))

//GPIOF_PUPDR-GPIOF组的上下拉选择寄存器
#define GPIOF_PUPDR		*((volatile unsigned long *)(GPIOF_BASE + 0x0C))

//GPIOF_IDR-GPIOF组的输入数据寄存器
#define GPIOF_IDR		*((volatile unsigned long *)(GPIOF_BASE + 0x10))

//GPIOF_ODR-GPIOF组的输出数据寄存器
#define GPIOF_ODR		*((volatile unsigned long *)(GPIOF_BASE + 0x14))

//LED0灯亮
#define LED0_ON			(GPIOF_ODR &= ~(1 << 9))

//LED0灯灭
#define LED0_OFF		(GPIOF_ODR |= (1 << 9))

//内部LED灯的编号
#define INLED0	0
#define INLED1	1

//外部LED灯的编号
enum exlednum
{
	EXLED1 = 1,EXLED2,EXLED3,EXLED4,EXLED5,EXLED6,EXLED7,EXLED8	
};

//灯的控制命令
#define LEDON	0
#define LEDOFF	1

//内部LED灯的时钟组和GPIO组别、GPIO引脚编号
#define INLEDCLKGRP	RCC_AHB1Periph_GPIOF
#define INLED0GRP	GPIOF
#define INLED0PIN	GPIO_Pin_9
#define INLED1GRP	GPIOF
#define INLED1PIN	GPIO_Pin_10

//外部LED灯的时钟组和GPIO组别、GPIO引脚编号
#define EXLEDCLKGRP	RCC_AHB1Periph_GPIOD
#define EXLED1GRP	GPIOD
#define EXLED1PIN	GPIO_Pin_0
#define EXLED2GRP	GPIOD
#define EXLED2PIN	GPIO_Pin_1
#define EXLED3GRP	GPIOD
#define EXLED3PIN	GPIO_Pin_2
#define EXLED4GRP	GPIOD
#define EXLED4PIN	GPIO_Pin_3
#define EXLED5GRP	GPIOD
#define EXLED5PIN	GPIO_Pin_4
#define EXLED6GRP	GPIOD
#define EXLED6PIN	GPIO_Pin_5
#define EXLED7GRP	GPIOD
#define EXLED7PIN	GPIO_Pin_6
#define EXLED8GRP	GPIOD
#define EXLED8PIN	GPIO_Pin_7

//按键的时钟组和GPIO组别、GPIO引脚编号
#define KEYCLKGRP	(RCC_AHB1Periph_GPIOA | RCC_AHB1Periph_GPIOE)
#define KEYUPCLKGRP	RCC_AHB1Periph_GPIOA
#define KEYUPGRP	GPIOA
#define KEYUPPIN	GPIO_Pin_0
#define KEY0GRP		GPIOE
#define KEY0PIN		GPIO_Pin_4
#define KEY1GRP		GPIOE
#define KEY1PIN		GPIO_Pin_3
#define KEY2GRP		GPIOE
#define KEY2PIN		GPIO_Pin_2

//按键的状态
#define KEYUPUP		(GPIO_ReadInputDataBit(KEYUPGRP,KEYUPPIN) == 0)
#define KEYUPDOWN	(GPIO_ReadInputDataBit(KEYUPGRP,KEYUPPIN) == 1)
#define KEY0UP		(GPIO_ReadInputDataBit(KEY0GRP,KEY0PIN) == 1)
#define KEY0DOWN	(GPIO_ReadInputDataBit(KEY0GRP,KEY0PIN) == 0)
#define KEY1UP		(GPIO_ReadInputDataBit(KEY1GRP,KEY1PIN) == 1)
#define KEY1DOWN	(GPIO_ReadInputDataBit(KEY1GRP,KEY1PIN) == 0)
#define KEY2UP		(GPIO_ReadInputDataBit(KEY2GRP,KEY2PIN) == 1)
#define KEY2DOWN	(GPIO_ReadInputDataBit(KEY2GRP,KEY2PIN) == 0)

//蜂鸣器的时钟组和GPIO组别、GPIO引脚编号
#define BEEPCLKGRP	RCC_AHB1Periph_GPIOF
#define BEEPGRP		GPIOF
#define BEEPPIN		GPIO_Pin_8

//蜂鸣器控制
#define BEEPON		GPIO_SetBits(BEEPGRP,BEEPPIN)
#define BEEPOFF		GPIO_ResetBits(BEEPGRP,BEEPPIN)

void LedInitReg(void);
void InLedInit(void);
void InLedControl(int lednum,int ledcmd);
void ExLedInit(void);
void ExLedControl(int lednum,int ledcmd);
void HualaHualaLight(void);
void KeyInit(void);
void BeepInit(void);

#endif

