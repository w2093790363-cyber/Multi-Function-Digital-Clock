#ifndef __MENU_STATE_H
#define __MENU_STATE_H

#include "Key.h"
#include "DS3231.h"

// 所有可能的状态
typedef enum {
    STATE_NORMAL      = 0,   // 正常显示
    STATE_SET_HOUR    = 1,   // 设置：小时
    STATE_SET_MIN     = 2,   // 设置：分钟
    STATE_SET_SEC     = 3,   // 设置：秒
    STATE_SET_YEAR    = 4,   // 设置：年
    STATE_SET_MONTH   = 5,   // 设置：月
    STATE_SET_DAY     = 6,   // 设置：日
    STATE_SET_ALM_HOUR = 7,  // 设置：闹钟小时
    STATE_SET_ALM_MIN  = 8,  // 设置：闹钟分钟
} MenuState;

void StateMachine_Update(void);
void SaveAndExit(void);
void OLED_ShowAll(void);
void OLED_Blink(void);
	
// 当前状态（全局变量）
extern MenuState g_state;
extern DS3231_Time g_alarmTime;
extern uint8_t g_alarmEnabled;

extern uint16_t blink_cnt;
extern uint8_t g_blink;

#endif
