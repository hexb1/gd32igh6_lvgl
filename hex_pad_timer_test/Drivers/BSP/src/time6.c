#include "time6.h"
#include "lvgl.h"


uint32_t now_time = 0;

void Time6_Init(void)
{
    timer_parameter_struct timer_initpara;
    
    rcu_periph_clock_enable(RCU_TIMER6);
    
    timer_deinit(TIMER6);
    
    timer_initpara.prescaler = 240-1;
    timer_initpara.period    = 1000-1;
    timer_initpara.alignedmode = TIMER_COUNTER_EDGE;
    timer_initpara.clockdivision = TIMER_CKDIV_DIV1;
    timer_initpara.repetitioncounter = 0;
    timer_init(TIMER6,&timer_initpara);
    
    timer_enable(TIMER6);
    timer_interrupt_flag_clear(TIMER6,TIMER_INT_FLAG_UP);
    timer_interrupt_enable(TIMER6,TIMER_INT_UP);
    
    nvic_irq_enable(TIMER6_IRQn,0,1);
}

uint32_t TIMER6_GetRealTime_ms(void)
{
    return now_time;
}

uint32_t TIMER6_GetRealTime_s(void)
{
    return (now_time/1000);
}

uint32_t TIMER6_GetDefTime(uint32_t now_time,uint32_t last_time)
{
    return (now_time > last_time ? (now_time-last_time) : (0xFFFFFFFF - last_time + now_time));
}

void TIMER6_IRQHandler(void)
{
    if(SET == timer_interrupt_flag_get(TIMER6,TIMER_INT_FLAG_UP))
    {
        timer_interrupt_flag_clear(TIMER6,TIMER_INT_FLAG_UP);
        
        now_time++;
        
        /* lvgl心跳即处理事务函数 */
        lv_tick_inc(1);
        lv_timer_handler();
    }
}