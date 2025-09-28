#include "motor.h"
#include "uart.h"

//设置左前直流电机正极输出电平
void CarSetLFa(unsigned char val)
{
    LFa = val;
}

//设置左前直流电机负极输出电平
void CarSetLFb(unsigned char val)
{
    LFb = val;
}

//设置右前直流电机正极输出电平
void CarSetRFa(unsigned char val)
{
    RFa = val;
}

//设置右前直流电机负极输出电平
void CarSetRFb(unsigned char val)
{
    RFb = val;
}

//设置左后直流电机正极输出电平
void CarSetLBa(unsigned char val)
{
    LBa = val;
}

//设置左后直流电机负极输出电平
void CarSetLBb(unsigned char val)
{
    LBb = val;
}

//设置右后直流电机正极输出电平
void CarSetRBa(unsigned char val)
{
    RBa = val;
}

//设置右后直流电机负极输出电平
void CarSetRBb(unsigned char val)
{
    RBb = val;
}

//小车前进
void CarGoStraight(void)
{
    CarSetLFa(1);
    CarSetLFb(0);   //左前前进
    CarSetRFa(1);
    CarSetRFb(0);   //右前前进
    
    CarSetLBa(1);
    CarSetLBb(0);   //左后前进
    CarSetRBa(1);
    CarSetRBb(0);   //右后前进
}

//小车后退
void CarGoBack(void)
{
    CarSetLFa(0);
    CarSetLFb(1);   //左前后退
    CarSetRFa(0);
    CarSetRFb(1);   //右前后退
    
    CarSetLBa(0);
    CarSetLBb(1);   //左后后退
    CarSetRBa(0);
    CarSetRBb(1);   //右后后退
}

//小车左转
void CarTurnLeft(void)
{
    CarSetLFa(0);
    CarSetLFb(0);   //左前不动
    CarSetRFa(1);
    CarSetRFb(0);   //右前前进
    
    CarSetLBa(0);
    CarSetLBb(0);   //左后不动
    CarSetRBa(1);
    CarSetRBb(0);   //右后前进 
}

//小车右转
void CarTurnRight(void)
{
    CarSetLFa(1);
    CarSetLFb(0);   //左前前进
    CarSetRFa(0);
    CarSetRFb(0);   //右前不动
    
    CarSetLBa(1);
    CarSetLBb(0);   //左后前进
    CarSetRBa(0);
    CarSetRBb(0);   //右后不动
}

//小车左平移
void CarLeftTranslation(void)
{
    CarSetLFa(0);
    CarSetLFb(1);   //左前后退
    CarSetRFa(1);
    CarSetRFb(0);   //右前前进
    
    CarSetLBa(1);   
    CarSetLBb(0);   //左后前进
    CarSetRBa(0);
    CarSetRBb(1);   //右后后退
}

//小车右平移
void CarRightTranslation(void)
{
    CarSetLFa(1);
    CarSetLFb(0);   //左前前进
    CarSetRFa(0);
    CarSetRFb(1);   //右前后退
    
    CarSetLBa(0);
    CarSetLBb(1);   //左后后退
    CarSetRBa(1);
    CarSetRBb(0);   //右后前进 
}

//小车原地左转掉头
void CarTurnLeftInPlace(void)
{
    CarSetLFa(0);
    CarSetLFb(1);   //左前后退
    CarSetRFa(1);
    CarSetRFb(0);   //右前前进
    
    CarSetLBa(0);   
    CarSetLBb(1);   //左后后退
    CarSetRBa(1);
    CarSetRBb(0);   //右后前进
}

//小车原地右转掉头
void CarTurnRightInPlace(void)
{
    CarSetLFa(1);
    CarSetLFb(0);   //左前前进
    CarSetRFa(0);
    CarSetRFb(1);   //右前后退
    
    CarSetLBa(1);   
    CarSetLBb(0);   //左后前进
    CarSetRBa(0);
    CarSetRBb(1);   //右后后退
}

//小车左前
void CarLeftFront(void)
{
    CarSetLFa(0);
    CarSetLFb(0);   //左前不转
    CarSetRFa(1);
    CarSetRFb(0);   //右前前进
    
    CarSetLBa(1);   
    CarSetLBb(0);   //左后前进
    CarSetRBa(0);
    CarSetRBb(0);   //右后不转
}

//小车右前
void CarRightFront(void)
{
    CarSetLFa(1);
    CarSetLFb(0);   //左前前进
    CarSetRFa(0);
    CarSetRFb(0);   //右前不转
    
    CarSetLBa(0);   
    CarSetLBb(0);   //左后不转
    CarSetRBa(1);
    CarSetRBb(0);   //右后前进
}

//小车左后
void CarLeftRear(void)
{
    CarSetLFa(0);
    CarSetLFb(1);   //左前后退
    CarSetRFa(0);
    CarSetRFb(0);   //右前不转
    
    CarSetLBa(0);   
    CarSetLBb(0);   //左后不转
    CarSetRBa(0);
    CarSetRBb(1);   //右后后退
}

//小车右后
void CarRightRear(void)
{
    CarSetLFa(0);
    CarSetLFb(0);   //左前不转
    CarSetRFa(0);
    CarSetRFb(1);   //右前后退
    
    CarSetLBa(0);   
    CarSetLBb(1);   //左后后退
    CarSetRBa(0);
    CarSetRBb(0);   //右后不转
}

//小车绕前轴中心左转
void CarTurnLeftAroundFront(void)
{
    CarSetLFa(0);
    CarSetLFb(0);   //左前不转
    CarSetRFa(0);
    CarSetRFb(0);   //右前不转
    
    CarSetLBa(0);   
    CarSetLBb(1);   //左后后退
    CarSetRBa(1);
    CarSetRBb(0);   //右后前进
}

//小车绕前轴中心右转
void CarTurnRightAroundFront(void)
{
    CarSetLFa(0);
    CarSetLFb(0);   //左前不转
    CarSetRFa(0);
    CarSetRFb(0);   //右前不转
    
    CarSetLBa(1);   
    CarSetLBb(0);   //左后前进
    CarSetRBa(0);
    CarSetRBb(1);   //右后后退
}

//小车绕后轴中心左转
void CarTurnLeftAroundRear(void)
{
    CarSetLFa(0);
    CarSetLFb(1);   //左前后退
    CarSetRFa(1);
    CarSetRFb(0);   //右前前进
    
    CarSetLBa(0);   
    CarSetLBb(0);   //左后不转
    CarSetRBa(0);
    CarSetRBb(0);   //右后不转
}

//小车绕后轴中心右转
void CarTurnRightAroundRear(void)
{
    CarSetLFa(1);
    CarSetLFb(0);   //左前前进
    CarSetRFa(0);
    CarSetRFb(1);   //右前后退
    
    CarSetLBa(0);   
    CarSetLBb(0);   //左后不转
    CarSetRBa(0);
    CarSetRBb(0);   //右后不转
}

//小车停止
void CarStop(void)
{
    CarSetLFa(0);
    CarSetLFb(0);   //左前停止
    CarSetRFa(0);
    CarSetRFb(0);   //右前停止
    
    CarSetLBa(0);   
    CarSetLBb(0);   //左后停止
    CarSetRBa(0);
    CarSetRBb(0);   //右后停止
}

//蓝牙远程控制小车
void Car_BlueToothControl(void)
{
    while(1)
    {
        switch(RemoteData)
        {
            case 0x01:
                CarLeftFront();             //左前
                break;
            case 0x02:
                CarGoStraight();            //前进
                break;
            case 0x03:
                CarRightFront();            //右前
                break;
            case 0x04:
                CarLeftTranslation();       //左平移
                break;
            case 0x05:
                CarTurnLeftInPlace();       //原地左转掉头
                break;
            case 0x06:
                CarRightTranslation();      //右平移
                break;
            case 0x07:
                CarLeftRear();              //左后
                break;
            case 0x08:
                CarTurnRightInPlace();      //原地右转掉头
                break;
            case 0x09:
                CarRightRear();             //右后
                break;
            case 0x0A:
                CarTurnLeftAroundFront();   //绕前轴中心左转
                break;
            case 0x0B:
                CarGoBack();                //后退
                break;
            case 0x0C:
                CarTurnRightAroundFront();  //绕前轴中心右转
                break;
            case 0x88:
                CarStop();                  //停止
                break;
        }
    }
}

/*
    CoordinateConvert:将数字字符串转换成整型
*/
int CoordinateConvert(char *str)
{
    int result = 0;
    int sign = 1;
    //处理符号
    if(*str == '-') 
    {
        sign = -1;
        str++;
    }
    
    //转换数字
    while(*str != '\0') 
    {
        if(*str >= '0' && *str <= '9') 
        {
            result = result * 10 + (*str - '0');
            str++;
        } 
        else 
        {
            break;
        }
    }
    return sign * result;
}

/*
    Car_ColorTracking:小车色块追踪
*/
void Car_ColorTracking(int x)       //OpenMV采用QVGA分辨率320x240
{
    if(x > 160 && x < 320)      //色块在小车的右侧
    {
        CarTurnRight(); 
    }
    else if(x > 0 && x < 160)   //色块在小车的左侧
    {
        CarTurnLeft(); 
    }
    else
    {
        CarStop();
    }
}

