#include "stm32f10x.h"                  // Device header
#include "Key.h"

KeyState g_key[4];

//按键初始化
void Key_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
	
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_1 | GPIO_Pin_2 | GPIO_Pin_3 | GPIO_Pin_4;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &GPIO_InitStructure);
}

//按键扫描
void Key_Scan(void)
{
	//读取引脚电平
	uint8_t cur[4];
    cur[0] = GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_1);
    cur[1] = GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_2);
    cur[2] = GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_3);
    cur[3] = GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_4);
		
	for(uint8_t i = 0;i < 4;i ++)
	{
		if(cur[i] == 0)//按键按下
		{           
			if(g_key[i].count < 2000) g_key[i].count += 10;//累加10ms
			if(g_key[i].count >=1000 && !g_key[i].longPress)
			{
				g_key[i].longPress = 1;//超过1s，长按
			}
		}
		else//松开
		{
			if(g_key[i].count >= 20 && g_key[i].count < 1000)
			{
				g_key[i].shortPress = 1;
			}
			g_key[i].count = 0;
			g_key[i].longPress = 0;
		}
		g_key[i].last = cur[i];
	}
}
