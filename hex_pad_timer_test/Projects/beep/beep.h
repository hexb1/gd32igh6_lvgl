#ifndef BEEP_H
#define BEEP_H

#include "gd32f4xx.h"
#include "sys.h"

void beep_init(void);
void beep_on(void);
void beep_off(void);
void beep_toggle(void);

#endif


