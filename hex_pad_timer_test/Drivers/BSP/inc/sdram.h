#ifndef _SDRAM_H
#define _SDRAM_H

#include "gd32f4xx.h"
#include "systick.h"

/********* SDRAM配置定义 ************/
#define SDRAM_DEVICE0_ADDR  ((uint32_t)0xC0000000) //SDRAM0的基地址
#define SDRAM_DEVICE1_ADDR  ((uint32_t)0xD0000000) //SDRAM1的基地址

/********* Define mode register content ***********/
/* Burst Length 控制突发长度
*  突发是同一行中相邻存储单元连续对数据传输，其中连续的数据量就是突发长度BL
*  典型的突发方式是1，2，4，8，Full Page，
*   其中全页突发传输是指逻辑Bank里一行中的所有存储单元从头到尾的传输，
*   因此全页一次可传输一整行的数据量
*/
#define SDRAM_MODEREG_BURST_LENGTH_1             ((uint16_t)0x0000)     //突发长度1
#define SDRAM_MODEREG_BURST_LENGTH_2             ((uint16_t)0x0001)     //突发长度2
#define SDRAM_MODEREG_BURST_LENGTH_4             ((uint16_t)0x0002)     //突发长度4
#define SDRAM_MODEREG_BURST_LENGTH_8             ((uint16_t)0x0003)     //突发长度8

/* Burst Type 突发类型*/
#define SDRAM_MODEREG_BURST_TYPE_SEQUENTIAL      ((uint16_t)0x0000)     //顺寻突发
#define SDRAM_MODEREG_BURST_TYPE_INTERLEAVED     ((uint16_t)0x0008)     //隔行突发

/* CAS Latency 列选通潜伏期 
*  从读命令被寄存，到数据出现在数据总线上的时间间隔称为列选通给潜伏期，
*  可被设置为 2 或 3 个时钟周期
*/
#define SDRAM_MODEREG_CAS_LATENCY_2              ((uint16_t)0x0020)     //2个时钟周期
#define SDRAM_MODEREG_CAS_LATENCY_3              ((uint16_t)0x0030)     //3个时钟周期

/* Operating Mode 运行模式 */
#define SDRAM_MODEREG_OPERATING_MODE_STANDARD    ((uint16_t)0x0000)     //标准模式

/* Write Mode 写模式 */
#define SDRAM_MODEREG_WRITEBURST_MODE_PROGRAMMED ((uint16_t)0x0000)     //读/写均采用突发方式 
#define SDRAM_MODEREG_WRITEBURST_MODE_SINGLE     ((uint16_t)0x0200)     //读采用突发方式，写不使用突发方式，每一个写命令只能写入一个数据

#define SDRAM_TIMEOUT                            ((uint32_t)0x0000FFFF) //SRDAM超时时间


/********** 函数部分 *************/
void EXMC_SDRAM_IO_Init(void);
void EXMC_SDRAMx_Init(uint32_t sdram_device);
void Fill_Buffer(uint8_t *pbuffer, uint16_t buffer_lengh, uint16_t offset);
void SDRAM_WriteBuffer_8(uint32_t sdram_device, uint8_t *pbuffer, uint32_t writeaddr, uint32_t numbytetowrite);
void SDRAM_ReadBuffer_8(uint32_t sdram_device, uint8_t *pbuffer, uint32_t readaddr, uint32_t numbytetoread);

#endif