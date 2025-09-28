#include "uart.h"

/*****************************************************************************
*	Uart1Init：串口1初始化函数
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
*	fputc：重写fputc函数以重定向printf输出到串口1
*****************************************************************************/
int fputc(int c,FILE *stream)
{
	USART_SendData(USART1,c & 0xFF);
	while(USART_GetFlagStatus(USART1,USART_FLAG_TXE) == RESET);
	return 0;
}

