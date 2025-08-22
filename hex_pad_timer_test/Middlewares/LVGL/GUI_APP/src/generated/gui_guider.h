/*
* Copyright 2025 NXP
* NXP Confidential and Proprietary. This software is owned or controlled by NXP and may only be used strictly in
* accordance with the applicable license terms. By expressly accepting such terms or by downloading, installing,
* activating and/or otherwise using the software, you are agreeing that you have read, and that you agree to
* comply with and are bound by, such license terms.  If you do not agree to be bound by the applicable license
* terms, then you may not retain, install, activate or otherwise use the software.
*/

#ifndef GUI_GUIDER_H
#define GUI_GUIDER_H
#ifdef __cplusplus
extern "C" {
#endif

#include "lvgl.h"

typedef struct
{
  
	lv_obj_t *screen_main;
	bool screen_main_del;
	lv_obj_t *g_kb_screen_main;
	lv_obj_t *screen_main_screen_slider;
	lv_obj_t *screen_main_screen_slider_first_screen;
	lv_obj_t *screen_main_screen_slider_second_screen;
	lv_obj_t *screen_main_main_screen_clock;
	lv_obj_t *screen_main_main_screen_date;
	lv_obj_t *screen_main_label_slider_to_unclock;
	lv_obj_t *screen_main_user_avatar;
	lv_obj_t *screen_main_set_main_clock;
	lv_obj_t *screen_main_set_main_clock_label;
	lv_obj_t *screen_main_switch_cont_beep;
	lv_obj_t *screen_main_sw_beep;
	lv_obj_t *screen_main_img_beep;
	lv_obj_t *screen_main_label_beep;
	lv_obj_t *screen_main_switch_cont_led_1;
	lv_obj_t *screen_main_sw_LED_1;
	lv_obj_t *screen_main_img_LED_1;
	lv_obj_t *screen_main_label_LED_1;
	lv_obj_t *screen_main_switch_cont_led_2;
	lv_obj_t *screen_main_sw_LED_2;
	lv_obj_t *screen_main_img_LED_2;
	lv_obj_t *screen_main_label_LED_2;
	lv_obj_t *screen_main_switch_cont_pwm_led_2;
	lv_obj_t *screen_main_slider_pwm_LED_2_LIGHT;
	lv_obj_t *screen_main_label_LED_2_LIGHT;
	lv_obj_t *screen_main_switch_cont_led_3;
	lv_obj_t *screen_main_sw_LED_3;
	lv_obj_t *screen_main_img_LED_3;
	lv_obj_t *screen_main_label_LED_3;
	lv_obj_t *screen_main_switch_cont_pwm_beep_sound;
	lv_obj_t *screen_main_slider_pwm_BEEP_SOUND;
	lv_obj_t *screen_main_label_BEEP_SOUND;
	lv_obj_t *screen_set_clock;
	bool screen_set_clock_del;
	lv_obj_t *g_kb_screen_set_clock;
	lv_obj_t *screen_set_clock_sw_main_menu;
	lv_obj_t *screen_set_clock_sw_main_menu_label;
	lv_obj_t *screen_set_clock_sw_set_hour;
	lv_obj_t *screen_set_clock_sw_set_minute;
	lv_obj_t *screen_set_clock_sw_set_second;
	lv_obj_t *screen_set_clock_label_set_clock;
}lv_ui;

void ui_init_style(lv_style_t * style);
void init_scr_del_flag(lv_ui *ui);
void setup_ui(lv_ui *ui);
extern lv_ui guider_ui;

void setup_scr_screen_main(lv_ui *ui);
void setup_scr_screen_set_clock(lv_ui *ui);
LV_IMG_DECLARE(_hex_pic_alpha_30x30);
LV_IMG_DECLARE(_beep_alpha_25x25);
LV_IMG_DECLARE(_led_alpha_25x25);
LV_IMG_DECLARE(_led_alpha_25x25);
LV_IMG_DECLARE(_led_alpha_25x25);

LV_FONT_DECLARE(lv_font_montserratMedium_40)
LV_FONT_DECLARE(lv_font_montserratMedium_16)
LV_FONT_DECLARE(lv_font_montserratMedium_20)
LV_FONT_DECLARE(lv_font_montserratMedium_28)
LV_FONT_DECLARE(lv_font_montserratMedium_12)
LV_FONT_DECLARE(lv_font_montserratMedium_30)
LV_FONT_DECLARE(lv_font_simsun_18)


#ifdef __cplusplus
}
#endif
#endif
