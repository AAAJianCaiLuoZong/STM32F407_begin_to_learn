#include "DHT11.h"

/*****************************************************************************
*	DHT11DataInit：DHT11	数据线初始化函数
*		@mode	指定DHT11的DATA线模式
*				DHT11DATAIN		与DHT11连接的GPIO口初始化为输入模式
*				DHT11DATAOUT	与DHT11连接的GPIO口初始化为输出模式
*****************************************************************************/
void DHT11DataInit(GPIOMode_TypeDef mode)
{
	//1.使能GPIO分组时钟
	RCC_AHB1PeriphClockCmd(DHT11DATACLKGRP,ENABLE);

	//2.初始化GPIO
	GPIO_InitTypeDef g;
	g.GPIO_OType	= GPIO_OType_PP;
	g.GPIO_Pin		= DHT11DATAPIN;
	g.GPIO_PuPd		= GPIO_PuPd_NOPULL;
	g.GPIO_Speed	= GPIO_Speed_100MHz;
	g.GPIO_Mode		= mode;
	GPIO_Init(DHT11DATAGRP,&g);
}

/*****************************************************************************
*	DHT11SetData：设置DHT11数据线的状态
*****************************************************************************/
static void DHT11SetData(u8 val)
{
	GPIO_WriteBit(DHT11DATAGRP,DHT11DATAPIN,(BitAction)val);
}

/*****************************************************************************
*	DHT11GetData：获取DHT11数据线的状态
*****************************************************************************/
static u8 DHT11GetData(void)
{
	return GPIO_ReadInputDataBit(DHT11DATAGRP,DHT11DATAPIN);
}

/*****************************************************************************
*	DHT11GetByte：获取DHT11发送过来的1个字节的数据
*****************************************************************************/
static u8 DHT11GetByte(void)
{
	u16 timeout = 0;
	u8 bitvalue = 0;
	u8 bytevalue = 0;
	for(int i = 0;i < 8;i++)		//每次接收一个bit,接收8次共1个字节
	{
		timeout = 2;
		while(!DHT11GetData() && timeout++);	//等待每个bit传输时最开始的低电平时隙结束
		
		delay_us(30);
		bitvalue = 0;
		if(DHT11GetData())			//接收当前bit
		{
			bitvalue = 1;
		}

		bytevalue <<= 1;			//将当前接收到的bit保存起来
		bytevalue |= bitvalue;

		timeout = 2;
		while(DHT11GetData() && timeout++);		//等待剩下的高电平时期结束
	}
    return bytevalue;
}

/*****************************************************************************
*	DHT11GetDatas：获取DHT11的温湿度数据
*****************************************************************************/
void DHT11GetDatas(void)
{
	/*1.MCU->DHT11发送起始信号,请求DHT11采集数据*/
	DHT11DataInit(DHT11DATAOUT);	//将数据线配置为输出模式
	DHT11SetData(1);				//将数据线拉高
	delay_us(5);						//等待DHT11收到空闲信号
	DHT11SetData(0);				//将数据线拉低:发送起始信号
	delay_ms(20);						//保持低电平20ms
	DHT11SetData(1);				//将数据线拉高:结束起始信号
	delay_us(40);						//保持高电平20-40us
	DHT11SetData(1);				//准备去接收DHT11的响应信号

	u16 timeout = 0;
	u8 data[5] = {0};
	/*2.DHT11->MCU发送温湿度数据*/
	DHT11DataInit(DHT11DATAIN);		//将数据线配置为输入模式
	if(!DHT11GetData())				//判断DHT11是否响应
	{
		InLedControl(INLED0,LEDON);	//指示灯1:代表DHT11响应
	
		timeout = 2;
		while(!DHT11GetData() && timeout++);	//等待DHT11低电平响应结束

		timeout = 2;
		while(DHT11GetData() && timeout++);		//等待DHT11高电平时期结束

		data[0] = DHT11GetByte();				//获取湿度整数
		data[1] = DHT11GetByte();				//获取湿度小数
		data[2] = DHT11GetByte();				//获取温度整数
		data[3] = DHT11GetByte();				//获取温度小数
		data[4] = DHT11GetByte();				//获取校验和

		DHT11DataInit(DHT11DATAOUT);	//将数据线配置为输出模式
		DHT11SetData(1);				//将DATA线拉高(总线空闲)
		
		if((data[0] + data[1] + data[2] + data[3]) % 256 == data[4])	//进行校验
		{
			InLedControl(INLED1,LEDON);			//指示灯2:代表校验成功

			/*处理数据*/
			for(int i = 0;i < 8;i++)
			{
				if(data[0] & (1 << i))
				{
					ExLedControl(i,LEDON);
				}
			}
		}
	}
}

