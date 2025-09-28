#ifndef __UART_H__
#define __UART_H__

#include <stdio.h>
#include "basicperiph.h"

void Uart1Init(u32 baudrate);
void UsartSendDatas(USART_TypeDef *USARTx,s8 *datas,u32 len);


#endif

