#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "Key.h"
#include "DS3231.h"
#include "DS3231_Types.h"
#include "Timer.h"
#include "LED.h"
#include "Buzzer.h"
#include "Alarm.h"

int main(void)
{
	DS3231_Time t;
	uint32_t lastDisplay = 0;
    uint32_t lastBlink   = 0;
	
	Key_Init();
	LED_Init();
	OLED_Init();
	DS3231_Init();
	Timer_Init();
	Buzzer_Init();

//第一次设置时间
//	DS3231_Time initTime = {10,48,17,5,27,3,25};
//	DS3231_SetTime(&initTime);
	
	while(1)
	{
		StateMachine_Update();
		
		if(g_tick - lastDisplay >= 100) {
            lastDisplay = g_tick;
            DS3231_GetTime(&t);
            CheckAlarm(&t);
            OLED_ShowAll();
        }
		OLED_ShowAll();
		Delay_ms(50);
	}
}
