#ifndef __ALARM_H
#define __ALARM_H

#include "DS3231_types.h"

extern uint8_t g_alarmRinging;

void Alarm_Start(void);
void Alarm_Stop(void);
void CheckAlarm(DS3231_Time *t);

#endif
