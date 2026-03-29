#ifndef DS3231_TYPES_H
#define DS3231_TYPES_H

typedef struct
{
    uint8_t sec;
    uint8_t min;
    uint8_t hour;
    uint8_t week;
    uint8_t day;
    uint8_t month;
    uint8_t year;
} DS3231_Time;

#endif
