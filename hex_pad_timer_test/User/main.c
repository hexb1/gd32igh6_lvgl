#include "main.h"

//hex_lvgl 移植工程 报错为缺少"gui_guider.h" 不影响
#if LCD_ENABLE
#include "sdram.h"
#include "lcd.h"
#include "spi.h"
#include "gt911.h"
#endif


#if LVGL_ENABLE
#include "lvgl.h"
#include "lv_conf.h"
#include "lv_port_disp.h"
#include "lv_port_indev.h"
#include "time6.h"
#endif


#include "gui_guider.h"
#include "events_init.h"


lv_ui guider_ui;


/* 初始化信息参数 */
int32_t    init_num = -1;
uint16_t   wait_time = 300;

uint32_t InitInformationDistance()
{
    init_num++;
    
    return 34*init_num;
}

int main(void)
{
    
    /* 时钟初始化 */
    systick_config();
    Clock_Enable();
    
	/*外设初始化*/
	uart_init(9600);
	led_init();
	beep_init();
	pwm_init();
    /* lcd初始化 */
#if LCD_ENABLE
    EXMC_SDRAM_IO_Init();
    EXMC_SDRAMx_Init(EXMC_SDRAM_DEVICE0);
    SPI4_Init();
    LCD_IO_Init();
    LCD_Init();//1024*600
    tli_layer_enable(LAYER0);
    tli_enable();
    tli_reload_config(TLI_FRAME_BLANK_RELOAD_EN);
    GT911_IO_Init();
    GT911_I2C1_Init();
    GT911_Init();
#endif

    
#if LVGL_ENABLE
    lv_init();
    lv_port_disp_init();
    lv_port_indev_init();
    Time6_Init();
#endif


	setup_ui(&guider_ui);
   	events_init(&guider_ui);


    while(1)
    {
       
    }
}

void Clock_Enable(void)
{
    /* LED ADC1 DAC1 clock line */
    rcu_periph_clock_enable(RCU_GPIOA);
    
    /* LCD EXMC clock line */
    rcu_periph_clock_enable(RCU_GPIOB);
    
    /* LCD EXMC DHT11 USART4_RX clock line */
    rcu_periph_clock_enable(RCU_GPIOD);
    
    /* EXMC_SDRAM USART4_TX clock line */
    rcu_periph_clock_enable(RCU_GPIOC);
    
    /* LCD EXMC  clock line */
    rcu_periph_clock_enable(RCU_GPIOE);
    
    /* LCD EXMC SPI4 clock line */
    rcu_periph_clock_enable(RCU_GPIOF);
    
    /* LCD EXMC clock line */
    rcu_periph_clock_enable(RCU_GPIOG);
    
    /* LCD EXMC GT911(IIC) clock line */
    rcu_periph_clock_enable(RCU_GPIOH);
    
    /* LCD clock line */
    rcu_periph_clock_enable(RCU_GPIOI);
    
    /* EXMC_SDRAM clock line */
    rcu_periph_clock_enable(RCU_EXMC);
    
    /* LCD clock line */
    rcu_periph_clock_enable (RCU_TLI);
    
    /* I2C(GT911) clock line*/
    rcu_periph_clock_enable(RCU_I2C1);
    
}
