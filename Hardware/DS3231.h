#ifndef __DS3231_H
#define __DS3231_H

#include "DS3231_types.h"

void DS3231_Init(void);
void DS3231_WriteByte(uint8_t reg,uint8_t data);
uint8_t DS3231_ReadByte(uint8_t reg);
void DS3231_ReadBytes(uint8_t reg,uint8_t *buf,uint8_t len);
uint8_t BCD_To_Dec(uint8_t bcd);
uint8_t Dec_To_BCD(uint8_t dec);
void DS3231_SetTime(DS3231_Time *t);
void DS3231_GetTime(DS3231_Time *t);
float DS3231_GetTemp(void);
void DS3231_SetAlarmTime(DS3231_Time *alm);
void DS3231_GetAlarmTime(DS3231_Time *alm);

#endif
