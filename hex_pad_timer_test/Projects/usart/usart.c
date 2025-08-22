#include "sys.h"
#include "usart.h"	  
#include "systick.h"
#include "gd32f4xx.h"
//技术支持：

//加入以下代码,支持printf函数,而不需要选择use MicroLIB	  
#if 1
#pragma import(__use_no_semihosting)             
//标准库需要的支持函数                 
struct __FILE 
{ 
	int handle; 

}; 

FILE __stdout;       
//定义_sys_exit()以避免使用半主机模式    
void _sys_exit(int x) 
{ 
	x = x; 
} 
//重定义fputc函数 
//int fputc(int ch, FILE *f)
//{    
//	usart_data_transmit(USART0, data);
//	while((USART0->SR&0X40)==0);//循环发送,直到发送完毕   
//    USART0->DR = (u8) ch;      
//	return ch;
//}


/* 串口重定向C语言printf */
int fputc(int ch, FILE *f) 
{
    while(RESET == usart_flag_get(USART0, USART_FLAG_TBE));
    usart_data_transmit(USART0, (uint8_t)ch);
    return ch;
}
#endif 

 
 
#if EN_USART1_RX   //如果使能了接收
//串口1中断服务程序
//注意,读取USARTx->SR能避免莫名其妙的错误   	
u8 USART_RX_BUF[USART_REC_LEN];     //接收缓冲,最大USART_REC_LEN个字节.
//接收状态
//bit15，	接收完成标志
//bit14，	接收到0x0d
//bit13~0，	接收到的有效字节数目
u16 USART_RX_STA=0;       //接收状态标记




void uart_init(u32 bound)
{
	// 使能时钟
	rcu_periph_clock_enable(RCU_GPIOA);
	rcu_periph_clock_enable(RCU_USART0);
	
	// USART0_TX   GPIOA.9
	gpio_af_set(GPIOA, GPIO_AF_7, GPIO_PIN_9);
	gpio_mode_set(GPIOA, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO_PIN_9);
	gpio_output_options_set(GPIOA, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_9);

	// USART0_RX   GPIOA.10
	gpio_af_set(GPIOA, GPIO_AF_7, GPIO_PIN_10);
	gpio_mode_set(RCU_GPIOA, GPIO_MODE_AF, GPIO_PUPD_PULLUP, GPIO_PIN_10);
	gpio_output_options_set(GPIOA, GPIO_MODE_ANALOG, GPIO_OSPEED_50MHZ, GPIO_PIN_10);//?

	// 配置串口
	usart_baudrate_set(USART0, bound);// 波特率设置
	usart_word_length_set(USART0, USART_WL_8BIT); // 字节设置
	usart_stop_bit_set(USART0, USART_STB_1BIT); // 停止位
	usart_parity_config(USART0, USART_PM_NONE);// 检验位
	usart_transmit_config(USART0, USART_TRANSMIT_ENABLE);// 发送功能
	usart_receive_config(USART0, USART_RECEIVE_ENABLE);//接收功能
	
	usart_hardware_flow_rts_config(USART0, USART_RTS_DISABLE);//硬件流控设置
	usart_hardware_flow_cts_config(USART0, USART_CTS_DISABLE);//

	// 使能中断源（接收中断）
	usart_interrupt_enable(USART0, USART_INT_RBNE);
	usart_interrupt_enable(USART0, USART_INT_IDLE);//?
	
	// 使能中断（NVIC）
	nvic_irq_enable(USART0_IRQn, 2, 2);

	// 使能串口
	usart_enable(USART0);
 
}


//串口0中断服务程序
void USART0_IRQHandler(void)                	
{
	u8 Res;

	if(usart_interrupt_flag_get(USART0, USART_INT_FLAG_RBNE))  //接收中断(接收到的数据必须是0x0d 0x0a结尾)
	{
		Res =usart_data_receive(USART0);	//读取接收到的数据
		usart_data_transmit(USART0, Res);
		
		if((USART_RX_STA&0x8000)==0)//接收未完成
		{
			if(USART_RX_STA&0x4000)//接收到了0x0d
			{
				if(Res!=0x0a)USART_RX_STA=0;//接收错误,重新开始
				else USART_RX_STA|=0x8000;	//接收完成了 
			}
			else //还没收到0X0D
			{	
				if(Res==0x0d)USART_RX_STA|=0x4000;
				else
				{
					USART_RX_BUF[USART_RX_STA&0X3FFF]=Res ;
					USART_RX_STA++;
					if(USART_RX_STA>(USART_REC_LEN-1))USART_RX_STA=0;//接收数据错误,重新开始接收	  
				}		 
			}
		} 
		usart_interrupt_flag_clear(USART0, USART_INT_FLAG_RBNE);
     } 
	

} 
#endif	

