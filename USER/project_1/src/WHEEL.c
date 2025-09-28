#include "WHEEL.h"


void WHEEL_Init(void)
{
    //使能分组时钟 
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOF,ENABLE);

    //初始化GPIO
    GPIO_InitTypeDef g;
    g.GPIO_Mode		= GPIO_Mode_OUT;	//输出模式
    g.GPIO_OType	= GPIO_OType_PP;	//推挽
    g.GPIO_Pin		= GPIO_Pin_0 |  GPIO_Pin_1 | GPIO_Pin_2 | GPIO_Pin_3 | GPIO_Pin_4 | GPIO_Pin_5 | GPIO_Pin_6 | GPIO_Pin_7;
    g.GPIO_PuPd		= GPIO_PuPd_NOPULL;	//悬空
    g.GPIO_Speed	= GPIO_Speed_100MHz;
    GPIO_Init(GPIOF,&g);
    LFWheel_PP_run(0);
    LFWheel_NP_run(0);
    RFWheel_PP_run(0);
    RFWheel_NP_run(0); 
    LBWheel_PP_run(0);
    LBWheel_NP_run(0);
    RBWheel_PP_run(0);
    RBWheel_NP_run(0);
}

void RBWheel_PP_run(unsigned char val)  //右后电机正极输出电平
{
    GPIO_WriteBit(GPIOF,GPIO_Pin_0,(BitAction)val);
}
void RBWheel_NP_run(unsigned char val)  //右后电机负极输出电平
{
    GPIO_WriteBit(GPIOF,GPIO_Pin_1,(BitAction)val);
}
void LBWheel_PP_run(unsigned char val)  //左后电机正极输出电平
{
    GPIO_WriteBit(GPIOF,GPIO_Pin_2,(BitAction)val);
}
void LBWheel_NP_run(unsigned char val)  //左后电机负极输出电平
{
    GPIO_WriteBit(GPIOF,GPIO_Pin_3,(BitAction)val);
}
void RFWheel_PP_run(unsigned char val)  //右前电机正极输出电平
{
    GPIO_WriteBit(GPIOF,GPIO_Pin_4,(BitAction)val);
}
void RFWheel_NP_run(unsigned char val)  //右前电机负极输出电平
{
    GPIO_WriteBit(GPIOF,GPIO_Pin_5,(BitAction)val);
}
void LFWheel_PP_run(unsigned char val)  //左前电机正极输出电平
{
    GPIO_WriteBit(GPIOF,GPIO_Pin_6,(BitAction)val);
}
void LFWheel_NP_run(unsigned char val)  //左前电机负极输出电平
{
    GPIO_WriteBit(GPIOF,GPIO_Pin_7,(BitAction)val);
}
void LFWheel_Advance(void)//左前前进
{
    LFWheel_PP_run(0);
    LFWheel_NP_run(1);
}
void LFWheel_Back(void)//左前后退
{
    LFWheel_PP_run(1);
    LFWheel_NP_run(0);
}
void LFWheel_Stop(void)//左前停止
{
    LFWheel_PP_run(0);
    LFWheel_NP_run(0);
}
void RFWheel_Advance(void)//右前前进
{
    RFWheel_PP_run(0);
    RFWheel_NP_run(1);
}

void RFWheel_Back(void)//右前后退
{
    RFWheel_PP_run(1);
    RFWheel_NP_run(0);
}
void RFWheel_Stop(void)//右前停止
{
    RFWheel_PP_run(0);
    RFWheel_NP_run(0);
}

void LBWheel_Advance(void)//左后前进
{
    LBWheel_PP_run(0);
    LBWheel_NP_run(1);
}
void LBWheel_Back(void)//左后后退
{
    LBWheel_PP_run(1);
    LBWheel_NP_run(0);
}
void LBWheel_Stop(void)//左后停止
{
    LBWheel_PP_run(0);
    LBWheel_NP_run(0);
}

void RBWheel_Advance(void)//右后前进
{
    RBWheel_PP_run(1);
    RBWheel_NP_run(0);
    
}
void RBWheel_Back(void)//右后后退
{
    RBWheel_PP_run(0);
    RBWheel_NP_run(1);
}
void RBWheel_Stop(void)//右后停止
{
    RBWheel_PP_run(0);
    RBWheel_NP_run(0);
}

/***********************************************************************
 * 车辆移动控制
 * 前进
 * 后退
 * 停止
 * 左移
 * 右移
 * 左转
 * 右转
 * 左前
 * 右前
 * 左后
 * 右后
 * 绕前轴左转
 * 绕前轴右转
 * 绕后轴左转
 * 绕后轴右转
 */
void Car_Wheel_Advance(void)//车前进
{
    LFWheel_Advance();
    RFWheel_Advance();
    LBWheel_Advance();
    RBWheel_Advance();
}
void Car_Wheel_Back(void)//车后退
{
    LFWheel_Back();
    RFWheel_Back();
    LBWheel_Back();
    RBWheel_Back();
}
void Car_Wheel_Stop(void)//车停止
{
    LFWheel_Stop();
    RFWheel_Stop();
    LBWheel_Stop();
    RBWheel_Stop();
}
void Car_Wheel_ShiftLeft(void)//车左移
{
    LFWheel_Advance();
    RFWheel_Back();
    LBWheel_Back();
    RBWheel_Advance();
}
void Car_Wheel_ShiftRight(void)//车右移
{
    LFWheel_Back();
    RFWheel_Advance();
    LBWheel_Advance();
    RBWheel_Back();
}

void Car_Wheel_Turnleft(void)//车左转
{
    LFWheel_Back();
    RFWheel_Advance();
    LBWheel_Back();
    RBWheel_Advance();
}
void Car_Wheel_Turnright(void)//车右转
{
    LFWheel_Advance();
    RFWheel_Back();
    LBWheel_Advance();
    RBWheel_Back();
}
void Car_Wheel_LeftFront(void)//车左前
{
    RFWheel_Advance();
    LBWheel_Advance();
    LFWheel_Stop();
    RBWheel_Stop();
}
void Car_Wheel_RightFront(void)//车右前
{
    LFWheel_Advance();
    RBWheel_Advance();
    RFWheel_Stop();
    LBWheel_Stop();
}
void Car_Wheel_LeftBack(void)//车左后
{
    LFWheel_Back();
    RBWheel_Back();
    RFWheel_Stop();
    LBWheel_Stop();
}
//车右后
void Car_Wheel_RightBack(void)
{
    RFWheel_Back();
    LBWheel_Back();
    LFWheel_Stop();
    RBWheel_Stop();
}
//绕前轴左转
void Car_Wheel_EPTurnLeft(void)
{
    LFWheel_Stop();
    RFWheel_Stop();
    LBWheel_Back();
    RBWheel_Advance();
}
//绕前轴右转
void Car_Wheel_EPTurnRight(void)
{
    LFWheel_Stop();
    RFWheel_Stop();
    LBWheel_Advance();
    RBWheel_Back();
}
//绕后轴左转
void Car_Wheel_BSTurnLeft(void)
{
    LFWheel_Back();
    RFWheel_Advance();
    LBWheel_Stop();
    RBWheel_Stop();
}
//绕后轴右转
void Car_Wheel_BSTurnRight(void)
{
    LFWheel_Advance();
    RFWheel_Back();
    LBWheel_Stop();
    RBWheel_Stop();
}
