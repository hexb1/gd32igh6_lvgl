#include "pwm.h"

// PWM相关变量
static uint16_t pwm_duty = 0;  // PWM占空比 0-1000
static uint16_t pwm_period = 1000;  // PWM周期

void pwm_init(void){
    timer_parameter_struct timer_initpara;
    timer_oc_parameter_struct timer_oc_initpara;
    
    // 使能时钟
    rcu_periph_clock_enable(RCU_TIMER0);
    rcu_periph_clock_enable(RCU_GPIOA);
    
    // 配置GPIO为PWM输出
    gpio_mode_set(GPIOA, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO_PIN_8);
    gpio_output_options_set(GPIOA, GPIO_OTYPE_PP, GPIO_OSPEED_MAX, GPIO_PIN_8);
    gpio_af_set(GPIOA, GPIO_AF_1, GPIO_PIN_8);
    
    // 配置定时器
    timer_deinit(TIMER0);
    
    timer_initpara.prescaler = 240-1;  // 240MHz / 240 = 1MHz
    timer_initpara.period = pwm_period - 1;//周期1000
    timer_initpara.alignedmode = TIMER_COUNTER_EDGE;
    timer_initpara.clockdivision = TIMER_CKDIV_DIV1;
    timer_initpara.repetitioncounter = 0;
    timer_init(TIMER0, &timer_initpara);
    
    // 配置PWM通道   
	timer_oc_initpara.outputstate  = TIMER_CCX_ENABLE;
    timer_oc_initpara.outputnstate = TIMER_CCXN_DISABLE;
    timer_oc_initpara.ocpolarity   = TIMER_OC_POLARITY_HIGH;
    timer_oc_initpara.ocnpolarity  = TIMER_OCN_POLARITY_HIGH;
    timer_oc_initpara.ocidlestate  = TIMER_OC_IDLE_STATE_HIGH;
    timer_oc_initpara.ocnidlestate = TIMER_OCN_IDLE_STATE_LOW;
    timer_channel_output_config(TIMER0,TIMER_CH_0,&timer_oc_initpara);
	
//  timer_channel_output_pulse_value_config(TIMER0, TIMER_CH_0, 500);
    timer_channel_output_mode_config(TIMER0, TIMER_CH_0, TIMER_OC_MODE_PWM0);
    timer_channel_output_shadow_config(TIMER0, TIMER_CH_0, TIMER_OC_SHADOW_DISABLE);
		
	//高级定时器必须要开主输出使能
	timer_primary_output_config(TIMER0,ENABLE);
	/* auto-reload preload enable */
    timer_auto_reload_shadow_enable(TIMER0);
    // 使能定时器
    timer_enable(TIMER0);

}



