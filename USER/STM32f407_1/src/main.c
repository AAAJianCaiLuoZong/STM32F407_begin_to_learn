#include "DHT11.h"
#include "delay.h"
#include "OLED.h"
#include "Interrupt.h"
#include "OLEDBmp.h"
#include "WHEEL.h"
#include "motor.h"
#include "INFRARED_RAY.h"
#include "US-100.h"
#include "basicperiph.h"
#include "uart.h"
#include <string.h>

//按键蜂鸣器实验
#if 0
	#define KEY_THRESHOLD 2

	unsigned char Count_pressed_keys(void)
	{
		unsigned char count = 0;
		if(KEYUPDOWN)
			count++;
		if(KEY0DOWN)
			count++;
		if(KEY1DOWN)
			count++;
		if(KEY2DOWN)
			count++;
		return count;
	}

#endif


int main()
{

#if 1	//GY39实验
	InLedInit();
	Uart1Init(115200);		//初始化串口1用于与PC通信
	Uart3Init(9600);		//初始化串口3用于与GY39通信
	char cmd[3] = {0xA5,0x83,0x28};	//采集所有数据
	UsartSendDatas(USART3,cmd,3);	//发送指令给GY39
	GY39GetDatas();
#endif

#if 0	//蓝牙实验
	InLedInit();
	Uart3Init(9600);		//初始化串口3用于与蓝牙通信
	while(1)
	{
		UsartSendDatas(USART3,"Hello",5);
	}
#endif	

#if 0	//US100超声波串口测距实验
	Uart1Init(115200);		//初始化串口1用于与PC通信
	Uart2Init(9600);		//初始化串口2用于与US100通信
	while(1)
	{
		USART_SendData(USART2,0x55);		//向US100发送0x55指令启动测距功能

		while(US100DataNum != 2);			//等待US100发送两个字节的数据

		u16 distance = US100Datas[0] * 256 + US100Datas[1];	//US100Datas[0] << 8 | US100Datas[1]

		printf("Distance = %4d(mm)\r\n",distance);

		US100DataNum = 0;
	}
#endif	

#if 0  //超声波测试（利用串口通讯给电脑发送数据）
	InLedInit();
	TIM12_init(84,0xFFFF);	//初始化定时器12
	US100_Init();			//US100 GPIO初始化
    Uart1Init(115200);	    //初始化串口1
    printf("Start!\r\n");
	while(1)
	{
		printf("Dis = %dcm\r\n",US100GetDistance());
		delay_ms(500);
	}
#endif

#if 0	//串口实验：重定向printf
	InLedInit();
	Uart1Init(115200);	//初始化串口1
	while(2)
	{
		for(int i = 0;;i++)
		{
			printf("%4d\r\n",i);
			delay_ms(500);
		}
	}
#endif

#if 0	//串口实验：PC通信
	InLedInit();
	Uart1Init(115200);	//初始化串口1
	s8 datas[] = {"Hello!\r\n"};
	while(2)
	{
        delay_ms(1000);
		UsartSendDatas(USART1,datas,strlen(datas));
	}
#endif


#if 0	//窗口看门狗实验
	InLedInit();		//内部LED灯初始化
	InLedControl(INLED0,LEDON);
	mdelay(500);
	WWDGInit(WWDG_Prescaler_8,0x5F,0x7F);	//定时时长((8*4096)/42M)*(0x7F-0x3F)≈49.93ms
	while(1)
	{
		InLedControl(INLED0,LEDOFF);
	}
#endif

#if 0  //独立看门狗实验
	KeyInit();
	BeepInit();
	IWDG_WriteAccessCmd(IWDG_WriteAccess_Enable);
	IWDG_SetPrescaler(IWDG_Prescaler_256);
	IWDG_SetReload(312);// 设置为约2秒超时
	IWDG_Enable();
	
		// 初始化LED用于指示状态
	InLedInit();
	ExLedInit();
	
	// 系统启动提示  
	BEEPON;
	delay_ms(200);
	BEEPOFF;
	
	// 主循环 - 每2秒内必须按下KEY0，否则系统重启
	while(1)
	{
		// 喂狗以防止系统重启
		IWDG_ReloadCounter();
		
		// 指示系统正常运行
		InLedControl(INLED0, LEDON);
		delay_ms(100);
		InLedControl(INLED0, LEDOFF);
		delay_ms(100);
		
		// 等待按键按下或超时
		uint32_t timeout = 0;
		while(!KEY0DOWN) {
			delay_ms(10);
			timeout++;
			
			// 如果接近超时时间，点亮LED警告
			if(timeout > 150) {  // 1.5秒后开始警告
				InLedControl(INLED1, LEDON);
				delay_ms(50);
				InLedControl(INLED1, LEDOFF);
				delay_ms(50);
			}
			
			// 如果等待时间超过2秒，不喂狗让系统重启
			if(timeout > 200) {  // 2秒
				// 停止喂狗，让看门狗超时重启
				// 同时打开蜂鸣器
				BEEPON;
				while(1);  // 等待系统重启
			}
		}
		
		// 按键按下，重置超时计数器并继续循环
		timeout = 0;
		// 短暂点亮LED表示按键被检测到
		ExLedControl(EXLED1, LEDON);
		delay_ms(100);
		ExLedControl(EXLED1, LEDOFF);
	}
#endif
	



#if 0  //呼吸灯测试
	KeyInit();
	TIM14PWMInit(84,1000,500);
	//TIM13PWMInit(84,1000,500);
	// 呼吸灯效果实现
	while(1)
	{
		if(KEY0DOWN)
		{
			//亮度逐渐减少
			for(int i = 0; i <= 1000; i += 10) {
				TIM_SetCompare1(TIM14, i);
				// TIM_SetCompare1(TIM13, i);
				delay_ms(30);
			}
			// 亮度逐渐增加
			for(int i = 1000; i >= 0; i -= 10) {
				TIM_SetCompare1(TIM14, i);
				//TIM_SetCompare1(TIM13, i);
				delay_ms(30);
			}
		}
	}
#endif
#if 0     //超声波测试（利用指示灯指示距离）

	US100_Init();              // US-100传感器初始化函数

	TIM12_init(84,0xFFFF);               // TIM12定时器初始化函数

	ExLedInit();

	while(1)
	{
		
		if(US100GetDistance() < 20)
		{
			ExLedControl(EXLED1,LEDON);
		}
		else
		{
			ExLedControl(EXLED1,LEDOFF);
		}
		delay_ms(100);
	}
#endif
	
#if 0
	// 如果仍然报错，可以添加显式声明
	void Interrupt_Init(void);
	Interrupt_Init();
	ExLedInit();
	while(1);
#endif

#if 0 //小车行走实验
	WHEEL_Init();
	ExLedInit();
	Infrared_Ray_Init();
	//ExLedControl(EXLED5,LEDON);
	while(1)
	{
		Infrared_Ray_Find_Way();
	
	}
#endif
	

#if 0 //OLED实验
	u8 t=' ';
	u8 emp = ' ';
	OLED_Init();
	OLED_ColorTurn(0);//0正常显示，1 反色显示
	OLED_DisplayTurn(0);//0正常显示 1 屏幕翻转显示
	//LED_ON;

		  while(1)
		  {
			  OLED_ShowPicture(0,0,128,64,BMP1,1);
			  OLED_Refresh();
			  delay_ms(1500);
			  OLED_Clear();

			  
			  OLED_ShowChar(0,0,emp,16,1);
			  OLED_ShowChinese(16,0,0,16,1);// 深
			  OLED_ShowChinese(32,0,1,16,1);// 圳
			  OLED_ShowChinese(48,0,2,16,1);// 旺
			  OLED_ShowChinese(64,0,3,16,1);// 泓
			  OLED_ShowChinese(80,0,4,16,1);// 科
			  OLED_ShowChinese(96,0,5,16,1);// 技
			  //OLED_ShowChar(108,0,emp,16,1);
			  
			//   OLED_ShowString(8,16,"WANG HONG KEJI",16,1);
			//   OLED_ShowString(20,32,"2024/05/29",16,1);
			//   OLED_ShowString(0,48,"ASCII:",16,1);	
			//   OLED_ShowString(63,48,"CODE:",16,1);
			//   OLED_ShowChar(48,48,t,16,1);//显示ASCII字符	 
			//   t++;
			//   if(t>'~')t=' ';
			//   OLED_ShowNum(103,48,t,3,16,1);
			//   OLED_Refresh();
			//   delay_ms(1500);
			//   OLED_Clear();
				  
			//   OLED_Interval_On();
			//   delay_ms(3000);
			//   OLED_Clear();
	
			//   OLED_Dot_All_On();
			//   delay_ms(3000);
			//   OLED_Clear(); 	  
		  }



#endif

#if 0  //基础外设（按键与LED实验）
	KeyInit();
	ExLedInit();

while (1)
{

if(KEYUPDOWN)
{
	ExLedControl(EXLED1,LEDON);
}
if(KEY0DOWN)
{
	ExLedControl(EXLED2,LEDON);
}
if(KEY1DOWN)
{
	ExLedControl(EXLED3,LEDON);
}
if(KEY2DOWN)
{
	ExLedControl(EXLED4,LEDON);
}

	ExLedControl(EXLED1,LEDOFF);
	ExLedControl(EXLED2,LEDOFF);
	ExLedControl(EXLED3,LEDOFF);
	ExLedControl(EXLED4,LEDOFF);
}

#endif




#if 0	//基础外设（按键蜂鸣器实验）（有外置函数）
	KeyInit();
	BeepInit();
	
	while(1)		//轮询
	{
		unsigned char key_num = Count_pressed_keys();
		if(key_num >= KEY_THRESHOLD)
		{
			BEEPON;
		}
		else
		{
			BEEPOFF;
		}
	}
#endif

#if 0   //DHT11
	InLedInit();		//初始化内部LED灯
	ExLedInit();		//初始化外部LED灯
    while(1)
    {
		mdelay(1000);	//延时一秒
		DHT11GetDatas();    //获取DHT11的数据
	}
#endif

#if 0	//位带操作
	InLedInit();	//初始化内部LED灯
	PFout(9) = 0;
	return 0;
#endif

#if 0	//外部LED灯实验
    InLedInit();	//初始化内部LED灯
	ExLedInit();	//外部LED灯初始化
	HualaHualaLight();
	return 0;
#endif

#if	0	//LED固件库实验
	InLedInit();	//初始化内部LED灯
	Delay();
	InLedControl(0,0);
	InLedControl(1,0);
#endif

#if 0	//寄存器实验
	LedInitReg();
	return 0;
#endif
    
}
