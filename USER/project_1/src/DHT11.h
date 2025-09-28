#ifndef __DHT11_H__
#define __DHT11_H__

#include "stm32f4xx.h"
#include "basicperiph.h"
#include "../SYSTEM/delay.h"

//DHT11的数据线
#define DHT11DATACLKGRP	RCC_AHB1Periph_GPIOG
#define DHT11DATAGRP	GPIOG
#define DHT11DATAPIN	GPIO_Pin_9

//DHT11数据线模式
#define DHT11DATAIN		GPIO_Mode_IN
#define DHT11DATAOUT	GPIO_Mode_OUT

void DHT11DataInit(GPIOMode_TypeDef mode);
void DHT11GetDatas(void);


#endif

