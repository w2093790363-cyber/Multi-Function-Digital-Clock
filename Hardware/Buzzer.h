#ifndef __BUZZER_H
#define __BUZZER_H

typedef struct{
    uint32_t freq;   // ∆µ¬ £¨0=–›÷π∑˚
    uint32_t dur;    // ≥÷–¯ ±º‰£®ms£©
}Note;

#define NOTE_C4  262   // µÕ“ÙDo
#define NOTE_D4  294   // µÕ“ÙRe
#define NOTE_E4  330   // µÕ“ÙMi
#define NOTE_F4  349   // µÕ“ÙFa
#define NOTE_G4  392   // µÕ“ÙSol
#define NOTE_A4  440   // µÕ“ÙLa
#define NOTE_B4  494   // µÕ“ÙSi
#define NOTE_C5  523   // ÷–“ÙDo
#define NOTE_D5  587   // ÷–“ÙRe
#define NOTE_E5  659   // ÷–“ÙMi
#define NOTE_G5  784   // ÷–“ÙSol
#define NOTE_REST 0    // –›÷π∑˚

void Buzzer_Init(void);
void Buzzer_Tone(uint32_t freq);
void Buzzer_Stop(void);
void Melody_Update(void);

extern uint8_t  g_melodyLen;
extern uint8_t  g_noteIndex;    
extern uint32_t g_noteTimer;   
extern uint8_t  g_playing; 
extern Note g_alarmMelody[];

#endif