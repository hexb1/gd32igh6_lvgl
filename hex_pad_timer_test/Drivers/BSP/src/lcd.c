#include "lcd.h"
#include "lcdfont.h"

/****** 定义LCD像素点缓冲区 图片缓冲区 ******/
unsigned char led_buf[1228800]__attribute__((at(0xC0000000)));
const unsigned char gImage_b[307200];

/****** 背景颜色 ******/
Color_Type  bg_color;

/******
*@func  : LCD_IO_Init()
*@role  : 初始化连接LCD的IO口
*@param : void
*@retu  : void
******/
void LCD_IO_Init(void)
{
    //PG6-->LCD_R7
    gpio_mode_set(LCD_R7_GPIO_PORT, GPIO_MODE_AF, GPIO_PUPD_NONE, LCD_R7_PIN);
    gpio_output_options_set(LCD_R7_GPIO_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_MAX, LCD_R7_PIN);
    gpio_af_set(LCD_R7_GPIO_PORT, GPIO_AF_14, LCD_R7_PIN);
    
    //PH12-->LCD_R6
    gpio_mode_set(LCD_R6_GPIO_PORT, GPIO_MODE_AF, GPIO_PUPD_NONE, LCD_R6_PIN);
    gpio_output_options_set(LCD_R6_GPIO_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_MAX, LCD_R6_PIN);
    gpio_af_set(LCD_R6_GPIO_PORT, GPIO_AF_14, LCD_R6_PIN);
    
    //PH11-->LCD_R5
    gpio_mode_set(LCD_R5_GPIO_PORT, GPIO_MODE_AF, GPIO_PUPD_NONE, LCD_R5_PIN);
    gpio_output_options_set(LCD_R5_GPIO_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_MAX, LCD_R5_PIN);
    gpio_af_set(LCD_R5_GPIO_PORT, GPIO_AF_14, LCD_R5_PIN);
    
    //PH10-->LCD_R4
    gpio_mode_set(LCD_R4_GPIO_PORT, GPIO_MODE_AF, GPIO_PUPD_NONE, LCD_R4_PIN);
    gpio_output_options_set(LCD_R4_GPIO_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_MAX, LCD_R4_PIN);
    gpio_af_set(LCD_R4_GPIO_PORT, GPIO_AF_14, LCD_R4_PIN);
    
    //PH9-->LCD_R3
    gpio_mode_set(LCD_R3_GPIO_PORT, GPIO_MODE_AF, GPIO_PUPD_NONE, LCD_R3_PIN);
    gpio_output_options_set(LCD_R3_GPIO_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_MAX, LCD_R3_PIN);
    gpio_af_set(LCD_R3_GPIO_PORT, GPIO_AF_14, LCD_R3_PIN);
    
    //PI2-->LCD_G7
    gpio_mode_set(LCD_G7_GPIO_PORT, GPIO_MODE_AF, GPIO_PUPD_NONE, LCD_G7_PIN);
    gpio_output_options_set(LCD_G7_GPIO_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_MAX, LCD_G7_PIN);
    gpio_af_set(LCD_G7_GPIO_PORT, GPIO_AF_14, LCD_G7_PIN);
    
    //PI1-->LCD_G6
    gpio_mode_set(LCD_G6_GPIO_PORT, GPIO_MODE_AF, GPIO_PUPD_NONE, LCD_G6_PIN);
    gpio_output_options_set(LCD_G6_GPIO_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_MAX, LCD_G6_PIN);
    gpio_af_set(LCD_G6_GPIO_PORT, GPIO_AF_14, LCD_G6_PIN);
    
    //PI0-->LCD_G5
    gpio_mode_set(LCD_G5_GPIO_PORT, GPIO_MODE_AF, GPIO_PUPD_NONE, LCD_G5_PIN);
    gpio_output_options_set(LCD_G5_GPIO_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_MAX, LCD_G5_PIN);
    gpio_af_set(LCD_G5_GPIO_PORT, GPIO_AF_14, LCD_G5_PIN);
    
    //PH15-->LCD_G4
    gpio_mode_set(LCD_G4_GPIO_PORT, GPIO_MODE_AF, GPIO_PUPD_NONE, LCD_G4_PIN);
    gpio_output_options_set(LCD_G4_GPIO_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_MAX, LCD_G4_PIN);
    gpio_af_set(LCD_G4_GPIO_PORT, GPIO_AF_14, LCD_G4_PIN);
    
    //PH14->LCD_G3
    gpio_mode_set(LCD_G3_GPIO_PORT, GPIO_MODE_AF, GPIO_PUPD_NONE, LCD_G3_PIN);
    gpio_output_options_set(LCD_G3_GPIO_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_MAX, LCD_G3_PIN);
    gpio_af_set(LCD_G3_GPIO_PORT, GPIO_AF_14, LCD_G3_PIN);
    
    //PH13-->LCD_G2
    gpio_mode_set(LCD_G2_GPIO_PORT, GPIO_MODE_AF, GPIO_PUPD_NONE, LCD_G2_PIN);
    gpio_output_options_set(LCD_G2_GPIO_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_MAX, LCD_G2_PIN);
    gpio_af_set(LCD_G2_GPIO_PORT, GPIO_AF_14, LCD_G2_PIN);
    
    //PI7-->LCD_B7
    gpio_mode_set(LCD_B7_GPIO_PORT, GPIO_MODE_AF, GPIO_PUPD_NONE, LCD_B7_PIN);
    gpio_output_options_set(LCD_B7_GPIO_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_MAX, LCD_B7_PIN);
    gpio_af_set(LCD_B7_GPIO_PORT, GPIO_AF_14, LCD_B7_PIN);
    
    //PI6-->LCD_B6
    gpio_mode_set(LCD_B6_GPIO_PORT, GPIO_MODE_AF, GPIO_PUPD_NONE, LCD_B6_PIN);
    gpio_output_options_set(LCD_B6_GPIO_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_MAX, LCD_B6_PIN);
    gpio_af_set(LCD_B6_GPIO_PORT, GPIO_AF_14, LCD_B6_PIN);
    
    //PI5-->LCD_B5
    gpio_mode_set(LCD_B5_GPIO_PORT, GPIO_MODE_AF, GPIO_PUPD_NONE, LCD_B5_PIN);
    gpio_output_options_set(LCD_B5_GPIO_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_MAX, LCD_B5_PIN);
    gpio_af_set(LCD_B5_GPIO_PORT, GPIO_AF_14, LCD_B5_PIN);
    
    //PI4-->LCD_B4
    gpio_mode_set(LCD_B4_GPIO_PORT, GPIO_MODE_AF, GPIO_PUPD_NONE, LCD_B4_PIN);
    gpio_output_options_set(LCD_B4_GPIO_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_MAX, LCD_B4_PIN);
    gpio_af_set(LCD_B4_GPIO_PORT, GPIO_AF_14, LCD_B4_PIN);
    
    //PG11-->LCD_B3
    gpio_mode_set(LCD_B3_GPIO_PORT, GPIO_MODE_AF, GPIO_PUPD_NONE, LCD_B3_PIN);
    gpio_output_options_set(LCD_B3_GPIO_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_MAX, LCD_B3_PIN);
    gpio_af_set(LCD_B3_GPIO_PORT, GPIO_AF_14, LCD_B3_PIN);
    
    //PF10-->LCD_DE 
    gpio_mode_set(LCD_DE_GPIO_PORT, GPIO_MODE_AF, GPIO_PUPD_NONE, LCD_DE_PIN);
    gpio_output_options_set(LCD_DE_GPIO_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_MAX, LCD_DE_PIN);
    gpio_af_set(LCD_DE_GPIO_PORT, GPIO_AF_14, LCD_DE_PIN);
    
    //PI9-->LCD_VSYNC
    gpio_mode_set(LCD_VSYNC_GPIO_PORT, GPIO_MODE_AF, GPIO_PUPD_NONE, LCD_VSYNC_PIN);
    gpio_output_options_set(LCD_VSYNC_GPIO_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_MAX, LCD_VSYNC_PIN);
    gpio_af_set(LCD_VSYNC_GPIO_PORT, GPIO_AF_14, LCD_VSYNC_PIN);
    
    //PG7-->LCD_CLK
    gpio_mode_set(LCD_PCK_GPIO_PORT, GPIO_MODE_AF, GPIO_PUPD_NONE, LCD_PCK_PIN);
    gpio_output_options_set(LCD_PCK_GPIO_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_MAX, LCD_PCK_PIN);
    gpio_af_set(LCD_PCK_GPIO_PORT, GPIO_AF_14, LCD_PCK_PIN);
    
    //PI10-->LCD_HSYNC
    gpio_mode_set(LCD_HSYNC_GPIO_PORT, GPIO_MODE_AF, GPIO_PUPD_NONE, LCD_HSYNC_PIN);
    gpio_output_options_set(LCD_HSYNC_GPIO_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_MAX, LCD_HSYNC_PIN);
    gpio_af_set(LCD_HSYNC_GPIO_PORT, GPIO_AF_14, LCD_HSYNC_PIN);
    
    //PE3-->LCD_BL 背光
    gpio_mode_set(LCD_BL_GPIO_PORT, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, LCD_BL_PIN);
    gpio_output_options_set(LCD_BL_GPIO_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_MAX, LCD_BL_PIN);
    gpio_bit_set(LCD_BL_GPIO_PORT,LCD_BL_PIN);
    
    //PH5-->LCD_SDA 
    gpio_mode_set(LCD_SDA_GPIO_PORT, GPIO_MODE_AF, GPIO_PUPD_NONE, LCD_SDA_PIN);
    gpio_output_options_set(LCD_SDA_GPIO_PORT, GPIO_OTYPE_OD, GPIO_OSPEED_MAX, LCD_SDA_PIN);
    gpio_af_set(LCD_SDA_GPIO_PORT, GPIO_AF_4, LCD_SDA_PIN);
    
    //PH4-->LCD_CLK
    gpio_mode_set(LCD_SCL_GPIO_PORT, GPIO_MODE_AF, GPIO_PUPD_NONE, LCD_SCL_PIN);
    gpio_output_options_set(LCD_SCL_GPIO_PORT, GPIO_OTYPE_OD, GPIO_OSPEED_MAX, LCD_SCL_PIN);
    gpio_af_set(LCD_SCL_GPIO_PORT, GPIO_AF_4, LCD_SCL_PIN);
    
    //PD7-->LCD_RST
    gpio_mode_set(LCD_RST_GPIO_PORT, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, LCD_RST_PIN);
    gpio_output_options_set(LCD_RST_GPIO_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_MAX, LCD_RST_PIN);
    
    //PG10-->LCD_INT
    gpio_mode_set(LCD_INT_GPIO_PORT, GPIO_MODE_INPUT, GPIO_PUPD_NONE, LCD_INT_PIN);
    gpio_output_options_set(LCD_INT_GPIO_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_MAX, LCD_INT_PIN);
}

/******
*@func  : LCD_Init()
*@role  : 初始化TLI
*@param : void
*@retu  : void
******/
void LCD_Init(void)
{
    //定义TLI结构体
    tli_parameter_struct             tli_init_struct;
    
    //定义layer结构体
    tli_layer_parameter_struct       tli_layer_init_struct;
    
    //配置PLLSAI VCO时钟频率,经过分频后的 /P(PLLSAIP) /R(PLLSAIR)的时钟频率
    rcu_pllsai_config(180,2,3);
    
    //TLI 所在的时钟线 PLLSAIR 经2分频处理
    rcu_tli_clock_div_config(RCU_PLLSAIR_DIV2);
    
    //打开CK_PLLSAI
    rcu_osci_on(RCU_PLLSAI_CK);
    
    //等待PLLSAI时钟启动成功
    if(ERROR == rcu_osci_stab_wait(RCU_PLLSAI_CK))
    {
        while(1);
    }
    
    //配置TLI
    tli_init_struct.signalpolarity_de      = TLI_DE_ACTLIVE_LOW;            //数据启用极性低电平有效
    tli_init_struct.signalpolarity_hs      = TLI_DE_ACTLIVE_LOW;            //水平脉冲极性低电平有效
    tli_init_struct.signalpolarity_pixelck = TLI_PIXEL_CLOCK_TLI;           //像素时钟极性TLI时钟
    tli_init_struct.signalpolarity_vs      = TLI_DE_ACTLIVE_LOW;            //垂直脉冲极性低电平有效
    tli_init_struct.synpsz_hpsz            = synpsz_Hpsz-1;                 //水平同步脉冲宽度
    tli_init_struct.synpsz_vpsz            = synpsz_Vpsz-1;                 //垂直同步脉冲宽度 
    tli_init_struct.backpsz_hbpsz          = synpsz_Hpsz+H_back_porch-1;    //水平后沿加同步脉冲的宽度
    tli_init_struct.backpsz_vbpsz          = synpsz_Vpsz+V_back_porch-1;    //垂直后沿加同步脉冲宽度
    tli_init_struct.activesz_hasz          = synpsz_Hpsz+H_back_porch+Display_H-1;       //显示器水平有效宽度
    tli_init_struct.activesz_vasz          = synpsz_Vpsz+V_back_porch+Display_V-1;        //显示器垂直有效宽度
    tli_init_struct.totalsz_htsz           = synpsz_Hpsz+H_back_porch+Display_H+H_front_porch-1;        //显示器的水平总宽度
    tli_init_struct.totalsz_vtsz           = synpsz_Vpsz+V_back_porch+Display_V+V_front_porch-1;        //显示器的垂直总宽度
    tli_init_struct.backcolor_blue         = 0x0;       //蓝色背景色配置
    tli_init_struct.backcolor_green        = 0x0;       //绿色背景色配置
    tli_init_struct.backcolor_red          = 0x0;       //红色背景色配置
    tli_init(&tli_init_struct);
    
    //配置layer
    tli_layer_init_struct.layer_window_leftpos          = synpsz_Hpsz+H_back_porch;             //窗口左侧位置 （synpsz_Hpsz+H_back_porch）
    tli_layer_init_struct.layer_window_rightpos         = synpsz_Hpsz+H_back_porch+Display_H-1; //窗口右侧位置 （synpsz_Hpsz+H_back_porch+Display_H-1）
    tli_layer_init_struct.layer_window_toppos           = synpsz_Vpsz+V_back_porch;             //窗口顶部位置 （synpsz_Vpsz+V_back_porch）
    tli_layer_init_struct.layer_window_bottompos        = synpsz_Vpsz+V_back_porch+Display_V-1; //窗口底部位置 （synpsz_Vpsz+V_back_porch+Display_V-1）;
    tli_layer_init_struct.layer_ppf                     = LAYER_PPF_RGB565;                     //RGB565像素格式
    tli_layer_init_struct.layer_sa                      = 0xFF;                                 //恒定Alpha (可用于计算混合因子)
    tli_layer_init_struct.layer_acf1                    = LAYER_ACF1_PASA;                      //110：归一化的像素 Alpha 乘以归一化的恒定 Alpha
    tli_layer_init_struct.layer_acf2                    = LAYER_ACF2_PASA;                      //111：归一化的像素 Alpha 乘以归一化的恒定 Alpha
    tli_layer_init_struct.layer_default_alpha           = 0xFF;                                 //该层显示范围外的颜色
    tli_layer_init_struct.layer_default_blue            = 0xFF;                                 //默认蓝色
    tli_layer_init_struct.layer_default_green           = 0xFF;                                 //默认绿色
    tli_layer_init_struct.layer_default_red             = 0xFF;                                 //默认红色
    tli_layer_init_struct.layer_frame_bufaddr           = (uint32_t)0xC0000000;                 //帧缓冲区基地址
    tli_layer_init_struct.layer_frame_line_length       = Display_H * 2 +3;                     //行长度 这个值为一行的字节数+3
    tli_layer_init_struct.layer_frame_buf_stride_offset = Display_H * 2;                        //步幅偏移 定义了从某行起始处到下一行起始处之间的字节数
    tli_layer_init_struct.layer_frame_total_line_number = Display_V;                            //总行数 定义了一帧行数
    tli_layer_init(LAYER0, &tli_layer_init_struct);
    
    tli_dither_config(TLI_DITHER_ENABLE);                                                       //  开防抖动
    bg_color.full = BLACK;
}

/******
*@func  : LCD_PutSinglePixelToDisplay(uint32_t x,uint32_t y,Color_Type *color_p)
*@role  : LCD显示单个像素点，实际是直接将数据存入映射的SDRAM中
*@param : x         LCD上x坐标
*         y         LCD上y坐标
*         color_p   要显示的颜色
*@retu  : void
******/
void LCD_PutSinglePixelToDisplay(uint32_t x,uint32_t y,Color_Type *color_p)
{
    led_buf[(x*2+0) + y*1024*2] = (color_p->full)>>8;
    led_buf[(x*2+0) + y*1024*2+1] = (uint8_t)((color_p->full)&0xff);
}

/******
*@func  : LCD_DrawALine_X(uint32_t s_x,uint32_t e_x,uint32_t position_y,Color_Type *color_p)
*@role  : LCD显示一条水平线，宽度一个像素的宽度
*@param : s_x         LCD上起始x坐标
*         e_x         LCD上终止x坐标
*         position_y  LCD上水平线所在的y坐标轴
*         color_p     要显示的颜色
*@retu  : void
******/
void LCD_DrawALine_X(uint32_t s_x,uint32_t e_x,uint32_t position_y,Color_Type *color_p)
{
    uint32_t i,j;
    
    j = position_y;
    for(i = s_x;i <= e_x;i++)
    {
        LCD_PutSinglePixelToDisplay(i,j,color_p);
        
//        color_p++;
    }
}

/******
*@func  : LCD_DrawALine_NX(uint32_t s_x,uint32_t e_x,uint32_t position_y,uint32_t LineSize,Color_Type *color_p)
*@role  : LCD显示一条水平线，宽度LineSize个像素的宽度
*@param : s_x         LCD上起始x坐标
*         e_x         LCD上终止x坐标
*         position_y  LCD上水平线所在的y坐标轴
*         LineSize    LCD上显示水平线的宽度
*         color_p     要显示的颜色
*@retu  : void
******/
void LCD_DrawALine_NX(uint32_t s_x,uint32_t e_x,uint32_t position_y,uint32_t LineSize,Color_Type *color_p)
{
    uint32_t temp_y;
    
    for(temp_y = position_y;temp_y <= (position_y + LineSize);temp_y++)
    {
        LCD_DrawALine_X(s_x,e_x,temp_y,color_p);
    }
}

/******
*@func  : LCD_DrawALine_Y(uint32_t s_y,uint32_t e_y,uint32_t position_x,Color_Type *color_p)
*@role  : LCD显示一条垂直线，宽度一个像素的宽度
*@param : s_y         LCD上起始y坐标
*         e_y         LCD上终止y坐标
*         position_x  LCD上垂直线所在的x坐标轴
*         color_p     要显示的颜色
*@retu  : void
******/
void LCD_DrawALine_Y(uint32_t s_y,uint32_t e_y,uint32_t position_x,Color_Type *color_p)
{
    uint32_t i,j;
    
    i = position_x;
    for(j = s_y;j <= e_y;j++)
    {
        LCD_PutSinglePixelToDisplay(i,j,color_p);
        
//        color_p++;
    }
}

/******
*@func  : LCD_DrawALine_NY(uint32_t s_y,uint32_t e_y,uint32_t position_x,uint32_t LineSize,Color_Type *color_p)
*@role  : LCD显示一条垂直线，宽度LineSize个像素的宽度
*@param : s_y         LCD上起始y坐标
*         e_y         LCD上终止y坐标
*         position_x  LCD上垂直线所在的x坐标轴
*         LineSize    LCD上显示垂直线的宽度
*         color_p     要显示的颜色
*@retu  : void
******/
void LCD_DrawALine_NY(uint32_t s_y,uint32_t e_y,uint32_t position_x,uint32_t LineSize,Color_Type *color_p)
{
    uint32_t temp_x;
    
    for(temp_x = position_x;temp_x <= (position_x + LineSize);temp_x++)
    {
        LCD_DrawALine_Y(s_y,e_y,temp_x,color_p);
    }
}

/******
*@func  : LCD_FilledArea(uint32_t s_x,uint32_t e_x,uint32_t s_y,uint32_t e_y,Color_Type *color_p)
*@role  : LCD填充指定区域
*@param : s_y         LCD上起始y坐标
*         e_y         LCD上终止y坐标
*         s_x         LCD上起始x坐标
*         e_x         LCD上终止坐标
*         color_p     要显示的颜色
*@retu  : void
******/
void LCD_FilledArea(uint32_t s_x,uint32_t e_x,uint32_t s_y,uint32_t e_y,Color_Type *color_p)
{
    uint32_t i,j;
    
    for(j = s_y;j <= e_y;j++)
    {
        for(i = s_x;i <= e_x;i++)
        {
            LCD_PutSinglePixelToDisplay(i,j,color_p);
            
            color_p++;
        }
    }
}

/******
*@func  : LCD_Clear(void)
*@role  : LCD清屏，默认黑色
*@param : mode 1    白屏
*@retu  : void
******/
void LCD_Clear(uint8_t mode)
{
    bg_color.full = BLACK;
    
    if(mode)
    {
        bg_color.full = WHITE;
    }
    
    for(int i = 0; i < 1228800;)
    {
        led_buf[i]   = bg_color.full >> 8;
        led_buf[i+1] = (bg_color.full & 0xFF);
        i += 2;
    }
}

/******
*@func  : LCD_CirclePlot(uint32_t x0,uint32_t y0,uint32_t x,uint32_t y,Color_Type *color_p)
*@role  : 8点画圆法，圆的对称性,将圆划分为8份圆弧，确定一圆弧坐标即可确定其余部分
*           圆弧的划分从(0,R)开始顺时针一次编号
*@param : (x0,y0)        圆心
*         (x,y)          第一圆弧上坐标的一点坐标
*         color          填充的颜色
*@retu  : void
******/
void LCD_CirclePlot(uint32_t x0,uint32_t y0,uint32_t x,uint32_t y,Color_Type *color_p)
{
    LCD_PutSinglePixelToDisplay(x0+x,y0+y,color_p);    /* 第一部分圆弧坐标 */
    LCD_PutSinglePixelToDisplay(x0+y,y0+x,color_p);    /* 第二部分圆弧坐标 */
    LCD_PutSinglePixelToDisplay(x0+y,y0-x,color_p);    /* 第三部分圆弧坐标 */
    LCD_PutSinglePixelToDisplay(x0+x,y0-y,color_p);    /* 第四部分圆弧坐标 */
    LCD_PutSinglePixelToDisplay(x0-x,y0-y,color_p);    /* 第五部分圆弧坐标 */
    LCD_PutSinglePixelToDisplay(x0-y,y0-x,color_p);    /* 第六部分圆弧坐标 */
    LCD_PutSinglePixelToDisplay(x0-y,y0+x,color_p);    /* 第七部分圆弧坐标 */
    LCD_PutSinglePixelToDisplay(x0-x,y0+y,color_p);    /* 第八部分圆弧坐标 */
}

/******
*@func  : LCD_BreSenHam_Circle(uint32_t x0,uint32_t y0,uint32_t r,Color_Type *color_p,uint32_t solid)
*@role  : bresenham算法画圆
*           可实心可空心
*@param : (x0,y0)        圆心
*         r              半径
*         color          填充的颜色
*         solid          0 空心圆
*                        1 实心圆
*@retu  : void
******/
void LCD_BreSenHam_Circle(uint32_t x0,uint32_t y0,uint32_t r,Color_Type *color_p,uint32_t solid)
{
    int x,y,d;
    
    x = 0;
    y = r;
    d = 3 - 2*r;
    
    /* 空心圆 */
    if(solid == 0)
    {
        while(x <= y)
        {
            LCD_CirclePlot(x0,y0,x,y,color_p);
            
            if(d<0)
            {
                d += 4*x + 6;
            } else {
                d += 4*(x - y) + 10;
                y--;
            }
            x++;
        }
    }
    else if(solid == 1)
    {
        while(x <= y)
        {
            /* 实心圆填充原理其实是将x对应的每行进行填充 */
            for(int yi = x; yi <= y; yi++)
                LCD_CirclePlot(x0,y0,x,yi,color_p);
            
            if(d<0)
            {
                d += 4*x + 6;
            } else {
                d += 4*(x - y) + 10;
                y--;
            }
            x++;
        }
    }
}

/******
*@func  : LCD_DrawBrush(uint32_t x0,uint32_t y0,uint32_t r,Color_Type *color_p)
*@role  : 画笔矩阵填充
*           可实心可空心
*@param : (x0,y0)        矩阵中心
*         r              矩阵半径
*         color          填充的颜色
*@retu  : void
******/
void LCD_DrawBrush(uint32_t x0,uint32_t y0,uint32_t r,Color_Type *color_p)
{
    uint32_t x,y,d;
    
    x = x0-r;
    y = y0-r;
    d = 2*r;
    
    for(int i=y;i <= y+d;i++)
    {
        for(int j=x;j <= x+d;j++)
            LCD_PutSinglePixelToDisplay(j,i,color_p);
    }
}

/******
*@func  : LCD_DrawBresenhamLineCircle(uint16_t x0,uint16_t y0,uint16_t x1,uint16_t y1,uint16_t r,Color_Type *color_p)
*@role  : 两点之间连线
*@param : (x0,y0)        上次点的位置
*         (x1,y1)        现在点的位置
*         r              矩阵半径
*         color          填充的颜色
*@retu  : void
******/
void LCD_DrawBresenhamLineCircle(uint16_t x0,uint16_t y0,uint16_t x1,uint16_t y1,uint16_t r,Color_Type *color_p)
{
    /* 实时位置 */
    uint16_t x,y;
    
    /* 两点之间x，y的距离绝对值 */
    uint16_t distance_x,distance_y;
    
    /* 填充的点数以及判断填充参考量 */
    uint16_t fill_num,fill_flag,fill_flag_add;
    
    /* 每次移动的增量 */
    int16_t increment_x1,increment_x2,increment_y1,increment_y2;
    
    /* 记录当前数据 */
    distance_x = abs(x1-x0);
    distance_y = abs(y1-y0);
    
    /* 记录下一个位置 初始为最开始 */
    x = x0;
    y = y0;
    
    /* 对比新点x位置与上次x点位置 从而判断x轴的移向 */
    if(x1 == x0)
        increment_x1 = increment_x2 = 0;
    else
        increment_x1 = increment_x2 = (x1 > x0 ? 1 : -1);
    
    /* 对比新点y位置与上次y点位置 从而判断y轴的移向 */
    if(y1 == y0)
        increment_y1 = increment_y2 = 0;
    else
        increment_y1 = increment_y2 = (y1 > y0 ? 1 : -1);
    
    /* 比较 distance_x distance_y 从而配置参数 */
    if(distance_x >= distance_y)
    {
        increment_x2 = 0;
        increment_y1 = 0;
        fill_num = distance_x;
        fill_flag = distance_x / 2;
        fill_flag_add = distance_y;
    } else {
        increment_x1 = 0;
        increment_y2 = 0;
        fill_num = distance_y;
        fill_flag = distance_y / 2;
        fill_flag_add = distance_x;
    }
    
    for(int i=0; i<fill_num; i++)
    {
        /* 增量标志位增加 */
        fill_flag += fill_flag_add;
        
        /* 对其增量方向进行判断 */
        if(fill_flag >= fill_num)
        {
            fill_flag -= fill_num;
            x += increment_x2;
            y += increment_y2;
        }
        
        x += increment_x1;
        y += increment_y1;
        
        LCD_BreSenHam_Circle(x,y,r,color_p,1);
    }
}

/******
*@func  : LCD_ShowChar(uint32_t x,uint32_t y,char ch,uint8_t size,Color_Type *color_p)
*@role  : lcd上显示一个字符
*@param : (x,y)            显示的起始坐标
*         ch               要显示的字符
*         size             显示的字体大小
*         color_p          填充的颜色
*@retu  : void
******/
void LCD_ShowChar(uint32_t x,uint32_t y,char ch,uint8_t size,Color_Type *color_p)
{
    uint8_t csize;      //一个字符所对应的字符矩阵数
    uint8_t *cfont;     //指向该字符的矩阵
    uint8_t temp_char;  //临时存储一个字节的矩阵
    uint32_t y0 = y;    //记录初始y值
    
    /* 计算公式 推导归纳法 */
    csize = (size/8 + ((size%8) ? 1 : 0))*(size/2);
    
    /* 转换成字符所对应的下标 */
    ch = ch - ' ';
    
    switch(size)
    {
        case 12:
            cfont = (uint8_t *)ascii_12[ch];
            break;
        case 16:
            cfont = (uint8_t *)ascii_16[ch];
            break;
        case 24:
            cfont = (uint8_t *)ascii_24[ch];
            break;
        case 32:
            cfont = (uint8_t *)ascii_32[ch];
            break;
        default :
            break;
    }
    
    for(int y_row=0;y_row<csize;y_row++)
    {
        temp_char = *(cfont+y_row);
        
        /* 一个字节8位 */
        for(int char_data=0;char_data<8;char_data++)
        {
            if(temp_char & 0x80)
            {
                LCD_PutSinglePixelToDisplay(x,y,color_p);
            } else {
                LCD_PutSinglePixelToDisplay(x,y,&bg_color);
            }
            
            /* 移动到下一个点 */
            temp_char <<= 1;
            y++;
            
            /* 判断y是否越界 */
            if(y >= Display_V)
                return;
            
            /* 判断这一行是否结束 */
            if((y - y0) == size)
            {
                y = y0;
                x++;
                
                /* 判断x是否越界 */
                if(x >= Display_H)
                    return;
                
                break;      //跳出本次循环
            }
        }
    }
}

/******
*@func  : LCD_ShowString(uint32_t x,uint32_t y,char *str,uint8_t size,Color_Type *color_p)
*@role  : lcd上显示字符串
*@param : (x,y)            显示的起始坐标
*         str              要显示的字符串
*         size             显示的大小
*         color_p          填充的颜色
*@retu  : void
******/
void LCD_ShowString(uint32_t x,uint32_t y,char *str,uint8_t size,Color_Type *color_p)
{
    /* 不是非法字符 */
    while((*str <= '~') && (*str >= ' '))
    {
        /* x超出边界 */
        if(x >= 1024)
        {
            x = 0;
            y += size;
        }
        
        /* y超出边界 */
        if(y >= Display_V)
            break;
        
        LCD_ShowChar(x,y,*str,size,color_p);
        
        x += size / 2;
        str++;
    }
}
