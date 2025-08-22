#ifndef __SYS_H
#define __SYS_H	
#include "gd32f4xx.h"
#include <stdbool.h>

//技术支持：																	    
	 
typedef int32_t  s32;
typedef int16_t s16;
typedef int8_t  s8;

typedef const int32_t sc32;  /*!< Read Only */
typedef const int16_t sc16;  /*!< Read Only */
typedef const int8_t sc8;   /*!< Read Only */

typedef __IO int32_t  vs32;
typedef __IO int16_t  vs16;
typedef __IO int8_t   vs8;

typedef __I int32_t vsc32;  /*!< Read Only */
typedef __I int16_t vsc16;  /*!< Read Only */
typedef __I int8_t vsc8;   /*!< Read Only */

typedef uint32_t  u32;
typedef uint16_t u16;
typedef uint8_t  u8;

typedef const uint32_t uc32;  /*!< Read Only */
typedef const uint16_t uc16;  /*!< Read Only */
typedef const uint8_t uc8;   /*!< Read Only */

typedef __IO uint32_t  vu32;
typedef __IO uint16_t vu16;
typedef __IO uint8_t  vu8;

typedef __I uint32_t vuc32;  /*!< Read Only */
typedef __I uint16_t vuc16;  /*!< Read Only */
typedef __I uint8_t vuc8;   /*!< Read Only */	 
	 
	 
	 
//位带操作,实现51类似的GPIO控制功能

//IO口操作宏定义
#define BITBAND(addr, bitnum) ((addr & 0xF0000000)+0x2000000+((addr &0xFFFFF)<<5)+(bitnum<<2)) 
#define MEM_ADDR(addr)  *((volatile unsigned long  *)(addr)) 
#define BIT_ADDR(addr, bitnum)   MEM_ADDR(BITBAND(addr, bitnum)) 
//IO口地址映射


/*加14*/
#define GPIOA_OCTL_Addr    (GPIOA + 0x14) 
#define GPIOB_OCTL_Addr    (GPIOB + 0x14) 
#define GPIOC_OCTL_Addr    (GPIOC + 0x14) 
#define GPIOD_OCTL_Addr    (GPIOD + 0x14) 
#define GPIOE_OCTL_Addr    (GPIOE + 0x14) 
#define GPIOF_OCTL_Addr    (GPIOF + 0x14)    
#define GPIOG_OCTL_Addr    (GPIOG + 0x14)  
#define GPIOH_OCTL_Addr    (GPIOH + 0x14) 
#define GPIOI_OCTL_Addr    (GPIOI + 0x14) 
 

#define GPIOA_ISTAT_Addr    (GPIOA + 0x10) 
#define GPIOB_ISTAT_Addr    (GPIOB + 0x10) 
#define GPIOC_ISTAT_Addr    (GPIOC + 0x10) 
#define GPIOD_ISTAT_Addr    (GPIOD + 0x10) 
#define GPIOE_ISTAT_Addr    (GPIOE + 0x10) 
#define GPIOF_ISTAT_Addr    (GPIOF + 0x10) 
#define GPIOG_ISTAT_Addr    (GPIOG + 0x10) 
#define GPIOH_ISTAT_Addr    (GPIOH + 0x10) 
#define GPIOI_ISTAT_Addr    (GPIOI + 0x10) 
 
//IO口操作,只对单一的IO口!
//确保n的值小于16!

#define PAout(n)   BIT_ADDR(GPIOA_OCTL_Addr,n)  //输出 
#define PAin(n)    BIT_ADDR(GPIOA_ISTAT_Addr,n)  //输入 

#define PBout(n)   BIT_ADDR(GPIOB_OCTL_Addr,n)  //输出 
#define PBin(n)    BIT_ADDR(GPIOB_ISTAT_Addr,n)  //输入 

#define PCout(n)   BIT_ADDR(GPIOC_OCTL_Addr,n)  //输出 
#define PCin(n)    BIT_ADDR(GPIOC_ISTAT_Addr,n)  //输入 

#define PDout(n)   BIT_ADDR(GPIOD_OCTL_Addr,n)  //输出 
#define PDin(n)    BIT_ADDR(GPIOD_ISTAT_Addr,n)  //输入 

#define PEout(n)   BIT_ADDR(GPIOE_OCTL_Addr,n)  //输出 
#define PEin(n)    BIT_ADDR(GPIOE_ISTAT_Addr,n)  //输入

#define PFout(n)   BIT_ADDR(GPIOF_OCTL_Addr,n)  //输出 
#define PFin(n)    BIT_ADDR(GPIOF_ISTAT_Addr,n)  //输入

#define PGout(n)   BIT_ADDR(GPIOG_OCTL_Addr,n)  //输出 
#define PGin(n)    BIT_ADDR(GPIOG_ISTAT_Addr,n)  //输入

#define PHout(n)   BIT_ADDR(GPIOH_OCTL_Addr,n)  //输出 
#define PHin(n)    BIT_ADDR(GPIOH_ISTAT_Addr,n)  //输入

#define PIout(n)   BIT_ADDR(GPIOI_OCTL_Addr,n)  //输出 
#define PIin(n)    BIT_ADDR(GPIOI_ISTAT_Addr,n)  //输入

//typedef enum {FALSE = 0, TRUE = !FALSE}bool;
//#define false FALSE
//#define true TRUE

//以下为汇编函数
void WFI_SET(void);		//执行WFI指令
void INTX_DISABLE(void);//关闭所有中断
void INTX_ENABLE(void);	//开启所有中断
void MSR_MSP(u32 addr);	//设置堆栈地址

#endif
