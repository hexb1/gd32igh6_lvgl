#ifndef _GT911_H
#define _GT911_H

#include "gd32f4xx.h"
#include "systick.h"

/****** 是否使用五个触点 ******/
#define FIVE_TOUCH_ENABLE   0

/****** GT911 部分寄存器定义 ******/
#define GT_CTRL_REG     0X8040      //GT911控制寄存器
#define GT_CFGS_REG     0X8047      //GT911配置起始地址寄存器
#define GT_CHECK_REG    0X80FF      //GT911校验和寄存器
#define GT_PID_REG      0X8140      //GT911产品ID寄存器

#define GT_COORD_REG    0x8140      //GT911坐标信息区寄存器
#define GT_GSTID_REG    0X814E      //GT911当前检测到的触摸情况
#define GT_TP1_REG      0X8150      //第一个触摸点数据地址
#define GT_TP2_REG      0X8158      //第二个触摸点数据地址
#define GT_TP3_REG      0X8160      //第三个触摸点数据地址
#define GT_TP4_REG      0X8168      //第四个触摸点数据地址
#define GT_TP5_REG      0X8170      //第五个触摸点数据地址

#define  CHIPADDER      0xBA        //GT911从设备8bit写地址
#define  EEPROM_ADDRESS 0xA4        //0x5d

/****** 定义GT911通信引脚 ******/
#define GT911_SDA_PIN       GPIO_PIN_5
#define GT911_SDA_GPIO_PORT GPIOH

#define GT911_SCL_PIN       GPIO_PIN_4
#define GT911_SCL_GPIO_PORT GPIOH

/********* SDRAM全局变量定义 *********/
#define  BUFFER_SIZE         ((uint32_t)0x0400)     //缓冲区大小
#define  WRITE_READ_ADDR     ((uint32_t)0x0000)     //读写地址
extern uint32_t WriteReadStatus;                       //读写状态标志位
extern uint8_t  TXBuffer[BUFFER_SIZE];                     //发送缓冲区大小
extern uint8_t  RXBuffer[4096];                            //接收缓冲区大小
//uint8_t  GT911_Mode;

/****** 定义GT911触摸屏坐标结构体 ******/
typedef struct
{
    unsigned short int  GT911_X1;
    unsigned short int  GT911_Y1;
    unsigned short int  GT911_X2;
    unsigned short int  GT911_Y2;
    unsigned short int  GT911_X3;
    unsigned short int  GT911_Y3;
    unsigned short int  GT911_X4;
    unsigned short int  GT911_Y4;
    unsigned short int  GT911_X5;
    unsigned short int  GT911_Y5;
}   GT911_Coordinate_Struct;
extern GT911_Coordinate_Struct GT911_coordinate;

/****** 定义GT911触摸屏参数结构体 ******/
typedef struct 
{
    uint16_t max_width;
    uint16_t max_height;
    uint16_t config_reg_addr;
}TOUCH_PARAM_TypeDef;

/****** 函数部分 ******/
void GT911_IO_Init(void);
void GT911_I2C1_Init(void);
void GT911_Init(void);
uint8_t GT911_IsPressed(void);


#endif