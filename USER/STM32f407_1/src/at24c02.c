#include "at24c02.h"

/*****************************************************************************
*	IIC1Init：初始化I2C1控制器
*		I2C1_SCL : PB8
*		I2C1_SDA : PB9
*****************************************************************************/
void IIC1Init(void)
{
    //1.配置GPIO
    //1.1 使能GPIO分组时钟
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOB,ENABLE);

    //1.2 初始化GPIO
    GPIO_InitTyppeDef g;
    g.GPIO_Mode     = GPIO_Mode_AF;     //复用功能
    /*SCL和SDA线都需要具有能够输出高低电平的能力
	SCL对应的GPIO口配置为开漏或者推挽都可以。因为根据原理图可知,SCL(PB8)和
	SDA(PB9)都已经外接上拉电阻,所以哪怕配置成了开漏模式,也可以输出高电平.
	但是SDA对应的GPIO口只能配置为开漏模式,因为SDA不仅需要具有输出高低电平的
	能力还需要具有获取输入的能力.当把GPIO配置为复用时,是能够获取输入的,但是
	如果配置为输出推挽,当要实现输入检测时,就会受到输出电路没有关闭的影响,造
	成输入电路和输出电路的短接等现象,所以只能配置为开漏模式,就算CPU输出1,由于
	PMOS处于关闭状态,IO端口的电平将完全由外部电路决定,因此I2C控制器可以读取到
	外部电路的输入电平信号而非自己输出的1*/
	g.GPIO_OType 	= GPIO_OType_OD;	//开漏
	g.GPIO_Pin		= GPIO_Pin_8 | GPIO_Pin_9;
	g.GPIO_PuPd		= GPIO_PuPd_UP;
	g.GPIO_Speed	= GPIO_Speed_100MHz;
    GPIO_Init(GPIOB,&g);

	//1.3 指定GPIO复用功能
	GPIO_PinAFConfig(GPIOB,GPIO_PinSource8,GPIO_AF_I2C1);
	GPIO_PinAFConfig(GPIOB,GPIO_PinSource9,GPIO_AF_I2C1);

    //2.配置I2C控制器
    //2.1 使能I2C控制器时钟
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_I2C1,ENABLE);

    //2.2 初始化I2C控制器
	I2C_InitTypeDef i;
	i.I2C_Ack		= I2C_Ack_Enable;		//开启自动应答
	i.I2C_AcknowledgedAddress	= I2C_AcknowledgedAddress_7bit;	//7bit地址
	i.I2C_ClockSpeed	= 400000;			//时钟频率400KHz
	i.I2C_DutyCycle		= I2C_DutyCycle_16_9;
	i.I2C_Mode			= I2C_Mode_I2C;
	i.I2C_OwnAddress1	= 0x2B;				//自身地址
	I2C_Init(I2C1,&i);

	//3.使能I2C控制器
	I2C_Cmd(I2C1,ENABLE);
}

/*****************************************************************************
*	AT24C02_WaitEventTimed：限时等待指定I2C总线上的事件
*		@I2Cx			指定I2C总线，可取[I2C1/I2C2/I2C3]
*		@I2C_EVENT		指定要等待的事件
*		@timeout		指定限时等待的时间(单位：微秒)
*		@retval			事件发生则返回1,事件未发生则返回0
*****************************************************************************/	
static u8 AT24C02_WaitEventTimed(I2C_TypeDef *I2Cx,uint32_t I2C_EVENT,s32 timeout)
{
	while(I2C_CheckEvent(I2Cx,I2C_EVENT) == ERROR && timeout--)
	{
		delay_us(1);	//每隔1微妙判断一次事件是否发生
	}
	
	return (timeout == -1) ? 0 : 1;
}

/*****************************************************************************
*	AT24C02IsOnline：判断AT24C02是否在线
*		@devaddr		指定I2C总线上的AT24C02的地址
*		@retval			在线则返回1,不在线则返回0
*****************************************************************************/	


/*****************************************************************************
*	AT24C02_WriteByte：往AT24C02指定的存储单元中存入一个字节的数据
*		@devaddr		指定I2C总线上的AT24C02的地址
*		@wordaddr		指定存储单元的地址
*		@data			指定要存储的数据
*		@retval 		存入成功返回1,存入失败返回0
*****************************************************************************/	
u8 AT24C02_WriteByte(u8 devaddr,u8 wordaddr,u8 data)
{
	//1.生成起始信号
    I2C_GenerateSTART(I2C1, ENABLE);

	//等待EV5事件(生成起始信号成功)发生
    while(!I2C_CheckEvent(I2C1, I2C_EVENT_MASTER_MODE_SELECT));

	//2.发送从设备地址(确定通信方)
    I2C_Send7bitAddress(I2C1, devaddr, I2C_Direction_Transmitter);

	//等待EV6事件(主发模式已被选择)发生
    while(!I2C_CheckEvent(I2C1, I2C_EVENT_MASTER_TRANSMITTER_MODE_SELECTED));

	//3.发送字地址(偏移光标)
    I2C_SendData(I2C1, wordaddr);

	//等待EV8_2事件(数据已发送完成)发生
    while(!I2C_CheckEvent(I2C1, I2C_EVENT_MASTER_BYTE_TRANSMITTED));

	//4.发送数据
    I2C_SendData(I2C1, data);
	
	//等待EV8_2事件(数据已发送完成)发生
    while(!I2C_CheckEvent(I2C1, I2C_EVENT_MASTER_BYTE_TRANSMITTED));

	//5.发送停止条件
    I2C_GenerateSTOP(I2C1, ENABLE);
	
		
	mdelay(5);		//等待24C02写完成

    return 1;
}

/*****************************************************************************
*	AT24C02_ReadByte：从AT24C02指定的存储单元中读取一个字节的数据
*		@devaddr		指定I2C总线上的AT24C02的地址
*		@wordaddr		指定存储单元的地址
*		@data			读取到的数据存储到data指向的空间中去
*		@retval 		读取成功返回1,读取失败返回0
*****************************************************************************/	
u8 AT24C02_ReadByte(u8 devaddr,u8 wordaddr,u8 *data)
{
	//1.生成起始信号
    I2C_GenerateSTART(I2C1, ENABLE);

	//等待EV5事件(生成起始信号成功)发生
    while(!I2C_CheckEvent(I2C1, I2C_EVENT_MASTER_MODE_SELECT));

	//2.发送从设备地址(确定通信方)
    I2C_Send7bitAddress(I2C1, devaddr, I2C_Direction_Transmitter);

	//等待EV6事件(主发模式已被选择)发生
    while(!I2C_CheckEvent(I2C1, I2C_EVENT_MASTER_TRANSMITTER_MODE_SELECTED));

    //3.发送字地址(偏移光标)
	I2C_SendData(I2C1, wordaddr);
	
	//等待EV8_2事件(数据已发送完成)发生
	while(!I2C_CheckEvent(I2C1, I2C_EVENT_MASTER_BYTE_TRANSMITTED));
	
	//4.重新生成起始信号(重复起始信号)
	IICGenerateStart();
	
	//等待EV5事件(生成起始信号成功)发生
	while(!I2C_CheckEvent(I2C1, I2C_EVENT_MASTER_MODE_SELECT));
	
	//5.发送从设备地址(读操作)
	I2C_S end7bitAddress(I2C1, devaddr, I2C_Direction_Receiver);
	
	//等待EV6事件(主收模式已被选择)发生
	while(!I2C_CheckEvent(I2C1, I2C_EVENT_MASTER_RECEIVER_MODE_SELECTED));
	
	//6.禁用应答位(单字节读取，在接收最后一个字节前要关闭应答)
	I2C_AcknowledgeConfig(I2C1, DISABLE);
	
	//7.清除ADDR标志位(读取SR2寄存器后会清除ADDR位)
	(void)I2C_GetFlagStatus(I2C1, I2C_FLAG_ADDR);
	
	//8.等待EV7事件(数据已经接收到)
	while(!I2C_CheckEvent(I2C1, I2C_EVENT_MASTER_BYTE_RECEIVED));
	
	//9.读取数据
	*data = I2C_ReceiveData(I2C1);
	
	//10.生成停止条件
	IICGenerateStop();
	
	//11.重新使能应答位
	I2C_AcknowledgeConfig(I2C1, ENABLE);
	
	return 1;       //读取成功返回1
	
}