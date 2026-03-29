#ifndef __KEY_H
#define __KEY_H

typedef struct {
    volatile uint8_t last;        // 上次电平
    volatile uint16_t count;       // 持续计数（每次+10ms）
    volatile uint8_t shortPress;  // 短按事件标志
    volatile uint8_t longPress;   // 长按事件标志
} KeyState;

extern KeyState g_key[4];  // 4个按键

void Key_Init(void);
void Key_Scan(void);

#endif
