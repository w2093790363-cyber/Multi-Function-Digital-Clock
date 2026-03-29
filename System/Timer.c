#include "stm32f10x.h"                  // Device header
#include "Timer.h"
#include "Key.h"
#include "Menu_State.h"
#include "Buzzer.h"

uint32_t g_tick = 0; //全局计数

//初始化
void Timer_Init(void)
{
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2,ENABLE);
	
	TIM_InternalClockConfig(TIM2);
	
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructURE; 
	TIM_TimeBaseInitStructURE.TIM_ClockDivision = TIM_CKD_DIV1;
	TIM_TimeBaseInitStructURE.TIM_CounterMode = TIM_CounterMode_Up;
	TIM_TimeBaseInitStructURE.TIM_Period = 100-1;//ARR自动重装
	TIM_TimeBaseInitStructURE.TIM_Prescaler = 7200-1;//PSC预分频
	TIM_TimeBaseInitStructURE.TIM_RepetitionCounter = 0;
	TIM_TimeBaseInit(TIM2,&TIM_TimeBaseInitStructURE);
	
	TIM_ClearFlag(TIM2,TIM_FLAG_Update);
	TIM_ITConfig(TIM2,TIM_IT_Update,ENABLE);
	
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
	
	NVIC_InitTypeDef NVIC_InitStructure;
	NVIC_InitStructure.NVIC_IRQChannel = TIM2_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0; 
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;
	NVIC_Init(&NVIC_InitStructure);
	
	TIM_Cmd(TIM2,ENABLE);	
}

void TIM2_IRQHandler(void)
{
	if(TIM_GetITStatus(TIM2, TIM_IT_Update) == SET)
	{	
		g_tick += 10;//一次累加10ms
		
		Key_Scan();
		OLED_Blink();
		Melody_Update();
		
		TIM_ClearITPendingBit(TIM2, TIM_IT_Update);
	}
}
