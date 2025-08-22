#include "led.h"

/*
led2 pd4 高点平点亮
*/

void led_init(void){
	/*mcu_led2*/
	rcu_periph_clock_enable(RCU_GPIOD);
	gpio_mode_set(GPIOD, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, GPIO_PIN_4);
	gpio_output_options_set(GPIOD, GPIO_OTYPE_PP, GPIO_OSPEED_MAX, GPIO_PIN_4);
	/*base_led1*/
	rcu_periph_clock_enable(RCU_GPIOA);
	gpio_mode_set(GPIOA, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, GPIO_PIN_8);
	gpio_output_options_set(GPIOA, GPIO_OTYPE_PP, GPIO_OSPEED_MAX, GPIO_PIN_8);
	/*base_led2*/
	rcu_periph_clock_enable(RCU_GPIOB);
	gpio_mode_set(GPIOB, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, GPIO_PIN_13);
	gpio_output_options_set(GPIOB, GPIO_OTYPE_PP, GPIO_OSPEED_MAX, GPIO_PIN_13);
}



void main_led_2_on(void){
	gpio_bit_set(GPIOD, GPIO_PIN_4);
}

void main_led_2_off(void){
	gpio_bit_reset(GPIOD, GPIO_PIN_4);
}

void main_led_2_toggle(void){
	gpio_bit_toggle(GPIOD, GPIO_PIN_4);
}

void led_1_toggle(void){
	gpio_bit_toggle(GPIOA, GPIO_PIN_8);
}

void led_2_toggle(void){
	gpio_bit_toggle(GPIOB, GPIO_PIN_13);
}
