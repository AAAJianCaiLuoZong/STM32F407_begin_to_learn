#ifndef __GY39_H__
#define __GY39_H__

#include "uart.h"
s8 GY39FindFrammeHead(void);
void GY39GetDatas(void);
u8 GY39CheckSum(s8 index,u8 num);


#endif