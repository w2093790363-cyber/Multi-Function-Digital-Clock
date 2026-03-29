#include "stm32f10x.h"                  // Device header

void PWM_Init(void)
{
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2,ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);

	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_6;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &GPIO_InitStructure);
	
	TIM_InternalClockConfig(TIM2);
	//选择内部时钟
	
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructURE; 
	TIM_TimeBaseInitStructURE.TIM_ClockDivision = TIM_CKD_DIV1;
	TIM_TimeBaseInitStructURE.TIM_CounterMode = TIM_CounterMode_Up;
	TIM_TimeBaseInitStructURE.TIM_Period = 20000-1;//ARR自动重装
	TIM_TimeBaseInitStructURE.TIM_Prescaler = 72-1;//PSC预分频
	TIM_TimeBaseInitStructURE.TIM_RepetitionCounter = 0;
	TIM_TimeBaseInit(TIM2,&TIM_TimeBaseInitStructURE);
	
	
	TIM_OCInitTypeDef TIM_OCInitStructure;//有一些用不到
	TIM_OCStructInit(&TIM_OCInitStructure);//先赋初始值，再手动修改需要用到的参数
	TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM1;//设置输出比较的模式
	TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High;//极性
	TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;//输出使能
	TIM_OCInitStructure.TIM_Pulse = 1908;//CCR500-2500对应0.5ms-2.5ms
	TIM_OC2Init(TIM2,&TIM_OCInitStructure);
	//PA1-OC2输出比较通道

	TIM_Cmd(TIM2,ENABLE);
	//启动计数器
}
