#include "beep.h"

void beep_init(void){
	rcu_periph_clock_enable(RCU_GPIOI);
	gpio_mode_set(GPIOI, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, GPIO_PIN_11);
	gpio_output_options_set(GPIOI, GPIO_OTYPE_PP, GPIO_OSPEED_MAX, GPIO_PIN_11);	
}

void beep_on(void){
	PIout(11) = 1;
}

void beep_off(void){
	PIout(11) = 0;
}

void beep_toggle(void){
	PIout(11) = !PIout(11);
}
