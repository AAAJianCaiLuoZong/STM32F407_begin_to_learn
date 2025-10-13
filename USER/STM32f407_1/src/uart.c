#include "uart.h"

//用来保存US100发送过来的串口
u8 US100Datas[2] = {0};
//用来保存US100发送过来的字节数
u8 US100DataNum  = 0;  

/*****************************************************************************
*	Uart1Init：串口1初始化函数(用于开发板和设备之间的通信)
*		@baudrate		指定波特率
*		USART1_TX:PA9
*		USART1_RX:PA10
*****************************************************************************/
void Uart1Init(u32 baudrate)
{
	//1.配置GPIO
	//1.1 使能GPIO分组时钟
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA,ENABLE);

	//1.2 初始化GPIO
	GPIO_InitTypeDef g;
	g.GPIO_Mode		= GPIO_Mode_AF;	//复用功能
	g.GPIO_OType	= GPIO_OType_PP;
	g.GPIO_Pin		= GPIO_Pin_9 | GPIO_Pin_10;
	g.GPIO_PuPd		= GPIO_PuPd_NOPULL;
	g.GPIO_Speed	= GPIO_Speed_100MHz;
	GPIO_Init(GPIOA,&g);

	//1.3 指定GPIO复用功能
	GPIO_PinAFConfig(GPIOA,GPIO_PinSource9,GPIO_AF_USART1);
	GPIO_PinAFConfig(GPIOA,GPIO_PinSource10,GPIO_AF_USART1);

	//2.配置串口
	//2.1 使能串口时钟
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1,ENABLE);

	//2.2 初始化串口
	USART_InitTypeDef u;
	u.USART_BaudRate		= baudrate;	//波特率
	u.USART_HardwareFlowControl	= USART_HardwareFlowControl_None;	//不使用硬件流控
	u.USART_Mode			= USART_Mode_Rx | USART_Mode_Tx;	//收发模式
	u.USART_Parity			= USART_Parity_No;		//不采用奇偶校验
	u.USART_StopBits		= USART_StopBits_1;		//停止位1位
	u.USART_WordLength		= USART_WordLength_8b;	//8位数据位
	USART_Init(USART1,&u);

	//3.配置中断
	//3.1 指定引发串口中断的原因
	USART_ITConfig(USART1,USART_IT_RXNE,ENABLE);	//当RXNE==1时触发串口中断

	//3.2 配置NVIC
	NVIC_InitTypeDef n;
	n.NVIC_IRQChannel		= USART1_IRQn;
	n.NVIC_IRQChannelCmd	= ENABLE;
	n.NVIC_IRQChannelPreemptionPriority	= 2;
	n.NVIC_IRQChannelSubPriority		= 2;
	NVIC_Init(&n);

	//4.使能串口
	USART_Cmd(USART1,ENABLE);
}	

/*****************************************************************************
*	Uart2Init：串口2初始化函数(用于超声波测距模块US100)
*		@baudrate		指定波特率
*		USART2_TX:PB5
*		USART2_RX:PB6
*****************************************************************************/
void Uart2Init(u32 baudrate)
{
	//1.配置GPIO
	//1.1 使能GPIO分组时钟
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA,ENABLE);

	//1.2 初始化GPIO
	GPIO_InitTypeDef g;
	g.GPIO_Mode		= GPIO_Mode_AF;	//复用功能
	g.GPIO_OType	= GPIO_OType_PP;
	g.GPIO_Pin		= GPIO_Pin_5 | GPIO_Pin_6;
	g.GPIO_PuPd		= GPIO_PuPd_NOPULL;
	g.GPIO_Speed	= GPIO_Speed_100MHz;
	GPIO_Init(GPIOB,&g);

	//1.3 指定GPIO复用功能
	GPIO_PinAFConfig(GPIOB,GPIO_PinSource5,GPIO_AF_USART2);
	GPIO_PinAFConfig(GPIOB,GPIO_PinSource6,GPIO_AF_USART2);

	//2.配置串口
	//2.1 使能串口时钟
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART2,ENABLE);

	//2.2 初始化串口
	USART_InitTypeDef u;
	u.USART_BaudRate		= baudrate;	//波特率
	u.USART_HardwareFlowControl	= USART_HardwareFlowControl_None;	//不使用硬件流控
	u.USART_Mode			= USART_Mode_Rx | USART_Mode_Tx;	//收发模式
	u.USART_Parity			= USART_Parity_No;		//不采用奇偶校验
	u.USART_StopBits		= USART_StopBits_1;		//停止位1位
	u.USART_WordLength		= USART_WordLength_8b;	//8位数据位
	USART_Init(USART1,&u);

	//3.配置中断
	//3.1 指定引发串口中断的原因
	USART_ITConfig(USART1,USART_IT_RXNE,ENABLE);	//当RXNE==1时触发串口中断

	//3.2 配置NVIC
	NVIC_InitTypeDef n;
	n.NVIC_IRQChannel		= USART1_IRQn;
	n.NVIC_IRQChannelCmd	= ENABLE;
	n.NVIC_IRQChannelPreemptionPriority	= 2;
	n.NVIC_IRQChannelSubPriority		= 2;
	NVIC_Init(&n);

	//4.使能串口
	USART_Cmd(USART1,ENABLE);
}	

/*****************************************************************************
*	Uart3Init：串口3初始化函数
*		@baudrate		指定波特率
*		USART3_TX:PB10
*		USART3_RX:PB11
*****************************************************************************/
void Uart3Init(u32 baudrate)
{
	//1.配置GPIO
	//1.1 使能GPIO分组时钟
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOB,ENABLE);

	//1.2 初始化GPIO
	GPIO_InitTypeDef g;
	g.GPIO_Mode		= GPIO_Mode_AF;	//复用功能
	g.GPIO_OType	= GPIO_OType_PP;
	g.GPIO_Pin		= GPIO_Pin_10 | GPIO_Pin_11;
	g.GPIO_PuPd		= GPIO_PuPd_NOPULL;
	g.GPIO_Speed	= GPIO_Speed_100MHz;
	GPIO_Init(GPIOB,&g);

	//1.3 指定GPIO复用功能
	GPIO_PinAFConfig(GPIOB,GPIO_PinSource10,GPIO_AF_USART3);
	GPIO_PinAFConfig(GPIOB,GPIO_PinSource11,GPIO_AF_USART3);

	//2.配置串口
	//2.1 使能串口时钟
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART3,ENABLE);

	//2.2 初始化串口
	USART_InitTypeDef u;
	u.USART_BaudRate		= baudrate;	//波特率
	u.USART_HardwareFlowControl	= USART_HardwareFlowControl_None;	//不使用硬件流控
	u.USART_Mode			= USART_Mode_Rx | USART_Mode_Tx;	//收发模式
	u.USART_Parity			= USART_Parity_No;		//不采用奇偶校验
	u.USART_StopBits		= USART_StopBits_1;		//停止位1位
	u.USART_WordLength		= USART_WordLength_8b;	//8位数据位
	USART_Init(USART3,&u);

	//3.配置中断
	//3.1 指定引发串口中断的原因
	USART_ITConfig(USART3,USART_IT_RXNE,ENABLE);	//当RXNE==1时触发串口中断

	//3.2 配置NVIC
	NVIC_InitTypeDef n;
	n.NVIC_IRQChannel		= USART3_IRQn;
	n.NVIC_IRQChannelCmd	= ENABLE;
	n.NVIC_IRQChannelPreemptionPriority	= 2;
	n.NVIC_IRQChannelSubPriority		= 2;
	NVIC_Init(&n);

	//4.使能串口
	USART_Cmd(USART3,ENABLE);
}

/*****************************************************************************
*	UsartSendDatas：通过指定的串口发送多字节数据
*		@USARTx		指定串口，可选：USART1/USART2/USART3/UART4/UART5/USART6
*		@datas		指定要发送的数据
*		@len		指定要发送的字节数
*****************************************************************************/
void UsartSendDatas(USART_TypeDef *USARTx,s8 *datas,u32 len)
{
	for(int i = 0;i < len;i++)
	{
		//注意：发送数据之前，必须要确保TDR为空(TXE是否被设置)，如果没有，则不能发送下一个字节
		while(USART_GetFlagStatus(USARTx,USART_FLAG_TXE) == RESET);
		USART_SendData(USARTx,datas[i]);
	}
}

/*****************************************************************************
*	USART1_IRQHandler：串口1中断服务函数
*****************************************************************************/
void USART1_IRQHandler(void)
{
	//1.判断引发中断的原因
	if(USART_GetITStatus(USART1,USART_IT_RXNE) == SET)	//意味着RXNE被置1
	{
		//2.处理中断(接收数据)
		uint16_t data = USART_ReceiveData(USART1);
		if(data == 0)
		{
			InLedControl(INLED0,LEDON);
		}
		else if(data == 1)
		{
			InLedControl(INLED0,LEDOFF);
		}
		
		//3.清除中断标志位
		USART_ClearITPendingBit(USART1,USART_IT_RXNE);
	}
}

/*****************************************************************************
*	USART2_IRQHandler：串口2中断服务函数
*****************************************************************************/
void USART2_IRQHandler(void)
{
	//1.判断引发中断的原因
	if(USART_GetITStatus(USART2,USART_IT_RXNE) == SET)	//意味着RXNE被置1
	{
		//2.处理中断(接收数据)
		US100Datas[US100DataNum++] = USART_ReceiveData(USART2);

		//3.清除中断标志位
		USART_ClearITPendingBit(USART2,USART_IT_RXNE);
	}
}

//用来保存GY39的原始数据
u8 GY39Datas[30] = {0};
//记录GY39原始数据字节个数
u8 GY39DataNum = 0;

/*****************************************************************************
*	USART3_IRQHandler：串口3中断服务函数
*****************************************************************************/
void USART3_IRQHandler(void)
{
	//1.判断引发中断的原因
	if(USART_GetITStatus(USART3,USART_IT_RXNE) == SET)	//意味着RXNE被置1
	{
		#if 1	//GY39接收数据
		GY39Datas[GY39DataNum++] = USART_ReceiveData(USART3);
		#endif	
		
		#if 0	//蓝牙模块接收数据
		//2.处理中断(接收数据)
		u8 data = USART_ReceiveData(USART3);
		if(data == 0)
		{
			InLedControl(INLED0,LEDON);
		}
		else if(data == 1)
		{
			InLedControl(INLED0,LEDOFF);
		}
		#endif

		//3.清除中断标志位
		USART_ClearITPendingBit(USART3,USART_IT_RXNE);
	}
}

/*****************************************************************************
*	fputc：重写fputc函数以重定向printf输出到串口1
*****************************************************************************/
int fputc(int c,FILE *stream)
{
	USART_SendData(USART1,c & 0xFF);
	while(USART_GetFlagStatus(USART1,USART_FLAG_TXE) == RESET);
	return 0;
}

