#ifndef __OLED_H
#define __OLED_H

#include "DS3231_types.h"

void OLED_Init(void);
void OLED_Clear(void);
void OLED_ShowChar(uint8_t Line, uint8_t Column, char Char);
void OLED_ShowString(uint8_t Line, uint8_t Column, char *String);
void OLED_ShowNum(uint8_t Line, uint8_t Column, uint32_t Number, uint8_t Length);
void OLED_ShowSignedNum(uint8_t Line, uint8_t Column, int32_t Number, uint8_t Length);
void OLED_ShowHexNum(uint8_t Line, uint8_t Column, uint32_t Number, uint8_t Length);
void OLED_ShowBinNum(uint8_t Line, uint8_t Column, uint32_t Number, uint8_t Length);

void OLED_ShowTime(DS3231_Time *t);
void OLED_ShowDate(DS3231_Time *t);
void OLED_ShowTemp(float temp);
void OLED_ShowAlarm(DS3231_Time *alm, uint8_t alarmEnabled);
	
#endif
