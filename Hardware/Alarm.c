#include "stm32f10x.h"                  // Device header
#include "Buzzer.h"
#include "Menu_State.h"
#include "DS3231_types.h"

uint8_t g_alarmRinging = 0;

//开始响铃
void Alarm_Start(void) {
    g_alarmRinging = 1;
    g_playing      = 1;
    g_noteIndex    = 0;
    g_noteTimer    = 0;
    Buzzer_Tone(g_alarmMelody[0].freq);  // 立即发第一个音
}

//停止响铃
void Alarm_Stop(void) {
    g_alarmRinging = 0;
    g_playing      = 0;
    Buzzer_Stop();
}

//检查闹钟
void CheckAlarm(DS3231_Time *t) {
    if(!g_alarmEnabled || g_alarmRinging) return;
    
    if(t->hour == g_alarmTime.hour &&
       t->min  == g_alarmTime.min  &&
       t->sec  == 0) {
        Alarm_Start();
    }
}
