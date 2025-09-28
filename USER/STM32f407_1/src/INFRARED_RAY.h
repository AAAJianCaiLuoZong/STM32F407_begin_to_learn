#ifndef __INFRARED_RAY_H__
#define __INFRARED_RAY_H__

#include "stm32f4xx.h"
#include "WHEEL.h"
#include "basicperiph.h"

#define Lower_right_side  GPIO_ReadInputDataBit(GPIOE, GPIO_Pin_13)     //左下侧
#define Lower_left_side GPIO_ReadInputDataBit(GPIOE, GPIO_Pin_15)       //右下侧
#define Upper_right_side GPIO_ReadInputDataBit(GPIOE, GPIO_Pin_12)      //右上侧
#define Upper_left_side GPIO_ReadInputDataBit(GPIOE, GPIO_Pin_14)      //左上侧

// 初始化红外传感器
void Infrared_Ray_Init(void);
// 红外传感器检测并找到路径
void Infrared_Ray_Find_Way(void);



#endif