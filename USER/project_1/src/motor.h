#ifndef __MOTOR_H__
#define __MOTOR_H__

#include "stm32f4xx.h"

//直流电机控制引脚
//L:Left F:Front R:Right B:Back a:正极 b:负极
// sbit LFa = P0^6;        //左前电机正极
// sbit LFb = P0^7;        //左前电机负极
// sbit LBa = P0^2;        //左后电机正极
// sbit LBb = P0^3;        //左后电机负极
// sbit RFa = P0^4;        //右前电机正极
// sbit RFb = P0^5;        //右前电机负极
// sbit RBa = P0^0;        //右后电机正极
// sbit RBb = P0^1;        //右后电机负极

void CarSetLFa(unsigned char val);      //设置左前直流电机正极输出电平
void CarSetLFb(unsigned char val);      //设置左前直流电机负极输出电平
void CarSetRFa(unsigned char val);      //设置右前直流电机正极输出电平
void CarSetRFb(unsigned char val);      //设置右前直流电机负极输出电平
void CarSetLBa(unsigned char val);      //设置左后直流电机正极输出电平
void CarSetLBb(unsigned char val);      //设置左后直流电机负极输出电平
void CarSetRBa(unsigned char val);      //设置右后直流电机正极输出电平
void CarSetRBb(unsigned char val);      //设置右后直流电机负极输出电平

void CarGoStraight(void);               //小车前进
void CarGoBack(void);                   //小车后退
void CarTurnLeft(void);                 //小车左转
void CarTurnRight(void);                //小车右转
void CarLeftTranslation(void);          //小车左平移
void CarRightTranslation(void);         //小车右平移
void CarTurnLeftInPlace(void);          //小车原地左转掉头
void CarTurnRightInPlace(void);         //小车原地右转掉头
void CarLeftFront(void);                //小车左前
void CarRightFront(void);               //小车右前
void CarLeftRear(void);                 //小车左后
void CarRightRear(void);                //小车右后
void CarTurnLeftAroundFront(void);      //小车绕前轴中心左转
void CarTurnRightAroundFront(void);     //小车绕前轴中心右转
void CarTurnLeftAroundRear(void);       //小车绕后轴中心左转
void CarTurnRightAroundRear(void);      //小车绕后轴中心右转
void CarStop(void);                     //小车停止

void Car_BlueToothControl(void);        //蓝牙远程控制小车

int CoordinateConvert(char *str);       //将数字字符串转换成整型
void Car_ColorTracking(int x);          //小车色块追踪

#endif

