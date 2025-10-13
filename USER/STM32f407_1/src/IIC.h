#ifndef __IIC_H__
#define __IIC_H__

#include "stm32f4xx.h"


#define SCL PCout(6)	//SCL线连接到PC6
#define SDA PCout(7)	//SDA线连接到PC7

//模拟IIC总线的操作函数start,stop,sendByte,recvByte
void IICGenerateStart(void);
void IICGenerateStop(void);
u8 IICSendByte(u8 data);
u8 IICRecvByte(void);
u8 IICSendDatas(u8 addr,u8 *datas,u32 len);



//IIC1初始化
void IIC1Init(void);


#endif
