#ifndef _TIME6_H
#define _TIME6_H

#include "gd32f4xx.h"

extern uint32_t time_count;

void Time6_Init(void);
uint32_t TIMER6_GetRealTime_ms(void);
uint32_t TIMER6_GetRealTime_s(void);
uint32_t TIMER6_GetDefTime(uint32_t now_time,uint32_t last_time);

#endif