#ifndef _LCD_H
#define _LCD_H

#include "gd32f4xx.h"
#include "lvgl.h"

extern unsigned char led_buf[1228800]__attribute__((at(0xC0000000)));
extern const unsigned char gImage_b[307200];

/********** 显示屏参数定义 ***************/
#define Display_H       1024    //显示屏的水平宽度（即显示屏的宽）
#define Display_V       600     //显示屏的垂直宽度（即显示屏的高）
#define synpsz_Hpsz      1      //水平同步脉冲宽度
#define synpsz_Vpsz      1      //垂直同步脉冲宽度
#define H_back_porch     160    //水平后沿宽度
#define V_back_porch     23     //垂直后沿宽度
#define H_front_porch    160    //水平前沿宽度
#define V_front_porch    12     //垂直前沿宽度

/************ LCD颜色类型 *****************/
#define Color_Type      lv_color_t

/************ LCD引脚定义 *****************/

//LCD_R3    red data 3 bit(红色数据第3位)
#define LCD_R3_PIN          GPIO_PIN_9
#define LCD_R3_GPIO_PORT    GPIOH

//LCD_R4    red data 4 bit(红色数据第4位)
#define LCD_R4_PIN          GPIO_PIN_10
#define LCD_R4_GPIO_PORT    GPIOH

//LCD_R5    red data 5 bit(红色数据第5位)
#define LCD_R5_PIN          GPIO_PIN_11
#define LCD_R5_GPIO_PORT    GPIOH

//LCD_R6    red data 6 bit(红色数据第6位)
#define LCD_R6_PIN          GPIO_PIN_12
#define LCD_R6_GPIO_PORT    GPIOH

//LCD_R7    red data 7 bit(红色数据第7位)     (MSB)
#define LCD_R7_PIN          GPIO_PIN_6
#define LCD_R7_GPIO_PORT    GPIOG

//LCD_G2    green data 2 bit(绿色数据第2位)
#define LCD_G2_PIN          GPIO_PIN_13
#define LCD_G2_GPIO_PORT    GPIOH

//LCD_G3    green data 3 bit(绿色数据第3位)
#define LCD_G3_PIN          GPIO_PIN_14
#define LCD_G3_GPIO_PORT    GPIOH

//LCD_G4    green data 4 bit(绿色数据第4位)
#define LCD_G4_PIN          GPIO_PIN_15
#define LCD_G4_GPIO_PORT    GPIOH

//LCD_G5    green data 5 bit(绿色数据第5位)
#define LCD_G5_PIN          GPIO_PIN_0
#define LCD_G5_GPIO_PORT    GPIOI

//LCD_G6    green data 6 bit(绿色数据第6位)
#define LCD_G6_PIN          GPIO_PIN_1
#define LCD_G6_GPIO_PORT    GPIOI

//LCD_G7    green data 7 bit(绿色数据第7位)   (MSB)
#define LCD_G7_PIN          GPIO_PIN_2
#define LCD_G7_GPIO_PORT    GPIOI

//LCD_B3    blue data 3 bit(蓝色数据第3位)
#define LCD_B3_PIN          GPIO_PIN_11
#define LCD_B3_GPIO_PORT    GPIOG

//LCD_B4    blue data 4 bit(蓝色数据第4位)
#define LCD_B4_PIN          GPIO_PIN_4
#define LCD_B4_GPIO_PORT    GPIOI

//LCD_B5    blue data 5 bit(蓝色数据第5位)
#define LCD_B5_PIN          GPIO_PIN_5
#define LCD_B5_GPIO_PORT    GPIOI

//LCD_B6    blue data 6 bit(蓝色数据第6位)
#define LCD_B6_PIN          GPIO_PIN_6
#define LCD_B6_GPIO_PORT    GPIOI

//LCD_B7    blue data 7 bit(蓝色数据第7位)    (MSB)
#define LCD_B7_PIN          GPIO_PIN_7
#define LCD_B7_GPIO_PORT    GPIOI

//LCD_DE    data input enable(数据输入使能)
#define LCD_DE_PIN          GPIO_PIN_10
#define LCD_DE_GPIO_PORT    GPIOF

//LCD_VSYNC Vertical Sync Input(垂直同步输入)
#define LCD_VSYNC_PIN          GPIO_PIN_9
#define LCD_VSYNC_GPIO_PORT    GPIOI

//LCD_PCK   像素时钟输入
#define LCD_PCK_PIN          GPIO_PIN_7
#define LCD_PCK_GPIO_PORT    GPIOG

//LCD_HSYNC Horizontal Sync Input(水平同步输入)
#define LCD_HSYNC_PIN          GPIO_PIN_10
#define LCD_HSYNC_GPIO_PORT    GPIOI

//LCD_BL    背光
#define LCD_BL_PIN          GPIO_PIN_3
#define LCD_BL_GPIO_PORT    GPIOE

//LCD_SDA   IIC数据线
#define LCD_SDA_PIN          GPIO_PIN_5
#define LCD_SDA_GPIO_PORT    GPIOH

//LCD_SCL   IIC时钟线
#define LCD_SCL_PIN          GPIO_PIN_4
#define LCD_SCL_GPIO_PORT    GPIOH

//LCD_RST   复位
#define LCD_RST_PIN          GPIO_PIN_7
#define LCD_RST_GPIO_PORT    GPIOD

//LCD_INT   主控口
#define LCD_INT_PIN          GPIO_PIN_10
#define LCD_INT_GPIO_PORT    GPIOG

/****** 常用颜色定义 ******/
#define WHITE            0xFFFF     //白色
#define BLACK            0x0000     //黑色
#define BLUE             0x001F     //蓝色
#define BRED             0XF81F     //黑红
#define GRED             0XFFE0     //绿红
#define GBLUE            0X07FF     //吉蓝
#define RED              0xF800     //红色
#define MAGENTA          0xF81F     //洋红
#define GREEN            0x07E0     //绿色
#define CYAN             0x7FFF     //蓝绿
#define YELLOW           0xFFE0     //黄色
#define BROWN            0XBC40     //棕色
#define BRRED            0XFC07     //棕红
#define GRAY             0X8430     //灰色

/*********** 函数部分 ******************/
void LCD_IO_Init(void);
void LCD_Init(void);
void LCD_PutSinglePixelToDisplay(uint32_t x,uint32_t y,lv_color_t *color_p);
void LCD_DrawALine_NX(uint32_t s_x,uint32_t e_x,uint32_t position_y,uint32_t LineSize,lv_color_t *color_p);
void LCD_DrawALine_X(uint32_t s_x,uint32_t e_x,uint32_t position_y,lv_color_t *color_p);
void LCD_DrawALine_NY(uint32_t s_y,uint32_t e_y,uint32_t position_x,uint32_t LineSize,lv_color_t *color_p);
void LCD_FilledArea(uint32_t s_x,uint32_t e_x,uint32_t s_y,uint32_t e_y,lv_color_t *color_p);
void LCD_Clear(uint8_t mode);
void LCD_BreSenHam_Circle(uint32_t x0,uint32_t y0,uint32_t r,Color_Type *color_p,uint32_t solid);
void LCD_DrawBrush(uint32_t x0,uint32_t y0,uint32_t r,Color_Type *color_p);
void LCD_DrawBresenhamLineCircle(uint16_t x0,uint16_t y0,uint16_t x1,uint16_t y1,uint16_t r,Color_Type *color_p);
void LCD_ShowChar(uint32_t x,uint32_t y,char ch,uint8_t size,Color_Type *color_p);
void LCD_ShowString(uint32_t x,uint32_t y,char *str,uint8_t size,Color_Type *color_p);

#endif