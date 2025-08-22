/*
* Copyright 2025 NXP
* NXP Confidential and Proprietary. This software is owned or controlled by NXP and may only be used strictly in
* accordance with the applicable license terms. By expressly accepting such terms or by downloading, installing,
* activating and/or otherwise using the software, you are agreeing that you have read, and that you agree to
* comply with and are bound by, such license terms.  If you do not agree to be bound by the applicable license
* terms, then you may not retain, install, activate or otherwise use the software.
*/

#include "lvgl.h"
#include <stdio.h>
#include "gui_guider.h"
#include "events_init.h"
#include "widgets_init.h"
#include "custom.h"
#include "lv_dclock.h"


int screen_main_main_screen_clock_min_value = 25;
int screen_main_main_screen_clock_hour_value = 11;
int screen_main_main_screen_clock_sec_value = 50;
char screen_main_main_screen_clock_meridiem[] = "AM";void setup_scr_screen_main(lv_ui *ui)
{
	//Write codes screen_main
	ui->screen_main = lv_obj_create(NULL);
	ui->g_kb_screen_main = lv_keyboard_create(ui->screen_main);
	lv_obj_add_event_cb(ui->g_kb_screen_main, kb_event_cb, LV_EVENT_ALL, NULL);
	lv_obj_add_flag(ui->g_kb_screen_main, LV_OBJ_FLAG_HIDDEN);
	lv_obj_set_style_text_font(ui->g_kb_screen_main, &lv_font_simsun_18, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_size(ui->screen_main, 1024, 600);
	lv_obj_set_scrollbar_mode(ui->screen_main, LV_SCROLLBAR_MODE_OFF);

	//Write style for screen_main, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->screen_main, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes screen_main_screen_slider
	ui->screen_main_screen_slider = lv_tileview_create(ui->screen_main);
	ui->screen_main_screen_slider_first_screen = lv_tileview_add_tile(ui->screen_main_screen_slider, 0, 0, LV_DIR_RIGHT);
	ui->screen_main_screen_slider_second_screen = lv_tileview_add_tile(ui->screen_main_screen_slider, 1, 0, LV_DIR_LEFT);
	lv_obj_set_pos(ui->screen_main_screen_slider, 0, 0);
	lv_obj_set_size(ui->screen_main_screen_slider, 1024, 600);
	lv_obj_set_scrollbar_mode(ui->screen_main_screen_slider, LV_SCROLLBAR_MODE_ON);

	//Write style for screen_main_screen_slider, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->screen_main_screen_slider, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->screen_main_screen_slider, lv_color_hex(0xdbe7f1), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->screen_main_screen_slider, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->screen_main_screen_slider, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write style for screen_main_screen_slider, Part: LV_PART_SCROLLBAR, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->screen_main_screen_slider, 255, LV_PART_SCROLLBAR|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->screen_main_screen_slider, lv_color_hex(0xeaeff3), LV_PART_SCROLLBAR|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->screen_main_screen_slider, 0, LV_PART_SCROLLBAR|LV_STATE_DEFAULT);



	//Write codes screen_main_main_screen_clock
	static bool screen_main_main_screen_clock_timer_enabled = false;
	ui->screen_main_main_screen_clock = lv_dclock_create(ui->screen_main_screen_slider_first_screen, "11:25:50 AM");
	if (!screen_main_main_screen_clock_timer_enabled) {
		lv_timer_create(screen_main_main_screen_clock_timer, 1000, NULL);
		screen_main_main_screen_clock_timer_enabled = true;
	}
	lv_obj_set_pos(ui->screen_main_main_screen_clock, 380, 51);
	lv_obj_set_size(ui->screen_main_main_screen_clock, 304, 51);
	lv_obj_set_scrollbar_mode(ui->screen_main_main_screen_clock, LV_SCROLLBAR_MODE_OFF);

	//Write style for screen_main_main_screen_clock, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_radius(ui->screen_main_main_screen_clock, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->screen_main_main_screen_clock, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->screen_main_main_screen_clock, &lv_font_montserratMedium_40, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->screen_main_main_screen_clock, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->screen_main_main_screen_clock, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->screen_main_main_screen_clock, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->screen_main_main_screen_clock, 7, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->screen_main_main_screen_clock, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->screen_main_main_screen_clock, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->screen_main_main_screen_clock, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->screen_main_main_screen_clock, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes screen_main_main_screen_date
	ui->screen_main_main_screen_date = lv_label_create(ui->screen_main_screen_slider_first_screen);
	lv_label_set_text(ui->screen_main_main_screen_date, "2023/07/31");
	lv_obj_set_style_text_align(ui->screen_main_main_screen_date, LV_TEXT_ALIGN_CENTER, 0);
	lv_obj_add_flag(ui->screen_main_main_screen_date, LV_OBJ_FLAG_CLICKABLE);
	lv_obj_add_event_cb(ui->screen_main_main_screen_date, screen_main_main_screen_date_event_handler, LV_EVENT_ALL, NULL);
	lv_obj_set_pos(ui->screen_main_main_screen_date, 455, 146);
	lv_obj_set_size(ui->screen_main_main_screen_date, 130, 36);
	lv_obj_set_scrollbar_mode(ui->screen_main_main_screen_date, LV_SCROLLBAR_MODE_OFF);

	//Write style for screen_main_main_screen_date, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_radius(ui->screen_main_main_screen_date, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->screen_main_main_screen_date, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->screen_main_main_screen_date, &lv_font_montserratMedium_20, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->screen_main_main_screen_date, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->screen_main_main_screen_date, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->screen_main_main_screen_date, 7, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->screen_main_main_screen_date, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->screen_main_main_screen_date, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->screen_main_main_screen_date, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes screen_main_label_slider_to_unclock
	ui->screen_main_label_slider_to_unclock = lv_label_create(ui->screen_main_screen_slider_first_screen);
	lv_label_set_text(ui->screen_main_label_slider_to_unclock, "SLIDER TO UNLOCK");
	lv_label_set_long_mode(ui->screen_main_label_slider_to_unclock, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->screen_main_label_slider_to_unclock, 300, 479);
	lv_obj_set_size(ui->screen_main_label_slider_to_unclock, 450, 38);
	lv_obj_set_scrollbar_mode(ui->screen_main_label_slider_to_unclock, LV_SCROLLBAR_MODE_OFF);

	//Write style for screen_main_label_slider_to_unclock, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->screen_main_label_slider_to_unclock, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->screen_main_label_slider_to_unclock, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->screen_main_label_slider_to_unclock, lv_color_hex(0xB01A9F), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->screen_main_label_slider_to_unclock, &lv_font_montserratMedium_28, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->screen_main_label_slider_to_unclock, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->screen_main_label_slider_to_unclock, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->screen_main_label_slider_to_unclock, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->screen_main_label_slider_to_unclock, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->screen_main_label_slider_to_unclock, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->screen_main_label_slider_to_unclock, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->screen_main_label_slider_to_unclock, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->screen_main_label_slider_to_unclock, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->screen_main_label_slider_to_unclock, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes screen_main_user_avatar
	ui->screen_main_user_avatar = lv_img_create(ui->screen_main_screen_slider_first_screen);
	lv_obj_add_flag(ui->screen_main_user_avatar, LV_OBJ_FLAG_CLICKABLE);
	lv_img_set_src(ui->screen_main_user_avatar, &_hex_pic_alpha_30x30);
	lv_img_set_pivot(ui->screen_main_user_avatar, 50,50);
	lv_img_set_angle(ui->screen_main_user_avatar, 0);
	lv_obj_set_pos(ui->screen_main_user_avatar, 504, 204);
	lv_obj_set_size(ui->screen_main_user_avatar, 30, 30);
	lv_obj_set_scrollbar_mode(ui->screen_main_user_avatar, LV_SCROLLBAR_MODE_OFF);

	//Write style for screen_main_user_avatar, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_img_opa(ui->screen_main_user_avatar, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes screen_main_set_main_clock
	ui->screen_main_set_main_clock = lv_btn_create(ui->screen_main_screen_slider_first_screen);
	ui->screen_main_set_main_clock_label = lv_label_create(ui->screen_main_set_main_clock);
	lv_label_set_text(ui->screen_main_set_main_clock_label, "");
	lv_label_set_long_mode(ui->screen_main_set_main_clock_label, LV_LABEL_LONG_WRAP);
	lv_obj_align(ui->screen_main_set_main_clock_label, LV_ALIGN_CENTER, 0, 0);
	lv_obj_set_style_pad_all(ui->screen_main_set_main_clock, 0, LV_STATE_DEFAULT);
	lv_obj_set_pos(ui->screen_main_set_main_clock, 411, 52);
	lv_obj_set_size(ui->screen_main_set_main_clock, 235, 48);
	lv_obj_set_scrollbar_mode(ui->screen_main_set_main_clock, LV_SCROLLBAR_MODE_OFF);

	//Write style for screen_main_set_main_clock, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->screen_main_set_main_clock, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui->screen_main_set_main_clock, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->screen_main_set_main_clock, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->screen_main_set_main_clock, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->screen_main_set_main_clock, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->screen_main_set_main_clock, &lv_font_montserratMedium_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->screen_main_set_main_clock, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);



	//Write codes screen_main_switch_cont_beep
	ui->screen_main_switch_cont_beep = lv_obj_create(ui->screen_main_screen_slider_second_screen);
	lv_obj_set_pos(ui->screen_main_switch_cont_beep, 14, 18);
	lv_obj_set_size(ui->screen_main_switch_cont_beep, 189, 200);
	lv_obj_set_scrollbar_mode(ui->screen_main_switch_cont_beep, LV_SCROLLBAR_MODE_OFF);

	//Write style for screen_main_switch_cont_beep, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->screen_main_switch_cont_beep, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_opa(ui->screen_main_switch_cont_beep, 115, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_color(ui->screen_main_switch_cont_beep, lv_color_hex(0x2F92DA), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->screen_main_switch_cont_beep, 30, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->screen_main_switch_cont_beep, 174, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->screen_main_switch_cont_beep, lv_color_hex(0xe9e9e9), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->screen_main_switch_cont_beep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->screen_main_switch_cont_beep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->screen_main_switch_cont_beep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->screen_main_switch_cont_beep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->screen_main_switch_cont_beep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes screen_main_sw_beep
	ui->screen_main_sw_beep = lv_switch_create(ui->screen_main_switch_cont_beep);
	lv_obj_set_pos(ui->screen_main_sw_beep, 54, 145);
	lv_obj_set_size(ui->screen_main_sw_beep, 80, 40);
	lv_obj_set_scrollbar_mode(ui->screen_main_sw_beep, LV_SCROLLBAR_MODE_OFF);

	//Write style for screen_main_sw_beep, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->screen_main_sw_beep, 141, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->screen_main_sw_beep, lv_color_hex(0x2FDAAE), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui->screen_main_sw_beep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->screen_main_sw_beep, 20, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->screen_main_sw_beep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write style for screen_main_sw_beep, Part: LV_PART_INDICATOR, State: LV_STATE_CHECKED.
	lv_obj_set_style_bg_opa(ui->screen_main_sw_beep, 255, LV_PART_INDICATOR|LV_STATE_CHECKED);
	lv_obj_set_style_bg_color(ui->screen_main_sw_beep, lv_color_hex(0x2195f6), LV_PART_INDICATOR|LV_STATE_CHECKED);
	lv_obj_set_style_border_width(ui->screen_main_sw_beep, 0, LV_PART_INDICATOR|LV_STATE_CHECKED);

	//Write style for screen_main_sw_beep, Part: LV_PART_KNOB, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->screen_main_sw_beep, 255, LV_PART_KNOB|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->screen_main_sw_beep, lv_color_hex(0xffffff), LV_PART_KNOB|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui->screen_main_sw_beep, 0, LV_PART_KNOB|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->screen_main_sw_beep, 100, LV_PART_KNOB|LV_STATE_DEFAULT);

	//Write codes screen_main_img_beep
	ui->screen_main_img_beep = lv_img_create(ui->screen_main_switch_cont_beep);
	lv_obj_add_flag(ui->screen_main_img_beep, LV_OBJ_FLAG_CLICKABLE);
	lv_img_set_src(ui->screen_main_img_beep, &_beep_alpha_25x25);
	lv_img_set_pivot(ui->screen_main_img_beep, 50,50);
	lv_img_set_angle(ui->screen_main_img_beep, 0);
	lv_obj_set_pos(ui->screen_main_img_beep, 75, 63);
	lv_obj_set_size(ui->screen_main_img_beep, 25, 25);
	lv_obj_set_scrollbar_mode(ui->screen_main_img_beep, LV_SCROLLBAR_MODE_OFF);

	//Write style for screen_main_img_beep, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_img_opa(ui->screen_main_img_beep, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes screen_main_label_beep
	ui->screen_main_label_beep = lv_label_create(ui->screen_main_switch_cont_beep);
	lv_label_set_text(ui->screen_main_label_beep, "BEEP");
	lv_label_set_long_mode(ui->screen_main_label_beep, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->screen_main_label_beep, 44, 18);
	lv_obj_set_size(ui->screen_main_label_beep, 100, 32);
	lv_obj_set_scrollbar_mode(ui->screen_main_label_beep, LV_SCROLLBAR_MODE_OFF);

	//Write style for screen_main_label_beep, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->screen_main_label_beep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->screen_main_label_beep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->screen_main_label_beep, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->screen_main_label_beep, &lv_font_montserratMedium_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->screen_main_label_beep, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->screen_main_label_beep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->screen_main_label_beep, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->screen_main_label_beep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->screen_main_label_beep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->screen_main_label_beep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->screen_main_label_beep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->screen_main_label_beep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->screen_main_label_beep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes screen_main_switch_cont_led_1
	ui->screen_main_switch_cont_led_1 = lv_obj_create(ui->screen_main_screen_slider_second_screen);
	lv_obj_set_pos(ui->screen_main_switch_cont_led_1, 285, 18);
	lv_obj_set_size(ui->screen_main_switch_cont_led_1, 191, 205);
	lv_obj_set_scrollbar_mode(ui->screen_main_switch_cont_led_1, LV_SCROLLBAR_MODE_OFF);

	//Write style for screen_main_switch_cont_led_1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->screen_main_switch_cont_led_1, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_opa(ui->screen_main_switch_cont_led_1, 115, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_color(ui->screen_main_switch_cont_led_1, lv_color_hex(0x2F92DA), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->screen_main_switch_cont_led_1, 30, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->screen_main_switch_cont_led_1, 174, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->screen_main_switch_cont_led_1, lv_color_hex(0xe9e9e9), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->screen_main_switch_cont_led_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->screen_main_switch_cont_led_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->screen_main_switch_cont_led_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->screen_main_switch_cont_led_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->screen_main_switch_cont_led_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes screen_main_sw_LED_1
	ui->screen_main_sw_LED_1 = lv_switch_create(ui->screen_main_switch_cont_led_1);
	lv_obj_set_pos(ui->screen_main_sw_LED_1, 51, 143);
	lv_obj_set_size(ui->screen_main_sw_LED_1, 80, 40);
	lv_obj_set_scrollbar_mode(ui->screen_main_sw_LED_1, LV_SCROLLBAR_MODE_OFF);

	//Write style for screen_main_sw_LED_1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->screen_main_sw_LED_1, 141, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->screen_main_sw_LED_1, lv_color_hex(0x2FDAAE), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui->screen_main_sw_LED_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->screen_main_sw_LED_1, 20, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->screen_main_sw_LED_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write style for screen_main_sw_LED_1, Part: LV_PART_INDICATOR, State: LV_STATE_CHECKED.
	lv_obj_set_style_bg_opa(ui->screen_main_sw_LED_1, 255, LV_PART_INDICATOR|LV_STATE_CHECKED);
	lv_obj_set_style_bg_color(ui->screen_main_sw_LED_1, lv_color_hex(0x2195f6), LV_PART_INDICATOR|LV_STATE_CHECKED);
	lv_obj_set_style_border_width(ui->screen_main_sw_LED_1, 0, LV_PART_INDICATOR|LV_STATE_CHECKED);

	//Write style for screen_main_sw_LED_1, Part: LV_PART_KNOB, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->screen_main_sw_LED_1, 255, LV_PART_KNOB|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->screen_main_sw_LED_1, lv_color_hex(0xffffff), LV_PART_KNOB|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui->screen_main_sw_LED_1, 0, LV_PART_KNOB|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->screen_main_sw_LED_1, 100, LV_PART_KNOB|LV_STATE_DEFAULT);

	//Write codes screen_main_img_LED_1
	ui->screen_main_img_LED_1 = lv_img_create(ui->screen_main_switch_cont_led_1);
	lv_obj_add_flag(ui->screen_main_img_LED_1, LV_OBJ_FLAG_CLICKABLE);
	lv_img_set_src(ui->screen_main_img_LED_1, &_led_alpha_25x25);
	lv_img_set_pivot(ui->screen_main_img_LED_1, 50,50);
	lv_img_set_angle(ui->screen_main_img_LED_1, 0);
	lv_obj_set_pos(ui->screen_main_img_LED_1, 83, 64);
	lv_obj_set_size(ui->screen_main_img_LED_1, 25, 25);
	lv_obj_set_scrollbar_mode(ui->screen_main_img_LED_1, LV_SCROLLBAR_MODE_OFF);

	//Write style for screen_main_img_LED_1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_img_opa(ui->screen_main_img_LED_1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes screen_main_label_LED_1
	ui->screen_main_label_LED_1 = lv_label_create(ui->screen_main_switch_cont_led_1);
	lv_label_set_text(ui->screen_main_label_LED_1, "LED_1");
	lv_label_set_long_mode(ui->screen_main_label_LED_1, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->screen_main_label_LED_1, 48, 13);
	lv_obj_set_size(ui->screen_main_label_LED_1, 100, 32);
	lv_obj_set_scrollbar_mode(ui->screen_main_label_LED_1, LV_SCROLLBAR_MODE_OFF);

	//Write style for screen_main_label_LED_1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->screen_main_label_LED_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->screen_main_label_LED_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->screen_main_label_LED_1, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->screen_main_label_LED_1, &lv_font_montserratMedium_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->screen_main_label_LED_1, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->screen_main_label_LED_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->screen_main_label_LED_1, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->screen_main_label_LED_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->screen_main_label_LED_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->screen_main_label_LED_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->screen_main_label_LED_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->screen_main_label_LED_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->screen_main_label_LED_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes screen_main_switch_cont_led_2
	ui->screen_main_switch_cont_led_2 = lv_obj_create(ui->screen_main_screen_slider_second_screen);
	lv_obj_set_pos(ui->screen_main_switch_cont_led_2, 549, 13);
	lv_obj_set_size(ui->screen_main_switch_cont_led_2, 199, 213);
	lv_obj_set_scrollbar_mode(ui->screen_main_switch_cont_led_2, LV_SCROLLBAR_MODE_OFF);

	//Write style for screen_main_switch_cont_led_2, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->screen_main_switch_cont_led_2, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_opa(ui->screen_main_switch_cont_led_2, 115, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_color(ui->screen_main_switch_cont_led_2, lv_color_hex(0x2F92DA), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->screen_main_switch_cont_led_2, 30, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->screen_main_switch_cont_led_2, 174, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->screen_main_switch_cont_led_2, lv_color_hex(0xe9e9e9), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->screen_main_switch_cont_led_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->screen_main_switch_cont_led_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->screen_main_switch_cont_led_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->screen_main_switch_cont_led_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->screen_main_switch_cont_led_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes screen_main_sw_LED_2
	ui->screen_main_sw_LED_2 = lv_switch_create(ui->screen_main_switch_cont_led_2);
	lv_obj_set_pos(ui->screen_main_sw_LED_2, 60, 150);
	lv_obj_set_size(ui->screen_main_sw_LED_2, 80, 40);
	lv_obj_set_scrollbar_mode(ui->screen_main_sw_LED_2, LV_SCROLLBAR_MODE_OFF);

	//Write style for screen_main_sw_LED_2, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->screen_main_sw_LED_2, 141, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->screen_main_sw_LED_2, lv_color_hex(0x2FDAAE), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui->screen_main_sw_LED_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->screen_main_sw_LED_2, 20, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->screen_main_sw_LED_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write style for screen_main_sw_LED_2, Part: LV_PART_INDICATOR, State: LV_STATE_CHECKED.
	lv_obj_set_style_bg_opa(ui->screen_main_sw_LED_2, 255, LV_PART_INDICATOR|LV_STATE_CHECKED);
	lv_obj_set_style_bg_color(ui->screen_main_sw_LED_2, lv_color_hex(0x2195f6), LV_PART_INDICATOR|LV_STATE_CHECKED);
	lv_obj_set_style_border_width(ui->screen_main_sw_LED_2, 0, LV_PART_INDICATOR|LV_STATE_CHECKED);

	//Write style for screen_main_sw_LED_2, Part: LV_PART_KNOB, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->screen_main_sw_LED_2, 255, LV_PART_KNOB|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->screen_main_sw_LED_2, lv_color_hex(0xffffff), LV_PART_KNOB|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui->screen_main_sw_LED_2, 0, LV_PART_KNOB|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->screen_main_sw_LED_2, 100, LV_PART_KNOB|LV_STATE_DEFAULT);

	//Write codes screen_main_img_LED_2
	ui->screen_main_img_LED_2 = lv_img_create(ui->screen_main_switch_cont_led_2);
	lv_obj_add_flag(ui->screen_main_img_LED_2, LV_OBJ_FLAG_CLICKABLE);
	lv_img_set_src(ui->screen_main_img_LED_2, &_led_alpha_25x25);
	lv_img_set_pivot(ui->screen_main_img_LED_2, 50,50);
	lv_img_set_angle(ui->screen_main_img_LED_2, 0);
	lv_obj_set_pos(ui->screen_main_img_LED_2, 85, 68);
	lv_obj_set_size(ui->screen_main_img_LED_2, 25, 25);
	lv_obj_set_scrollbar_mode(ui->screen_main_img_LED_2, LV_SCROLLBAR_MODE_OFF);

	//Write style for screen_main_img_LED_2, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_img_opa(ui->screen_main_img_LED_2, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes screen_main_label_LED_2
	ui->screen_main_label_LED_2 = lv_label_create(ui->screen_main_switch_cont_led_2);
	lv_label_set_text(ui->screen_main_label_LED_2, "LED_2");
	lv_label_set_long_mode(ui->screen_main_label_LED_2, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->screen_main_label_LED_2, 51, 12);
	lv_obj_set_size(ui->screen_main_label_LED_2, 100, 26);
	lv_obj_set_scrollbar_mode(ui->screen_main_label_LED_2, LV_SCROLLBAR_MODE_OFF);

	//Write style for screen_main_label_LED_2, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->screen_main_label_LED_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->screen_main_label_LED_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->screen_main_label_LED_2, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->screen_main_label_LED_2, &lv_font_montserratMedium_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->screen_main_label_LED_2, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->screen_main_label_LED_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->screen_main_label_LED_2, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->screen_main_label_LED_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->screen_main_label_LED_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->screen_main_label_LED_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->screen_main_label_LED_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->screen_main_label_LED_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->screen_main_label_LED_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes screen_main_switch_cont_pwm_led_2
	ui->screen_main_switch_cont_pwm_led_2 = lv_obj_create(ui->screen_main_screen_slider_second_screen);
	lv_obj_set_pos(ui->screen_main_switch_cont_pwm_led_2, 6, 451);
	lv_obj_set_size(ui->screen_main_switch_cont_pwm_led_2, 1011, 142);
	lv_obj_set_scrollbar_mode(ui->screen_main_switch_cont_pwm_led_2, LV_SCROLLBAR_MODE_OFF);

	//Write style for screen_main_switch_cont_pwm_led_2, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->screen_main_switch_cont_pwm_led_2, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_opa(ui->screen_main_switch_cont_pwm_led_2, 115, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_color(ui->screen_main_switch_cont_pwm_led_2, lv_color_hex(0x2F92DA), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->screen_main_switch_cont_pwm_led_2, 30, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->screen_main_switch_cont_pwm_led_2, 174, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->screen_main_switch_cont_pwm_led_2, lv_color_hex(0xe9e9e9), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->screen_main_switch_cont_pwm_led_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->screen_main_switch_cont_pwm_led_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->screen_main_switch_cont_pwm_led_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->screen_main_switch_cont_pwm_led_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->screen_main_switch_cont_pwm_led_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes screen_main_slider_pwm_LED_2_LIGHT
	ui->screen_main_slider_pwm_LED_2_LIGHT = lv_slider_create(ui->screen_main_switch_cont_pwm_led_2);
	lv_slider_set_range(ui->screen_main_slider_pwm_LED_2_LIGHT, 0,1000);
	lv_slider_set_value(ui->screen_main_slider_pwm_LED_2_LIGHT, 500, false);
	lv_obj_set_pos(ui->screen_main_slider_pwm_LED_2_LIGHT, 16, 75);
	lv_obj_set_size(ui->screen_main_slider_pwm_LED_2_LIGHT, 966, 31);
	lv_obj_set_scrollbar_mode(ui->screen_main_slider_pwm_LED_2_LIGHT, LV_SCROLLBAR_MODE_OFF);

	//Write style for screen_main_slider_pwm_LED_2_LIGHT, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->screen_main_slider_pwm_LED_2_LIGHT, 60, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->screen_main_slider_pwm_LED_2_LIGHT, lv_color_hex(0x2F35DA), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->screen_main_slider_pwm_LED_2_LIGHT, 50, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_outline_width(ui->screen_main_slider_pwm_LED_2_LIGHT, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->screen_main_slider_pwm_LED_2_LIGHT, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write style for screen_main_slider_pwm_LED_2_LIGHT, Part: LV_PART_INDICATOR, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->screen_main_slider_pwm_LED_2_LIGHT, 255, LV_PART_INDICATOR|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->screen_main_slider_pwm_LED_2_LIGHT, lv_color_hex(0x2195f6), LV_PART_INDICATOR|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->screen_main_slider_pwm_LED_2_LIGHT, 50, LV_PART_INDICATOR|LV_STATE_DEFAULT);

	//Write style for screen_main_slider_pwm_LED_2_LIGHT, Part: LV_PART_KNOB, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->screen_main_slider_pwm_LED_2_LIGHT, 255, LV_PART_KNOB|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->screen_main_slider_pwm_LED_2_LIGHT, lv_color_hex(0x2195f6), LV_PART_KNOB|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->screen_main_slider_pwm_LED_2_LIGHT, 50, LV_PART_KNOB|LV_STATE_DEFAULT);

	//Write codes screen_main_label_LED_2_LIGHT
	ui->screen_main_label_LED_2_LIGHT = lv_label_create(ui->screen_main_switch_cont_pwm_led_2);
	lv_label_set_text(ui->screen_main_label_LED_2_LIGHT, "LED_2_LIGHT");
	lv_label_set_long_mode(ui->screen_main_label_LED_2_LIGHT, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->screen_main_label_LED_2_LIGHT, 253, 11);
	lv_obj_set_size(ui->screen_main_label_LED_2_LIGHT, 454, 39);
	lv_obj_set_scrollbar_mode(ui->screen_main_label_LED_2_LIGHT, LV_SCROLLBAR_MODE_OFF);

	//Write style for screen_main_label_LED_2_LIGHT, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->screen_main_label_LED_2_LIGHT, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->screen_main_label_LED_2_LIGHT, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->screen_main_label_LED_2_LIGHT, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->screen_main_label_LED_2_LIGHT, &lv_font_montserratMedium_30, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->screen_main_label_LED_2_LIGHT, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->screen_main_label_LED_2_LIGHT, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->screen_main_label_LED_2_LIGHT, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->screen_main_label_LED_2_LIGHT, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->screen_main_label_LED_2_LIGHT, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->screen_main_label_LED_2_LIGHT, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->screen_main_label_LED_2_LIGHT, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->screen_main_label_LED_2_LIGHT, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->screen_main_label_LED_2_LIGHT, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes screen_main_switch_cont_led_3
	ui->screen_main_switch_cont_led_3 = lv_obj_create(ui->screen_main_screen_slider_second_screen);
	lv_obj_set_pos(ui->screen_main_switch_cont_led_3, 808, 13);
	lv_obj_set_size(ui->screen_main_switch_cont_led_3, 199, 213);
	lv_obj_set_scrollbar_mode(ui->screen_main_switch_cont_led_3, LV_SCROLLBAR_MODE_OFF);

	//Write style for screen_main_switch_cont_led_3, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->screen_main_switch_cont_led_3, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_opa(ui->screen_main_switch_cont_led_3, 115, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_color(ui->screen_main_switch_cont_led_3, lv_color_hex(0x2F92DA), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->screen_main_switch_cont_led_3, 30, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->screen_main_switch_cont_led_3, 174, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->screen_main_switch_cont_led_3, lv_color_hex(0xe9e9e9), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->screen_main_switch_cont_led_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->screen_main_switch_cont_led_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->screen_main_switch_cont_led_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->screen_main_switch_cont_led_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->screen_main_switch_cont_led_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes screen_main_sw_LED_3
	ui->screen_main_sw_LED_3 = lv_switch_create(ui->screen_main_switch_cont_led_3);
	lv_obj_set_pos(ui->screen_main_sw_LED_3, 60, 150);
	lv_obj_set_size(ui->screen_main_sw_LED_3, 80, 40);
	lv_obj_set_scrollbar_mode(ui->screen_main_sw_LED_3, LV_SCROLLBAR_MODE_OFF);

	//Write style for screen_main_sw_LED_3, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->screen_main_sw_LED_3, 141, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->screen_main_sw_LED_3, lv_color_hex(0x2FDAAE), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui->screen_main_sw_LED_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->screen_main_sw_LED_3, 20, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->screen_main_sw_LED_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write style for screen_main_sw_LED_3, Part: LV_PART_INDICATOR, State: LV_STATE_CHECKED.
	lv_obj_set_style_bg_opa(ui->screen_main_sw_LED_3, 255, LV_PART_INDICATOR|LV_STATE_CHECKED);
	lv_obj_set_style_bg_color(ui->screen_main_sw_LED_3, lv_color_hex(0x2195f6), LV_PART_INDICATOR|LV_STATE_CHECKED);
	lv_obj_set_style_border_width(ui->screen_main_sw_LED_3, 0, LV_PART_INDICATOR|LV_STATE_CHECKED);

	//Write style for screen_main_sw_LED_3, Part: LV_PART_KNOB, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->screen_main_sw_LED_3, 255, LV_PART_KNOB|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->screen_main_sw_LED_3, lv_color_hex(0xffffff), LV_PART_KNOB|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui->screen_main_sw_LED_3, 0, LV_PART_KNOB|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->screen_main_sw_LED_3, 100, LV_PART_KNOB|LV_STATE_DEFAULT);

	//Write codes screen_main_img_LED_3
	ui->screen_main_img_LED_3 = lv_img_create(ui->screen_main_switch_cont_led_3);
	lv_obj_add_flag(ui->screen_main_img_LED_3, LV_OBJ_FLAG_CLICKABLE);
	lv_img_set_src(ui->screen_main_img_LED_3, &_led_alpha_25x25);
	lv_img_set_pivot(ui->screen_main_img_LED_3, 50,50);
	lv_img_set_angle(ui->screen_main_img_LED_3, 0);
	lv_obj_set_pos(ui->screen_main_img_LED_3, 88, 70);
	lv_obj_set_size(ui->screen_main_img_LED_3, 25, 25);
	lv_obj_set_scrollbar_mode(ui->screen_main_img_LED_3, LV_SCROLLBAR_MODE_OFF);

	//Write style for screen_main_img_LED_3, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_img_opa(ui->screen_main_img_LED_3, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes screen_main_label_LED_3
	ui->screen_main_label_LED_3 = lv_label_create(ui->screen_main_switch_cont_led_3);
	lv_label_set_text(ui->screen_main_label_LED_3, "LED_3");
	lv_label_set_long_mode(ui->screen_main_label_LED_3, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->screen_main_label_LED_3, 51, 12);
	lv_obj_set_size(ui->screen_main_label_LED_3, 100, 26);
	lv_obj_set_scrollbar_mode(ui->screen_main_label_LED_3, LV_SCROLLBAR_MODE_OFF);

	//Write style for screen_main_label_LED_3, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->screen_main_label_LED_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->screen_main_label_LED_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->screen_main_label_LED_3, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->screen_main_label_LED_3, &lv_font_montserratMedium_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->screen_main_label_LED_3, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->screen_main_label_LED_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->screen_main_label_LED_3, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->screen_main_label_LED_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->screen_main_label_LED_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->screen_main_label_LED_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->screen_main_label_LED_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->screen_main_label_LED_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->screen_main_label_LED_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes screen_main_switch_cont_pwm_beep_sound
	ui->screen_main_switch_cont_pwm_beep_sound = lv_obj_create(ui->screen_main_screen_slider_second_screen);
	lv_obj_set_pos(ui->screen_main_switch_cont_pwm_beep_sound, 8, 276);
	lv_obj_set_size(ui->screen_main_switch_cont_pwm_beep_sound, 1009, 145);
	lv_obj_set_scrollbar_mode(ui->screen_main_switch_cont_pwm_beep_sound, LV_SCROLLBAR_MODE_OFF);

	//Write style for screen_main_switch_cont_pwm_beep_sound, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->screen_main_switch_cont_pwm_beep_sound, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_opa(ui->screen_main_switch_cont_pwm_beep_sound, 115, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_color(ui->screen_main_switch_cont_pwm_beep_sound, lv_color_hex(0x2F92DA), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->screen_main_switch_cont_pwm_beep_sound, 30, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->screen_main_switch_cont_pwm_beep_sound, 174, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->screen_main_switch_cont_pwm_beep_sound, lv_color_hex(0xe9e9e9), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->screen_main_switch_cont_pwm_beep_sound, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->screen_main_switch_cont_pwm_beep_sound, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->screen_main_switch_cont_pwm_beep_sound, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->screen_main_switch_cont_pwm_beep_sound, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->screen_main_switch_cont_pwm_beep_sound, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes screen_main_slider_pwm_BEEP_SOUND
	ui->screen_main_slider_pwm_BEEP_SOUND = lv_slider_create(ui->screen_main_switch_cont_pwm_beep_sound);
	lv_slider_set_range(ui->screen_main_slider_pwm_BEEP_SOUND, 0,1000);
	lv_slider_set_value(ui->screen_main_slider_pwm_BEEP_SOUND, 500, false);
	lv_obj_set_pos(ui->screen_main_slider_pwm_BEEP_SOUND, 14, 81);
	lv_obj_set_size(ui->screen_main_slider_pwm_BEEP_SOUND, 970, 31);
	lv_obj_set_scrollbar_mode(ui->screen_main_slider_pwm_BEEP_SOUND, LV_SCROLLBAR_MODE_OFF);

	//Write style for screen_main_slider_pwm_BEEP_SOUND, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->screen_main_slider_pwm_BEEP_SOUND, 60, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->screen_main_slider_pwm_BEEP_SOUND, lv_color_hex(0x2F35DA), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->screen_main_slider_pwm_BEEP_SOUND, 50, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_outline_width(ui->screen_main_slider_pwm_BEEP_SOUND, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->screen_main_slider_pwm_BEEP_SOUND, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write style for screen_main_slider_pwm_BEEP_SOUND, Part: LV_PART_INDICATOR, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->screen_main_slider_pwm_BEEP_SOUND, 255, LV_PART_INDICATOR|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->screen_main_slider_pwm_BEEP_SOUND, lv_color_hex(0x2195f6), LV_PART_INDICATOR|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->screen_main_slider_pwm_BEEP_SOUND, 50, LV_PART_INDICATOR|LV_STATE_DEFAULT);

	//Write style for screen_main_slider_pwm_BEEP_SOUND, Part: LV_PART_KNOB, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->screen_main_slider_pwm_BEEP_SOUND, 255, LV_PART_KNOB|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->screen_main_slider_pwm_BEEP_SOUND, lv_color_hex(0x2195f6), LV_PART_KNOB|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->screen_main_slider_pwm_BEEP_SOUND, 50, LV_PART_KNOB|LV_STATE_DEFAULT);

	//Write codes screen_main_label_BEEP_SOUND
	ui->screen_main_label_BEEP_SOUND = lv_label_create(ui->screen_main_switch_cont_pwm_beep_sound);
	lv_label_set_text(ui->screen_main_label_BEEP_SOUND, "BEEP_SOUND");
	lv_label_set_long_mode(ui->screen_main_label_BEEP_SOUND, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->screen_main_label_BEEP_SOUND, 255, 12);
	lv_obj_set_size(ui->screen_main_label_BEEP_SOUND, 454, 39);
	lv_obj_set_scrollbar_mode(ui->screen_main_label_BEEP_SOUND, LV_SCROLLBAR_MODE_OFF);

	//Write style for screen_main_label_BEEP_SOUND, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->screen_main_label_BEEP_SOUND, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->screen_main_label_BEEP_SOUND, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->screen_main_label_BEEP_SOUND, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->screen_main_label_BEEP_SOUND, &lv_font_montserratMedium_30, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->screen_main_label_BEEP_SOUND, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->screen_main_label_BEEP_SOUND, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->screen_main_label_BEEP_SOUND, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->screen_main_label_BEEP_SOUND, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->screen_main_label_BEEP_SOUND, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->screen_main_label_BEEP_SOUND, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->screen_main_label_BEEP_SOUND, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->screen_main_label_BEEP_SOUND, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->screen_main_label_BEEP_SOUND, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Update current screen layout.
	lv_obj_update_layout(ui->screen_main);

	
	//Init events for screen.
	events_init_screen_main(ui);
}
