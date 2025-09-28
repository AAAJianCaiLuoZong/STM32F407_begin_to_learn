#include "INFRARED_RAY.h"



void Infrared_Ray_Init(void)
{
    //使能分组时钟 
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOE,ENABLE);

    //初始化GPIO
    GPIO_InitTypeDef g;
    g.GPIO_Mode = GPIO_Mode_IN;             //输入模式
    g.GPIO_OType = GPIO_OType_PP;           //推挽输出
    g.GPIO_Pin = GPIO_Pin_13 | GPIO_Pin_15;
    g.GPIO_PuPd = GPIO_PuPd_NOPULL;             //上拉
    g.GPIO_Speed = GPIO_Speed_100MHz;
    GPIO_Init(GPIOE,&g);

}

// 红外传感器检测并找到路径
void Infrared_Ray_Find_Way(void)
{
    if(Lower_left_side == 0 && Lower_right_side == 0)
    {
        // 没有检测到路迹，前进
        Car_Wheel_Advance();
        if(Upper_left_side == 1 && Upper_right_side == 1)
            {
                //没有检测到障碍物
                Car_Wheel_Advance();
            }
            else if(Upper_left_side == 0 || Upper_right_side == 1)
            {
                // 左侧上传感器检测到障碍物，右移
                Car_Wheel_ShiftRight();
            }
            else if(Upper_left_side == 1 || Upper_right_side == 0)
            {
                // 右侧上传感器检测到障碍物，左移
                Car_Wheel_ShiftLeft();
            }
            else
            {
                // 两个传感器都检测到障碍物，后退
                Car_Wheel_Back();
                // 避免后退时继续检测到障碍物，等待一段时间
                delay_ms(1000);
                Car_Wheel_BSTurnRight();
                // 避免后退后继续检测到障碍物，等待一段时间
                delay_ms(1000);
            }
    } 
    else if(Lower_left_side == 1 && Lower_right_side == 0)
    {
        // 左侧下传感器检测到路迹，左转
        
        Car_Wheel_Turnleft();
    }
    else if(Lower_left_side == 0 && Lower_right_side == 1)
    {
        // 右侧下传感器检测到路迹，右转
        
        Car_Wheel_Turnright();
    }
    else if(Lower_left_side == 1 && Lower_right_side == 1)
    {
        // 两个传感器都检测到路迹，停止
        Car_Wheel_Stop();
    }
    
}

