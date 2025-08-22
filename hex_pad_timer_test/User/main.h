#ifndef _MAIN_H
#define _MAIN_H

#include "gd32f4xx.h"
#include "systick.h"
#include "sys.h"
#include "usart.h"	
#include "string.h"
#include "stdio.h"
#include "led.h"
#include "beep.h"
#include "pwm.h"

/* LVGL失能 */
#define LVGL_ENABLE 1

/* LCD失能 */
#define LCD_ENABLE  1

/* 初始化设备信息失能 */
#define SHOW_INIT_INFORMATION 1

/* TEST失能 */
#define TEST_ENABLE 0

void Clock_Enable(void);

#endif