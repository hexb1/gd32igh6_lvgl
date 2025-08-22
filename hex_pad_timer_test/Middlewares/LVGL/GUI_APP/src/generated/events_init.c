/*
* Copyright 2025 NXP
* NXP Confidential and Proprietary. This software is owned or controlled by NXP and may only be used strictly in
* accordance with the applicable license terms. By expressly accepting such terms or by downloading, installing,
* activating and/or otherwise using the software, you are agreeing that you have read, and that you agree to
* comply with and are bound by, such license terms.  If you do not agree to be bound by the applicable license
* terms, then you may not retain, install, activate or otherwise use the software.
*/

#include "events_init.h"
#include <stdio.h>
#include "lvgl.h"
#include "usart.h"
#include "sys.h"
#include "beep.h"
#include "led.h"
#include "systick.h"



static uint8_t beep_is_open =0;
static uint8_t led_2_is_open =0;

extern int screen_main_main_screen_clock_hour_value;
extern int screen_main_main_screen_clock_min_value;
extern int screen_main_main_screen_clock_sec_value;
extern char screen_main_main_screen_clock_meridiem[];

static void screen_main_event_handler (lv_event_t *e)
{
	lv_event_code_t code = lv_event_get_code(e);

	switch (code) {
	case LV_EVENT_PRESSED:
	{
		//Write the load screen code.
	    lv_obj_t * act_scr = lv_scr_act();
	    lv_disp_t * d = lv_obj_get_disp(act_scr);
	    if (d->prev_scr == NULL && (d->scr_to_load == NULL || d->scr_to_load == act_scr)) {
	        if (guider_ui.screen_set_clock_del == true) {
	          setup_scr_screen_set_clock(&guider_ui);
	        }
	        lv_scr_load_anim(guider_ui.screen_set_clock, LV_SCR_LOAD_ANIM_NONE, 200, 200, true);
	        guider_ui.screen_set_clock_del = true;
	    }
		break;
	}
	default:
		break;
	}
}

static void screen_main_set_main_clock_event_handler (lv_event_t *e)
{
	lv_event_code_t code = lv_event_get_code(e);

	switch (code) {
	case LV_EVENT_CLICKED:
	{
		//Write the load screen code.
	    lv_obj_t * act_scr = lv_scr_act();
	    lv_disp_t * d = lv_obj_get_disp(act_scr);
	    if (d->prev_scr == NULL && (d->scr_to_load == NULL || d->scr_to_load == act_scr)) {
	        if (guider_ui.screen_set_clock_del == true) {
	          setup_scr_screen_set_clock(&guider_ui);
	        }
	        lv_scr_load_anim(guider_ui.screen_set_clock, LV_SCR_LOAD_ANIM_FADE_ON, 10, 10, true);
	        guider_ui.screen_set_clock_del = true;
	    }
		break;
	}
	default:
		break;
	}
}

static void screen_main_sw_beep_event_handler (lv_event_t *e)
{
	lv_event_code_t code = lv_event_get_code(e);

		switch (code) {
			case LV_EVENT_CLICKED:{
					if(beep_is_open == 0){
						beep_on();
						beep_is_open = 1;
					}else{
						beep_off();
						beep_is_open = 0;
					}
				break;
			}
				default:
				break;
		}	
}

static void screen_main_sw_LED_1_event_handler (lv_event_t *e)
{
	lv_event_code_t code = lv_event_get_code(e);

	switch (code) {
	case LV_EVENT_CLICKED:
	{
		main_led_2_toggle();
		break;
	}
	default:
		break;
	}
}

static void screen_main_sw_LED_2_event_handler (lv_event_t *e)
{
	lv_event_code_t code = lv_event_get_code(e);
		switch (code) {
			case LV_EVENT_CLICKED:
			{
				if(led_2_is_open == 0){
					timer_channel_output_pulse_value_config(TIMER0, TIMER_CH_0, 1000);
					led_2_is_open = 1;
				}else{
					timer_channel_output_pulse_value_config(TIMER0, TIMER_CH_0, 0);
					led_2_is_open = 0;
				 }
				break;
			}
				default:
				break;
			}
}

static void screen_main_slider_pwm_LED_2_LIGHT_event_handler (lv_event_t *e)
{
	lv_event_code_t code = lv_event_get_code(e);
	if(led_2_is_open){
		switch (code) {
		case LV_EVENT_VALUE_CHANGED:{
			  lv_obj_t * slider = lv_event_get_target(e);
			  uint16_t vlaue =  lv_slider_get_value(slider);
			  timer_channel_output_pulse_value_config(TIMER0, TIMER_CH_0, vlaue);
			break;
		}
		default:
			break;
		}	
		
	}
	
}

static void screen_main_sw_LED_3_event_handler (lv_event_t *e)
{
	lv_event_code_t code = lv_event_get_code(e);

	switch (code) {
	case LV_EVENT_CLICKED:
	{
		led_2_toggle();
		break;
	}
	default:
		break;
	}
}

static void screen_main_slider_pwm_BEEP_SOUND_event_handler (lv_event_t *e)
{
	lv_event_code_t code = lv_event_get_code(e);
	if(beep_is_open){
		switch (code) {
		case LV_EVENT_VALUE_CHANGED:
		{
//			    lv_obj_t *slider = lv_event_get_target(e);
//				uint16_t value = lv_slider_get_value(slider);   

//				for (int i = 0; i < 10; i++) { 
//					printf("Ïì");
//					delay_1ms(value);
//					printf("²»Ïì");
//					delay_1ms(1000 - value);
//				}
			break;
		}
			default:
			break;
		}
	}
}
void events_init_screen_main(lv_ui *ui)
{
	lv_obj_add_event_cb(ui->screen_main, screen_main_event_handler, LV_EVENT_ALL, NULL);
	lv_obj_add_event_cb(ui->screen_main_set_main_clock, screen_main_set_main_clock_event_handler, LV_EVENT_ALL, NULL);
	lv_obj_add_event_cb(ui->screen_main_sw_beep, screen_main_sw_beep_event_handler, LV_EVENT_ALL, NULL);
	lv_obj_add_event_cb(ui->screen_main_sw_LED_1, screen_main_sw_LED_1_event_handler, LV_EVENT_ALL, NULL);
	lv_obj_add_event_cb(ui->screen_main_sw_LED_2, screen_main_sw_LED_2_event_handler, LV_EVENT_ALL, NULL);
	lv_obj_add_event_cb(ui->screen_main_slider_pwm_LED_2_LIGHT, screen_main_slider_pwm_LED_2_LIGHT_event_handler, LV_EVENT_ALL, NULL);
	lv_obj_add_event_cb(ui->screen_main_sw_LED_3, screen_main_sw_LED_3_event_handler, LV_EVENT_ALL, NULL);
	lv_obj_add_event_cb(ui->screen_main_slider_pwm_BEEP_SOUND, screen_main_slider_pwm_BEEP_SOUND_event_handler, LV_EVENT_ALL, NULL);
}
static void screen_set_clock_sw_main_menu_event_handler (lv_event_t *e)
{
	lv_event_code_t code = lv_event_get_code(e);

	switch (code) {
	case LV_EVENT_CLICKED:
	{
		//Write the load screen code.
	    lv_obj_t * act_scr = lv_scr_act();
	    lv_disp_t * d = lv_obj_get_disp(act_scr);
	    if (d->prev_scr == NULL && (d->scr_to_load == NULL || d->scr_to_load == act_scr)) {
	        if (guider_ui.screen_main_del == true) {
	          setup_scr_screen_main(&guider_ui);
	        }
	        lv_scr_load_anim(guider_ui.screen_main, LV_SCR_LOAD_ANIM_FADE_ON, 10, 10, true);
	        guider_ui.screen_main_del = true;
	    }
		break;
	}
	default:
		break;
	}
}
static void screen_set_clock_sw_set_hour_event_handler (lv_event_t *e)
{
	lv_event_code_t code = lv_event_get_code(e);

	switch (code) {
	case LV_EVENT_CLICKED:
	{
		uint16_t id = lv_dropdown_get_selected(guider_ui.screen_set_clock_sw_set_hour);
		switch(id) {
		case 1:
		{
			screen_main_main_screen_clock_hour_value = 1;
			lv_dclock_set_text_fmt(guider_ui.screen_main_main_screen_clock, "%02d:%02d:%02d %s", screen_main_main_screen_clock_hour_value, screen_main_main_screen_clock_min_value, screen_main_main_screen_clock_sec_value, screen_main_main_screen_clock_meridiem);
			break;
		}
		case 2:
		{
			screen_main_main_screen_clock_hour_value = 2;
			lv_dclock_set_text_fmt(guider_ui.screen_main_main_screen_clock, "%02d:%02d:%02d %s", screen_main_main_screen_clock_hour_value, screen_main_main_screen_clock_min_value, screen_main_main_screen_clock_sec_value, screen_main_main_screen_clock_meridiem);
			break;
		}
		case 3:
		{
			screen_main_main_screen_clock_hour_value = 3;
			lv_dclock_set_text_fmt(guider_ui.screen_main_main_screen_clock, "%02d:%02d:%02d %s", screen_main_main_screen_clock_hour_value, screen_main_main_screen_clock_min_value, screen_main_main_screen_clock_sec_value, screen_main_main_screen_clock_meridiem);
			break;
		}
		case 4:
		{
			screen_main_main_screen_clock_hour_value = 4;
			lv_dclock_set_text_fmt(guider_ui.screen_main_main_screen_clock, "%02d:%02d:%02d %s", screen_main_main_screen_clock_hour_value, screen_main_main_screen_clock_min_value, screen_main_main_screen_clock_sec_value, screen_main_main_screen_clock_meridiem);
			break;
		}
		case 5:
		{
			screen_main_main_screen_clock_hour_value = 5;
			lv_dclock_set_text_fmt(guider_ui.screen_main_main_screen_clock, "%02d:%02d:%02d %s", screen_main_main_screen_clock_hour_value, screen_main_main_screen_clock_min_value, screen_main_main_screen_clock_sec_value, screen_main_main_screen_clock_meridiem);
			break;
		}
		case 6:
		{
			screen_main_main_screen_clock_hour_value = 6;
			lv_dclock_set_text_fmt(guider_ui.screen_main_main_screen_clock, "%02d:%02d:%02d %s", screen_main_main_screen_clock_hour_value, screen_main_main_screen_clock_min_value, screen_main_main_screen_clock_sec_value, screen_main_main_screen_clock_meridiem);
			break;
		}
		case 7:
		{
			screen_main_main_screen_clock_hour_value = 7;
			lv_dclock_set_text_fmt(guider_ui.screen_main_main_screen_clock, "%02d:%02d:%02d %s", screen_main_main_screen_clock_hour_value, screen_main_main_screen_clock_min_value, screen_main_main_screen_clock_sec_value, screen_main_main_screen_clock_meridiem);
			break;
		}
		case 8:
		{
			screen_main_main_screen_clock_hour_value = 8;
			lv_dclock_set_text_fmt(guider_ui.screen_main_main_screen_clock, "%02d:%02d:%02d %s", screen_main_main_screen_clock_hour_value, screen_main_main_screen_clock_min_value, screen_main_main_screen_clock_sec_value, screen_main_main_screen_clock_meridiem);
			break;
		}
		case 9:
		{
			screen_main_main_screen_clock_hour_value = 9;
			lv_dclock_set_text_fmt(guider_ui.screen_main_main_screen_clock, "%02d:%02d:%02d %s", screen_main_main_screen_clock_hour_value, screen_main_main_screen_clock_min_value, screen_main_main_screen_clock_sec_value, screen_main_main_screen_clock_meridiem);
			break;
		}
		case 10:
		{
			screen_main_main_screen_clock_hour_value = 10;
			lv_dclock_set_text_fmt(guider_ui.screen_main_main_screen_clock, "%02d:%02d:%02d %s", screen_main_main_screen_clock_hour_value, screen_main_main_screen_clock_min_value, screen_main_main_screen_clock_sec_value, screen_main_main_screen_clock_meridiem);
			break;
		}
		case 11:
		{
			screen_main_main_screen_clock_hour_value = 11;
			lv_dclock_set_text_fmt(guider_ui.screen_main_main_screen_clock, "%02d:%02d:%02d %s", screen_main_main_screen_clock_hour_value, screen_main_main_screen_clock_min_value, screen_main_main_screen_clock_sec_value, screen_main_main_screen_clock_meridiem);
			break;
		}
		case 12:
		{
			screen_main_main_screen_clock_hour_value = 12;
			lv_dclock_set_text_fmt(guider_ui.screen_main_main_screen_clock, "%02d:%02d:%02d %s", screen_main_main_screen_clock_hour_value, screen_main_main_screen_clock_min_value, screen_main_main_screen_clock_sec_value, screen_main_main_screen_clock_meridiem);
			break;
		}
		default:
			break;
		}
		break;
	}
	default:
		break;
	}
}
static void screen_set_clock_sw_set_minute_event_handler (lv_event_t *e)
{
	lv_event_code_t code = lv_event_get_code(e);

	switch (code) {
	case LV_EVENT_CLICKED:
	{
		uint16_t id = lv_dropdown_get_selected(guider_ui.screen_set_clock_sw_set_minute);
		switch(id) {
		case 1:
		{
			screen_main_main_screen_clock_min_value = 1;
			lv_dclock_set_text_fmt(guider_ui.screen_main_main_screen_clock, "%02d:%02d:%02d %s", screen_main_main_screen_clock_hour_value, screen_main_main_screen_clock_min_value, screen_main_main_screen_clock_sec_value, screen_main_main_screen_clock_meridiem);
			break;

		}
		case 2:
		{
			screen_main_main_screen_clock_min_value = 2;
			lv_dclock_set_text_fmt(guider_ui.screen_main_main_screen_clock, "%02d:%02d:%02d %s", screen_main_main_screen_clock_hour_value, screen_main_main_screen_clock_min_value, screen_main_main_screen_clock_sec_value, screen_main_main_screen_clock_meridiem);
			break;
		}
		case 3:
		{
			screen_main_main_screen_clock_min_value = 3;
			lv_dclock_set_text_fmt(guider_ui.screen_main_main_screen_clock, "%02d:%02d:%02d %s", screen_main_main_screen_clock_hour_value, screen_main_main_screen_clock_min_value, screen_main_main_screen_clock_sec_value, screen_main_main_screen_clock_meridiem);
			break;
		}
		case 4:
		{
			screen_main_main_screen_clock_min_value = 4;
			lv_dclock_set_text_fmt(guider_ui.screen_main_main_screen_clock, "%02d:%02d:%02d %s", screen_main_main_screen_clock_hour_value, screen_main_main_screen_clock_min_value, screen_main_main_screen_clock_sec_value, screen_main_main_screen_clock_meridiem);
			break;
		}
		case 5:
		{
			screen_main_main_screen_clock_min_value = 5;
			lv_dclock_set_text_fmt(guider_ui.screen_main_main_screen_clock, "%02d:%02d:%02d %s", screen_main_main_screen_clock_hour_value, screen_main_main_screen_clock_min_value, screen_main_main_screen_clock_sec_value, screen_main_main_screen_clock_meridiem);
			break;
		}
		case 6:
		{
			screen_main_main_screen_clock_min_value = 6;
			lv_dclock_set_text_fmt(guider_ui.screen_main_main_screen_clock, "%02d:%02d:%02d %s", screen_main_main_screen_clock_hour_value, screen_main_main_screen_clock_min_value, screen_main_main_screen_clock_sec_value, screen_main_main_screen_clock_meridiem);
			break;
		}
		case 7:
		{
			screen_main_main_screen_clock_min_value = 7;
			lv_dclock_set_text_fmt(guider_ui.screen_main_main_screen_clock, "%02d:%02d:%02d %s", screen_main_main_screen_clock_hour_value, screen_main_main_screen_clock_min_value, screen_main_main_screen_clock_sec_value, screen_main_main_screen_clock_meridiem);
			break;
		}
		default:
			break;
		}
		break;
	}
	default:
		break;
	}
}
static void screen_set_clock_sw_set_second_event_handler (lv_event_t *e)
{
	lv_event_code_t code = lv_event_get_code(e);

	switch (code) {
	case LV_EVENT_CLICKED:
	{
		uint16_t id = lv_dropdown_get_selected(guider_ui.screen_set_clock_sw_set_second);
		switch(id) {
		case 1:
		{
			screen_main_main_screen_clock_sec_value = 1;
			lv_dclock_set_text_fmt(guider_ui.screen_main_main_screen_clock, "%02d:%02d:%02d %s", screen_main_main_screen_clock_hour_value, screen_main_main_screen_clock_min_value, screen_main_main_screen_clock_sec_value, screen_main_main_screen_clock_meridiem);
			break;
		}
		case 2:
		{
			screen_main_main_screen_clock_sec_value = 2;
			lv_dclock_set_text_fmt(guider_ui.screen_main_main_screen_clock, "%02d:%02d:%02d %s", screen_main_main_screen_clock_hour_value, screen_main_main_screen_clock_min_value, screen_main_main_screen_clock_sec_value, screen_main_main_screen_clock_meridiem);
			break;
		
		}	
		case 3:
		{
			screen_main_main_screen_clock_sec_value = 3;
			lv_dclock_set_text_fmt(guider_ui.screen_main_main_screen_clock, "%02d:%02d:%02d %s", screen_main_main_screen_clock_hour_value, screen_main_main_screen_clock_min_value, screen_main_main_screen_clock_sec_value, screen_main_main_screen_clock_meridiem);
			break;
		
		}	
		case 4:
		{
			screen_main_main_screen_clock_sec_value = 4;
			lv_dclock_set_text_fmt(guider_ui.screen_main_main_screen_clock, "%02d:%02d:%02d %s", screen_main_main_screen_clock_hour_value, screen_main_main_screen_clock_min_value, screen_main_main_screen_clock_sec_value, screen_main_main_screen_clock_meridiem);
			break;
		
		}	
		case 5:
		{
			screen_main_main_screen_clock_sec_value = 5;
			lv_dclock_set_text_fmt(guider_ui.screen_main_main_screen_clock, "%02d:%02d:%02d %s", screen_main_main_screen_clock_hour_value, screen_main_main_screen_clock_min_value, screen_main_main_screen_clock_sec_value, screen_main_main_screen_clock_meridiem);
			break;
		
		}	
		default:
			break;
		}
		break;
	}
	default:
		break;
	}
}
void events_init_screen_set_clock(lv_ui *ui)
{
	lv_obj_add_event_cb(ui->screen_set_clock_sw_main_menu, screen_set_clock_sw_main_menu_event_handler, LV_EVENT_ALL, NULL);
	lv_obj_add_event_cb(lv_dropdown_get_list(ui->screen_set_clock_sw_set_hour), screen_set_clock_sw_set_hour_event_handler, LV_EVENT_ALL, NULL);
	lv_obj_add_event_cb(lv_dropdown_get_list(ui->screen_set_clock_sw_set_minute), screen_set_clock_sw_set_minute_event_handler, LV_EVENT_ALL, NULL);
	lv_obj_add_event_cb(lv_dropdown_get_list(ui->screen_set_clock_sw_set_second), screen_set_clock_sw_set_second_event_handler, LV_EVENT_ALL, NULL);
}

void events_init(lv_ui *ui)
{

}
