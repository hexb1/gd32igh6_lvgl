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


void setup_scr_screen_set_clock(lv_ui *ui)
{
	//Write codes screen_set_clock
	ui->screen_set_clock = lv_obj_create(NULL);
	ui->g_kb_screen_set_clock = lv_keyboard_create(ui->screen_set_clock);
	lv_obj_add_event_cb(ui->g_kb_screen_set_clock, kb_event_cb, LV_EVENT_ALL, NULL);
	lv_obj_add_flag(ui->g_kb_screen_set_clock, LV_OBJ_FLAG_HIDDEN);
	lv_obj_set_style_text_font(ui->g_kb_screen_set_clock, &lv_font_simsun_18, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_size(ui->screen_set_clock, 1024, 600);
	lv_obj_set_scrollbar_mode(ui->screen_set_clock, LV_SCROLLBAR_MODE_OFF);

	//Write style for screen_set_clock, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->screen_set_clock, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->screen_set_clock, lv_color_hex(0xdbe7f1), LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes screen_set_clock_sw_main_menu
	ui->screen_set_clock_sw_main_menu = lv_btn_create(ui->screen_set_clock);
	ui->screen_set_clock_sw_main_menu_label = lv_label_create(ui->screen_set_clock_sw_main_menu);
	lv_label_set_text(ui->screen_set_clock_sw_main_menu_label, "main_menu");
	lv_label_set_long_mode(ui->screen_set_clock_sw_main_menu_label, LV_LABEL_LONG_WRAP);
	lv_obj_align(ui->screen_set_clock_sw_main_menu_label, LV_ALIGN_CENTER, 0, 0);
	lv_obj_set_style_pad_all(ui->screen_set_clock_sw_main_menu, 0, LV_STATE_DEFAULT);
	lv_obj_set_pos(ui->screen_set_clock_sw_main_menu, 408, 503);
	lv_obj_set_size(ui->screen_set_clock_sw_main_menu, 208, 50);
	lv_obj_set_scrollbar_mode(ui->screen_set_clock_sw_main_menu, LV_SCROLLBAR_MODE_OFF);

	//Write style for screen_set_clock_sw_main_menu, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->screen_set_clock_sw_main_menu, 57, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->screen_set_clock_sw_main_menu, lv_color_hex(0x2195f6), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui->screen_set_clock_sw_main_menu, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->screen_set_clock_sw_main_menu, 20, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->screen_set_clock_sw_main_menu, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->screen_set_clock_sw_main_menu, lv_color_hex(0xB01A9F), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->screen_set_clock_sw_main_menu, &lv_font_montserratMedium_28, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->screen_set_clock_sw_main_menu, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes screen_set_clock_sw_set_hour
	ui->screen_set_clock_sw_set_hour = lv_dropdown_create(ui->screen_set_clock);
	lv_dropdown_set_options(ui->screen_set_clock_sw_set_hour, "HOUR\n01\n02\n03\n04\n05\n06\n07\n08\n09\n10\n11\n12\n00");
	lv_obj_set_pos(ui->screen_set_clock_sw_set_hour, 170, 159);
	lv_obj_set_size(ui->screen_set_clock_sw_set_hour, 140, 40);
	lv_obj_set_scrollbar_mode(ui->screen_set_clock_sw_set_hour, LV_SCROLLBAR_MODE_OFF);

	//Write style for screen_set_clock_sw_set_hour, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_text_color(ui->screen_set_clock_sw_set_hour, lv_color_hex(0x2F35DA), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->screen_set_clock_sw_set_hour, &lv_font_montserratMedium_20, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui->screen_set_clock_sw_set_hour, 1, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_opa(ui->screen_set_clock_sw_set_hour, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_color(ui->screen_set_clock_sw_set_hour, lv_color_hex(0xe1e6ee), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->screen_set_clock_sw_set_hour, 8, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->screen_set_clock_sw_set_hour, 6, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->screen_set_clock_sw_set_hour, 6, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->screen_set_clock_sw_set_hour, 15, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->screen_set_clock_sw_set_hour, 112, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->screen_set_clock_sw_set_hour, lv_color_hex(0x2FDAAE), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->screen_set_clock_sw_set_hour, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write style state: LV_STATE_CHECKED for &style_screen_set_clock_sw_set_hour_extra_list_selected_checked
	static lv_style_t style_screen_set_clock_sw_set_hour_extra_list_selected_checked;
	ui_init_style(&style_screen_set_clock_sw_set_hour_extra_list_selected_checked);
	
	lv_style_set_text_color(&style_screen_set_clock_sw_set_hour_extra_list_selected_checked, lv_color_hex(0xffffff));
	lv_style_set_text_font(&style_screen_set_clock_sw_set_hour_extra_list_selected_checked, &lv_font_montserratMedium_12);
	lv_style_set_border_width(&style_screen_set_clock_sw_set_hour_extra_list_selected_checked, 1);
	lv_style_set_border_opa(&style_screen_set_clock_sw_set_hour_extra_list_selected_checked, 255);
	lv_style_set_border_color(&style_screen_set_clock_sw_set_hour_extra_list_selected_checked, lv_color_hex(0xe1e6ee));
	lv_style_set_radius(&style_screen_set_clock_sw_set_hour_extra_list_selected_checked, 3);
	lv_style_set_bg_opa(&style_screen_set_clock_sw_set_hour_extra_list_selected_checked, 255);
	lv_style_set_bg_color(&style_screen_set_clock_sw_set_hour_extra_list_selected_checked, lv_color_hex(0x00a1b5));
	lv_obj_add_style(lv_dropdown_get_list(ui->screen_set_clock_sw_set_hour), &style_screen_set_clock_sw_set_hour_extra_list_selected_checked, LV_PART_SELECTED|LV_STATE_CHECKED);

	//Write style state: LV_STATE_DEFAULT for &style_screen_set_clock_sw_set_hour_extra_list_main_default
	static lv_style_t style_screen_set_clock_sw_set_hour_extra_list_main_default;
	ui_init_style(&style_screen_set_clock_sw_set_hour_extra_list_main_default);
	
	lv_style_set_max_height(&style_screen_set_clock_sw_set_hour_extra_list_main_default, 90);
	lv_style_set_text_color(&style_screen_set_clock_sw_set_hour_extra_list_main_default, lv_color_hex(0x0D3055));
	lv_style_set_text_font(&style_screen_set_clock_sw_set_hour_extra_list_main_default, &lv_font_montserratMedium_12);
	lv_style_set_border_width(&style_screen_set_clock_sw_set_hour_extra_list_main_default, 1);
	lv_style_set_border_opa(&style_screen_set_clock_sw_set_hour_extra_list_main_default, 255);
	lv_style_set_border_color(&style_screen_set_clock_sw_set_hour_extra_list_main_default, lv_color_hex(0xe1e6ee));
	lv_style_set_radius(&style_screen_set_clock_sw_set_hour_extra_list_main_default, 3);
	lv_style_set_bg_opa(&style_screen_set_clock_sw_set_hour_extra_list_main_default, 255);
	lv_style_set_bg_color(&style_screen_set_clock_sw_set_hour_extra_list_main_default, lv_color_hex(0xffffff));
	lv_obj_add_style(lv_dropdown_get_list(ui->screen_set_clock_sw_set_hour), &style_screen_set_clock_sw_set_hour_extra_list_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write style state: LV_STATE_DEFAULT for &style_screen_set_clock_sw_set_hour_extra_list_scrollbar_default
	static lv_style_t style_screen_set_clock_sw_set_hour_extra_list_scrollbar_default;
	ui_init_style(&style_screen_set_clock_sw_set_hour_extra_list_scrollbar_default);
	
	lv_style_set_radius(&style_screen_set_clock_sw_set_hour_extra_list_scrollbar_default, 3);
	lv_style_set_bg_opa(&style_screen_set_clock_sw_set_hour_extra_list_scrollbar_default, 255);
	lv_style_set_bg_color(&style_screen_set_clock_sw_set_hour_extra_list_scrollbar_default, lv_color_hex(0x00ff00));
	lv_obj_add_style(lv_dropdown_get_list(ui->screen_set_clock_sw_set_hour), &style_screen_set_clock_sw_set_hour_extra_list_scrollbar_default, LV_PART_SCROLLBAR|LV_STATE_DEFAULT);

	//Write codes screen_set_clock_sw_set_minute
	ui->screen_set_clock_sw_set_minute = lv_dropdown_create(ui->screen_set_clock);
	lv_dropdown_set_options(ui->screen_set_clock_sw_set_minute, "MINUTE\n01\n02\n03\n04\n05\n06\n07\n08\n09\n10\n11\n12\n13\n14\n15\n16\n17\n18\n19\n20\n21\n22\n23\n24\n25\n26\n27\n28\n29\n30\n31\n32\n33\n34\n35\n36\n37\n38\n39\n40\n41\n42\n43\n44\n45\n46\n47\n48\n49\n50\n51\n52\n53\n54\n55\n56\n57\n58\n59\n00");
	lv_obj_set_pos(ui->screen_set_clock_sw_set_minute, 447, 159);
	lv_obj_set_size(ui->screen_set_clock_sw_set_minute, 140, 40);
	lv_obj_set_scrollbar_mode(ui->screen_set_clock_sw_set_minute, LV_SCROLLBAR_MODE_OFF);

	//Write style for screen_set_clock_sw_set_minute, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_text_color(ui->screen_set_clock_sw_set_minute, lv_color_hex(0x2F35DA), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->screen_set_clock_sw_set_minute, &lv_font_montserratMedium_20, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui->screen_set_clock_sw_set_minute, 1, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_opa(ui->screen_set_clock_sw_set_minute, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_color(ui->screen_set_clock_sw_set_minute, lv_color_hex(0xe1e6ee), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->screen_set_clock_sw_set_minute, 8, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->screen_set_clock_sw_set_minute, 6, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->screen_set_clock_sw_set_minute, 6, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->screen_set_clock_sw_set_minute, 15, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->screen_set_clock_sw_set_minute, 112, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->screen_set_clock_sw_set_minute, lv_color_hex(0x2FDAAE), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->screen_set_clock_sw_set_minute, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write style state: LV_STATE_CHECKED for &style_screen_set_clock_sw_set_minute_extra_list_selected_checked
	static lv_style_t style_screen_set_clock_sw_set_minute_extra_list_selected_checked;
	ui_init_style(&style_screen_set_clock_sw_set_minute_extra_list_selected_checked);
	
	lv_style_set_text_color(&style_screen_set_clock_sw_set_minute_extra_list_selected_checked, lv_color_hex(0xffffff));
	lv_style_set_text_font(&style_screen_set_clock_sw_set_minute_extra_list_selected_checked, &lv_font_montserratMedium_12);
	lv_style_set_border_width(&style_screen_set_clock_sw_set_minute_extra_list_selected_checked, 1);
	lv_style_set_border_opa(&style_screen_set_clock_sw_set_minute_extra_list_selected_checked, 255);
	lv_style_set_border_color(&style_screen_set_clock_sw_set_minute_extra_list_selected_checked, lv_color_hex(0xe1e6ee));
	lv_style_set_radius(&style_screen_set_clock_sw_set_minute_extra_list_selected_checked, 3);
	lv_style_set_bg_opa(&style_screen_set_clock_sw_set_minute_extra_list_selected_checked, 255);
	lv_style_set_bg_color(&style_screen_set_clock_sw_set_minute_extra_list_selected_checked, lv_color_hex(0x00a1b5));
	lv_obj_add_style(lv_dropdown_get_list(ui->screen_set_clock_sw_set_minute), &style_screen_set_clock_sw_set_minute_extra_list_selected_checked, LV_PART_SELECTED|LV_STATE_CHECKED);

	//Write style state: LV_STATE_DEFAULT for &style_screen_set_clock_sw_set_minute_extra_list_main_default
	static lv_style_t style_screen_set_clock_sw_set_minute_extra_list_main_default;
	ui_init_style(&style_screen_set_clock_sw_set_minute_extra_list_main_default);
	
	lv_style_set_max_height(&style_screen_set_clock_sw_set_minute_extra_list_main_default, 90);
	lv_style_set_text_color(&style_screen_set_clock_sw_set_minute_extra_list_main_default, lv_color_hex(0x0D3055));
	lv_style_set_text_font(&style_screen_set_clock_sw_set_minute_extra_list_main_default, &lv_font_montserratMedium_12);
	lv_style_set_border_width(&style_screen_set_clock_sw_set_minute_extra_list_main_default, 1);
	lv_style_set_border_opa(&style_screen_set_clock_sw_set_minute_extra_list_main_default, 255);
	lv_style_set_border_color(&style_screen_set_clock_sw_set_minute_extra_list_main_default, lv_color_hex(0xe1e6ee));
	lv_style_set_radius(&style_screen_set_clock_sw_set_minute_extra_list_main_default, 3);
	lv_style_set_bg_opa(&style_screen_set_clock_sw_set_minute_extra_list_main_default, 255);
	lv_style_set_bg_color(&style_screen_set_clock_sw_set_minute_extra_list_main_default, lv_color_hex(0xffffff));
	lv_obj_add_style(lv_dropdown_get_list(ui->screen_set_clock_sw_set_minute), &style_screen_set_clock_sw_set_minute_extra_list_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write style state: LV_STATE_DEFAULT for &style_screen_set_clock_sw_set_minute_extra_list_scrollbar_default
	static lv_style_t style_screen_set_clock_sw_set_minute_extra_list_scrollbar_default;
	ui_init_style(&style_screen_set_clock_sw_set_minute_extra_list_scrollbar_default);
	
	lv_style_set_radius(&style_screen_set_clock_sw_set_minute_extra_list_scrollbar_default, 3);
	lv_style_set_bg_opa(&style_screen_set_clock_sw_set_minute_extra_list_scrollbar_default, 255);
	lv_style_set_bg_color(&style_screen_set_clock_sw_set_minute_extra_list_scrollbar_default, lv_color_hex(0x00ff00));
	lv_obj_add_style(lv_dropdown_get_list(ui->screen_set_clock_sw_set_minute), &style_screen_set_clock_sw_set_minute_extra_list_scrollbar_default, LV_PART_SCROLLBAR|LV_STATE_DEFAULT);

	//Write codes screen_set_clock_sw_set_second
	ui->screen_set_clock_sw_set_second = lv_dropdown_create(ui->screen_set_clock);
	lv_dropdown_set_options(ui->screen_set_clock_sw_set_second, "SECOND\n01\n02\n03\n04\n05\n06\n07\n08\n09\n10\n11\n12\n13\n14\n15\n16\n17\n18\n19\n20\n21\n22\n23\n24\n25\n26\n27\n28\n29\n30\n31\n32\n33\n34\n35\n36\n37\n38\n39\n40\n41\n42\n43\n44\n45\n46\n47\n48\n49\n50\n51\n52\n53\n54\n55\n56\n57\n58\n59\n00");
	lv_obj_set_pos(ui->screen_set_clock_sw_set_second, 710, 159);
	lv_obj_set_size(ui->screen_set_clock_sw_set_second, 140, 40);
	lv_obj_set_scrollbar_mode(ui->screen_set_clock_sw_set_second, LV_SCROLLBAR_MODE_OFF);

	//Write style for screen_set_clock_sw_set_second, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_text_color(ui->screen_set_clock_sw_set_second, lv_color_hex(0x2F35DA), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->screen_set_clock_sw_set_second, &lv_font_montserratMedium_20, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui->screen_set_clock_sw_set_second, 1, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_opa(ui->screen_set_clock_sw_set_second, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_color(ui->screen_set_clock_sw_set_second, lv_color_hex(0xe1e6ee), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->screen_set_clock_sw_set_second, 8, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->screen_set_clock_sw_set_second, 6, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->screen_set_clock_sw_set_second, 6, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->screen_set_clock_sw_set_second, 15, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->screen_set_clock_sw_set_second, 112, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->screen_set_clock_sw_set_second, lv_color_hex(0x2FDAAE), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->screen_set_clock_sw_set_second, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write style state: LV_STATE_CHECKED for &style_screen_set_clock_sw_set_second_extra_list_selected_checked
	static lv_style_t style_screen_set_clock_sw_set_second_extra_list_selected_checked;
	ui_init_style(&style_screen_set_clock_sw_set_second_extra_list_selected_checked);
	
	lv_style_set_text_color(&style_screen_set_clock_sw_set_second_extra_list_selected_checked, lv_color_hex(0xffffff));
	lv_style_set_text_font(&style_screen_set_clock_sw_set_second_extra_list_selected_checked, &lv_font_montserratMedium_12);
	lv_style_set_border_width(&style_screen_set_clock_sw_set_second_extra_list_selected_checked, 1);
	lv_style_set_border_opa(&style_screen_set_clock_sw_set_second_extra_list_selected_checked, 255);
	lv_style_set_border_color(&style_screen_set_clock_sw_set_second_extra_list_selected_checked, lv_color_hex(0xe1e6ee));
	lv_style_set_radius(&style_screen_set_clock_sw_set_second_extra_list_selected_checked, 3);
	lv_style_set_bg_opa(&style_screen_set_clock_sw_set_second_extra_list_selected_checked, 255);
	lv_style_set_bg_color(&style_screen_set_clock_sw_set_second_extra_list_selected_checked, lv_color_hex(0x00a1b5));
	lv_obj_add_style(lv_dropdown_get_list(ui->screen_set_clock_sw_set_second), &style_screen_set_clock_sw_set_second_extra_list_selected_checked, LV_PART_SELECTED|LV_STATE_CHECKED);

	//Write style state: LV_STATE_DEFAULT for &style_screen_set_clock_sw_set_second_extra_list_main_default
	static lv_style_t style_screen_set_clock_sw_set_second_extra_list_main_default;
	ui_init_style(&style_screen_set_clock_sw_set_second_extra_list_main_default);
	
	lv_style_set_max_height(&style_screen_set_clock_sw_set_second_extra_list_main_default, 90);
	lv_style_set_text_color(&style_screen_set_clock_sw_set_second_extra_list_main_default, lv_color_hex(0x0D3055));
	lv_style_set_text_font(&style_screen_set_clock_sw_set_second_extra_list_main_default, &lv_font_montserratMedium_12);
	lv_style_set_border_width(&style_screen_set_clock_sw_set_second_extra_list_main_default, 1);
	lv_style_set_border_opa(&style_screen_set_clock_sw_set_second_extra_list_main_default, 255);
	lv_style_set_border_color(&style_screen_set_clock_sw_set_second_extra_list_main_default, lv_color_hex(0xe1e6ee));
	lv_style_set_radius(&style_screen_set_clock_sw_set_second_extra_list_main_default, 3);
	lv_style_set_bg_opa(&style_screen_set_clock_sw_set_second_extra_list_main_default, 255);
	lv_style_set_bg_color(&style_screen_set_clock_sw_set_second_extra_list_main_default, lv_color_hex(0xffffff));
	lv_obj_add_style(lv_dropdown_get_list(ui->screen_set_clock_sw_set_second), &style_screen_set_clock_sw_set_second_extra_list_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write style state: LV_STATE_DEFAULT for &style_screen_set_clock_sw_set_second_extra_list_scrollbar_default
	static lv_style_t style_screen_set_clock_sw_set_second_extra_list_scrollbar_default;
	ui_init_style(&style_screen_set_clock_sw_set_second_extra_list_scrollbar_default);
	
	lv_style_set_radius(&style_screen_set_clock_sw_set_second_extra_list_scrollbar_default, 3);
	lv_style_set_bg_opa(&style_screen_set_clock_sw_set_second_extra_list_scrollbar_default, 255);
	lv_style_set_bg_color(&style_screen_set_clock_sw_set_second_extra_list_scrollbar_default, lv_color_hex(0x00ff00));
	lv_obj_add_style(lv_dropdown_get_list(ui->screen_set_clock_sw_set_second), &style_screen_set_clock_sw_set_second_extra_list_scrollbar_default, LV_PART_SCROLLBAR|LV_STATE_DEFAULT);

	//Write codes screen_set_clock_label_set_clock
	ui->screen_set_clock_label_set_clock = lv_label_create(ui->screen_set_clock);
	lv_label_set_text(ui->screen_set_clock_label_set_clock, "SET CLOCK");
	lv_label_set_long_mode(ui->screen_set_clock_label_set_clock, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->screen_set_clock_label_set_clock, 397, 36);
	lv_obj_set_size(ui->screen_set_clock_label_set_clock, 231, 31);
	lv_obj_set_scrollbar_mode(ui->screen_set_clock_label_set_clock, LV_SCROLLBAR_MODE_OFF);

	//Write style for screen_set_clock_label_set_clock, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->screen_set_clock_label_set_clock, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->screen_set_clock_label_set_clock, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->screen_set_clock_label_set_clock, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->screen_set_clock_label_set_clock, &lv_font_montserratMedium_30, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->screen_set_clock_label_set_clock, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->screen_set_clock_label_set_clock, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->screen_set_clock_label_set_clock, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->screen_set_clock_label_set_clock, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->screen_set_clock_label_set_clock, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->screen_set_clock_label_set_clock, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->screen_set_clock_label_set_clock, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->screen_set_clock_label_set_clock, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->screen_set_clock_label_set_clock, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Update current screen layout.
	lv_obj_update_layout(ui->screen_set_clock);

	
	//Init events for screen.
	events_init_screen_set_clock(ui);
}
