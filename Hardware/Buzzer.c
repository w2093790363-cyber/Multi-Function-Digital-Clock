#include "stm32f10x.h"                  // Device header
#include "Buzzer.h"

//蜂鸣器初始化
void Buzzer_Init(void)
{
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3,ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);

	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_6;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &GPIO_InitStructure);
	
	TIM_InternalClockConfig(TIM3);
	
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructURE; 
	TIM_TimeBaseInitStructURE.TIM_ClockDivision = TIM_CKD_DIV1;
	TIM_TimeBaseInitStructURE.TIM_CounterMode = TIM_CounterMode_Up;
	TIM_TimeBaseInitStructURE.TIM_Period = 1000-1;//ARR自动重装
	TIM_TimeBaseInitStructURE.TIM_Prescaler = 72-1;//PSC预分频
	TIM_TimeBaseInitStructURE.TIM_RepetitionCounter = 0;
	TIM_TimeBaseInit(TIM3,&TIM_TimeBaseInitStructURE);
	
	
	TIM_OCInitTypeDef TIM_OCInitStructure;
	TIM_OCStructInit(&TIM_OCInitStructure);//先赋初始值，再手动修改需要用到的参数
	TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM1;//设置输出比较的模式
	TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High;//极性
	TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;//输出使能
	TIM_OCInitStructure.TIM_Pulse = 0;
	TIM_OC1Init(TIM3,&TIM_OCInitStructure);

	TIM_Cmd(TIM3,ENABLE);
}

//设置播放频率，开始播放
void Buzzer_Tone(uint32_t freq)
{
	if(freq == 0)
	{
		TIM_SetCompare1(TIM3,0);
		return;
	}
	uint32_t arr = 1000000 / freq -1;
	TIM_SetAutoreload(TIM3,arr);
	TIM_SetCompare1(TIM3,arr/2);
}

//停止播放
void Buzzer_Stop(void)
{
	TIM_SetCompare1(TIM3,0);
}

//闹钟旋律
Note g_alarmMelody[] = {
    {NOTE_C5, 200}, {NOTE_REST, 100},
    {NOTE_C5, 200}, {NOTE_REST, 100},
    {NOTE_C5, 200}, {NOTE_REST, 100},
    {NOTE_REST, 500},  // 间隔500ms后循环
};

uint8_t  g_melodyLen   = sizeof(g_alarmMelody) / sizeof(Note);//总长度
uint8_t  g_noteIndex   = 0;//现在播放第几个音
uint32_t g_noteTimer   = 0;//这个音已经响了多久
uint8_t  g_playing     = 0;//1=正在播放，0=停止播放

//播放旋律
void Melody_Update(void)
{
	if(!g_playing) return;
	
	g_noteTimer += 10;
	
	if(g_noteTimer >=g_alarmMelody[g_noteIndex].dur)
	{
		g_noteTimer = 0;
		g_noteIndex ++;
	}
	
	if(g_noteIndex >= g_melodyLen)
	{
		g_noteIndex = 0;
	}
	
	Buzzer_Tone(g_alarmMelody[g_noteIndex].freq);
}
