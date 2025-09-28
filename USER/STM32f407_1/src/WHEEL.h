#ifndef __INTERRUPT_H__
#define __INTERRUPT_H__

#include "stm32f4xx.h"


void WHEEL_Init(void);

void LFWheel_PP_run(unsigned char val);  //左前电机正极输出电平
void LFWheel_NP_run(unsigned char val);  //左前电机负极输出电平
void RFWheel_PP_run(unsigned char val);  //右前电机正极输出电平
void RFWheel_NP_run(unsigned char val);  //右前电机负极输出电平
void LBWheel_PP_run(unsigned char val);  //左后电机正极输出电平
void LBWheel_NP_run(unsigned char val);  //左后电机负极输出电平
void RBWheel_PP_run(unsigned char val);  //右后电机正极输出电平
void RBWheel_NP_run(unsigned char val);  //右后电机负极输出电平


void RBWheel_Advance(void);//右后前进
void RBWheel_Back(void);//右后后退
void RFWheel_Advance(void);//右前前进
void RFWheel_Back(void);//右前后退
void LBWheel_Advance(void);//左后前进
void LBWheel_Back(void);//左后后退
void LFWheel_Advance(void);//左前前进
void LFWheel_Back(void);//左前后退

void LFWheel_Stop(void);//左前停止
void RFWheel_Stop(void);//右前停止
void LBWheel_Stop(void);//左后停止
void RBWheel_Stop(void);//右后停止



void Car_Wheel_Advance(void);//车前进
void Car_Wheel_Back(void);//车后退
void Car_Wheel_Stop(void);//车停止
void Car_Wheel_ShiftLeft(void);//车左移
void Car_Wheel_ShiftRight(void);//车右移
void Car_Wheel_Turnleft(void);//车左转
void Car_Wheel_Turnright(void);//车右转
void Car_Wheel_LeftFront(void);//车左前
void Car_Wheel_RightFront(void);//车右前
void Car_Wheel_LeftBack(void);//车左后
void Car_Wheel_RightBack(void);//车右后
void Car_Wheel_EPTurnLeft(void);//车前轴左转
void Car_Wheel_EPTurnRight(void);//车前轴右转
void Car_Wheel_BSTurnLeft(void);//车后轴左转
void Car_Wheel_BSTurnRight(void);//车后轴右转


#endif