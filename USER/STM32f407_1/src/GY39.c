#include "GY39.h"

/*****************************************************************************
*	GY39FindFrameHead：在GY39的原始数据中找到帧头的起始位置
*		@retval		返回帧头在原始数据中的起始位置(下标)
*****************************************************************************/
s8 GY39FindFrameHead(void)
{
    for(int i = 0;i < 30;i++)
    {
        if(GY39Datas[i] == 0x5A && GY39Datas[i + 1] == 0x5A)
        {
            return i;
        }
    }
    return -1;
}

/*****************************************************************************
*	GY39CheckSum：计算GY39的校验和
*****************************************************************************/
u8 GY39CheckSum(s8 index,u8 num)
{
    u8 sum = 0;
    for(int i = 0;i < num;i++)
    {
        sum += GY39Datas[index + i];
    }
    return sum % 256;
}

/*****************************************************************************
*	GY39GetDatas：获取GY39数据
*****************************************************************************/
void GY39GetDatas(void)
{
    while(1)
    {
        if(GY39DataNum == 30)
		{
			#if 1	//打印原始数据
			printf(
"=========================\r\n");
			for(int i = 0;i < 30;i++)
			{
				printf("0x%x ",GY39Datas[i]);
			}
			printf(
"\r\n=========================\r\n");
			#endif

            s8 index = GY39FindFrameHead();     //在原始数据中找到一帧的起始位置

            if(GY39Datas[index + 2] == 0x15 && GY39Datas[index + 3] == 0x04)	//意味着本帧中的数据是光照强度
			{
				if(GY39Datas[index + 8] == GY39CheckSum(index,8))		//校验
				{
					float lux = (GY39Datas[index + 4] << 24) | (GY39Datas[index + 5] << 16) | (GY39Datas[index + 6] << 8) | GY39Datas[index + 7]; 
					
					printf("Lux = %.2f\r\n",lux /= 100);
				}

				if(GY39Datas[index + 2 + 9] == 0x45 && GY39Datas[index + 3 + 9] == 0x0A)	//意味着本帧中的数据是温度、湿度、气压、海拔
				{
					if(GY39Datas[index + 14 + 9] == GY39CheckSum(index + 9,14))		//校验
					{
						
					}
				}
			}

			GY39DataNum = 0;
        }
    }
}