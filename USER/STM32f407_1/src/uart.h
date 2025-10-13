#ifndef __UART_H__
#define __UART_H__

#include <stdio.h>
#include "basicperiph.h"

//用来保存US100发送过来的串口
extern u8 US100Datas[2];
//用来保存US100发送过来的字节数
extern u8 US100DataNum;

//用来保存GY39的原始数据
extern u8 GY39Datas[30];
//记录GY39原始数据字节个数
extern u8 GY39DataNum;

void Uart1Init(u32 baudrate);
void UsartSendDatas(USART_TypeDef *USARTx,s8 *datas,u32 len);
void Uart2Init(u32 baudrate);
void Uart3Init(u32 baudrate);

#endif

