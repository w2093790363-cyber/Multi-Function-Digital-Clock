#include "stm32f10x.h"                  // Device header
#include "DS3231.h"
#include "DS3231_Types.h"
#include "Menu_State.h"
#include "Key.h"
#include "OLED.h"
#include "Timer.h"
#include "Alarm.h"

MenuState g_state = STATE_NORMAL;

DS3231_Time g_editTime;//编辑时间
DS3231_Time g_alarmTime;
uint8_t g_alarmEnabled;

//状态机
void StateMachine_Update(void)
{
	//读取按键状态并清0
	uint8_t k1s = g_key[0].shortPress; g_key[0].shortPress = 0;
	uint8_t k1l = g_key[0].longPress;  g_key[0].longPress = 0;
    uint8_t k2s = g_key[1].shortPress; g_key[1].shortPress = 0;
    uint8_t k3s = g_key[2].shortPress; g_key[2].shortPress = 0;
    uint8_t k4s = g_key[3].shortPress; g_key[3].shortPress = 0;
	
	//关闹钟
	if(g_alarmRinging) {
        if(k1s || k2s || k3s || k4s) {
            Alarm_Stop();
        }
        return;
    }
	
	switch(g_state)
	{
		//正常显示
		case STATE_NORMAL:
			if(k1l)
			{
				DS3231_GetTime(&g_editTime);
                g_state = STATE_SET_HOUR;
			}
			if(k2s)
			{
				g_alarmEnabled = !g_alarmEnabled;
			}
			break;
		
		//设置小时
		case STATE_SET_HOUR:
			if(k2s)
			{
				g_editTime.hour ++;
				if(g_editTime.hour > 23) g_editTime.hour = 0;
			}
			if(k3s)
			{
				g_editTime.hour = (g_editTime.hour == 0) ? 23 : g_editTime.hour - 1;
			}
			if(k1s)  g_state = STATE_SET_MIN;
			if(k4s) { SaveAndExit(); }
			
            break;
			
		//设置分钟
		case STATE_SET_MIN:
            if(k2s)
			{
                g_editTime.min++;
                if(g_editTime.min > 59) g_editTime.min = 0;
            }
            if(k3s)
			{
                g_editTime.min = (g_editTime.min == 0) ? 59 : g_editTime.min - 1;
            }
            if(k1s) g_state = STATE_SET_SEC;
            if(k4s) { SaveAndExit(); }
            break;
			
		//设置秒
		case STATE_SET_SEC:
			if(k2s)
			{
                g_editTime.sec++;
                if(g_editTime.sec > 59) g_editTime.sec = 0;
            }
            if(k3s)
			{
                g_editTime.sec = (g_editTime.sec == 0) ? 59 : g_editTime.sec - 1;
            }
            if(k1s) g_state = STATE_SET_YEAR;
            if(k4s) { SaveAndExit(); }
            break;

		//设置年	
        case STATE_SET_YEAR:
            if(k2s)
			{
				g_editTime.year++; 
				if(g_editTime.year > 99) g_editTime.year = 0;
			}
            if(k3s)
			{ 
				g_editTime.year = (g_editTime.year == 0) ? 99 : g_editTime.year - 1; 
			}
            if(k1s) g_state = STATE_SET_MONTH;
            if(k4s) { SaveAndExit(); }
            break;
		
		//设置月
        case STATE_SET_MONTH:
            if(k2s)
			{
				g_editTime.month++; if(g_editTime.month > 12) g_editTime.month = 1; 
			}
            if(k3s)
			{ 
				g_editTime.month = (g_editTime.month <= 1) ? 12 : g_editTime.month - 1; 
			}
            if(k1s) g_state = STATE_SET_DAY;
            if(k4s) { SaveAndExit(); }
            break;

		//设置日
        case STATE_SET_DAY:
            if(k2s) 
			{ 
				g_editTime.day++; if(g_editTime.day > 31) g_editTime.day = 1; 
			}
            if(k3s)
			{ 
				g_editTime.day = (g_editTime.day <= 1) ? 31 : g_editTime.day - 1; 
			}
            if(k1s) g_state = STATE_SET_ALM_HOUR;
            if(k4s) { SaveAndExit(); }
            break;
			
        //设置闹钟小时
        case STATE_SET_ALM_HOUR:
            if(k2s)
			{ 
				g_alarmTime.hour++; if(g_alarmTime.hour > 23) g_alarmTime.hour = 0; 
			}
            if(k3s) 
			{
				g_alarmTime.hour = (g_alarmTime.hour == 0) ? 23 : g_alarmTime.hour - 1; 
			}
            if(k1s) g_state = STATE_SET_ALM_MIN;
            if(k4s) { SaveAndExit(); }
            break;
        
        //设置闹钟分钟
        case STATE_SET_ALM_MIN:
            if(k2s) 
			{
				g_alarmTime.min++; if(g_alarmTime.min > 59) g_alarmTime.min = 0; 
			}
            if(k3s) 
			{
				g_alarmTime.min = (g_alarmTime.min == 0) ? 59 : g_alarmTime.min - 1; 
			}
            if(k1s) g_state = STATE_NORMAL;
            if(k4s) { SaveAndExit(); }
            break;
        
        default:
            g_state = STATE_NORMAL;
            break;
		
	}
	
}

//保存并退出
void SaveAndExit(void)
{
    DS3231_SetTime(&g_editTime);// 写入DS3231
	DS3231_SetAlarmTime(&g_alarmTime);
    g_state = STATE_NORMAL;
}

void OLED_ShowAll(void)
{
	DS3231_Time t;
	DS3231_GetTime(&t);
	
	char *weekStr[] = {"", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat", "Sun"};
	
	switch(g_state)
	{
		//正常显示
		case STATE_NORMAL:
			
			OLED_ShowTime(&t);
			OLED_ShowDate(&t);
			OLED_ShowTemp(DS3231_GetTemp());
			DS3231_GetAlarmTime(&g_alarmTime);
			OLED_ShowAlarm(&g_alarmTime,g_alarmEnabled);
            break;
		
		//设置小时
		case STATE_SET_HOUR:
            OLED_ShowString(1,1,"Time:");
            if(g_blink) OLED_ShowNum(1,6,g_editTime.hour,2);
            else        OLED_ShowString(1,6,"  ");
            OLED_ShowString(1,8,":");
            OLED_ShowNum(1,10,g_editTime.min,2);
            OLED_ShowString(1,11,":");
            OLED_ShowNum(1,12,g_editTime.sec,2);
            OLED_ShowString(2,1,"K1:Next  K4:OK");
            break;

		//设置分钟
		case STATE_SET_MIN:
            OLED_ShowString(1,1,"Time:");
            OLED_ShowNum(1,6,g_editTime.hour,2);
            OLED_ShowString(1,8,":");
            if(g_blink) OLED_ShowNum(1,9,g_editTime.min,2);
            else        OLED_ShowString(1,9,"  ");
            OLED_ShowString(1,11,":");
            OLED_ShowNum(1,12,g_editTime.sec,2);
            OLED_ShowString(2,1,"K1:Next  K4:OK");
            break;
		
		//设置秒
		case STATE_SET_SEC:
            OLED_ShowString(1,1,"Time:");
            OLED_ShowNum(1,6,g_editTime.hour,2);
            OLED_ShowString(1,8,":");
            OLED_ShowNum(1,9,g_editTime.min,2);
            OLED_ShowString(1,11,":");
            if(g_blink) OLED_ShowNum(1,12,g_editTime.sec,2);
			else        OLED_ShowString(1,12,"  ");
            OLED_ShowString(2,1,"K1:Next  K4:OK");
            break;
		
		//设置年
		case STATE_SET_YEAR:
            if(g_blink){OLED_ShowString(2,1,"20"); OLED_ShowNum(2,3,g_editTime.year,2);}
			else 		OLED_ShowString(2,1,"    ");
            OLED_ShowString(2,5,"-");
            OLED_ShowNum(2,6,g_editTime.month,2);
            OLED_ShowString(2,8,"-");
            OLED_ShowNum(2,9,g_editTime.day,2);
			OLED_ShowString(2,11," ");
			OLED_ShowString(2,12,weekStr[g_editTime.week]);
            OLED_ShowString(3,1,"K1:Next  K4:OK");
            break;
		
		//设置月
		case STATE_SET_MONTH:
            OLED_ShowString(2,1,"20");
            OLED_ShowNum(2,3,g_editTime.year,2);
            OLED_ShowString(2,5,"-");
            if(g_blink) OLED_ShowNum(2,6,g_editTime.month,2);
			else 		OLED_ShowString(2,6,"  ");
            OLED_ShowString(2,8,"-");
            OLED_ShowNum(2,9,g_editTime.day,2);
			OLED_ShowString(2,11," ");
			OLED_ShowString(2,12,weekStr[g_editTime.week]);
            OLED_ShowString(3,1,"K1:Next  K4:OK");
            break;
		
		//设置日
		case STATE_SET_DAY:
            OLED_ShowString(2,1,"20");
            OLED_ShowNum(2,3,g_editTime.year,2);
            OLED_ShowString(2,5,"-");
            OLED_ShowNum(2,6,g_editTime.month,2);
            OLED_ShowString(2,8,"-");
            if(g_blink) OLED_ShowNum(2,9,g_editTime.day,2);
			else 		OLED_ShowString(2,9,"  ");
			OLED_ShowString(2,11," ");
			OLED_ShowString(2,12,weekStr[g_editTime.week]);
            OLED_ShowString(3,1,"K1:Next  K4:OK");
            break;
		
		//设置闹钟小时
		case STATE_SET_ALM_HOUR:
            OLED_ShowString(4,1,"ALM:");
			if(g_blink) OLED_ShowNum(4,5,g_alarmTime.hour,2);
		    else 		OLED_ShowString(4,5,"  ");
			OLED_ShowChar(4,7,':');
			OLED_ShowNum(4,8,g_alarmTime.min,2);
            OLED_ShowChar(4,10,' ');
			OLED_ShowString(3,1,"K1:Next  K4:OK");
			break;
		
		//设置闹钟分钟
		case STATE_SET_ALM_MIN:
            OLED_ShowString(4,1,"ALM:");
			OLED_ShowNum(4,5,g_alarmTime.hour,2);
			OLED_ShowChar(4,7,':');
			if(g_blink) OLED_ShowNum(4,8,g_alarmTime.min,2);
			else 		OLED_ShowString(4,8,"  ");
            OLED_ShowChar(4,10,' ');
			OLED_ShowString(3,1,"K1:Next  K4:OK");
			break;
		
		default: break;
	}
}

uint16_t blink_cnt = 0;
uint8_t g_blink = 1;

void OLED_Blink(void)
{
	blink_cnt ++;
	if(blink_cnt >= 50)
	{
		blink_cnt = 0;
		g_blink = !g_blink;
	}
}

