#include "gt911.h"
#include "lcd.h"

uint32_t WriteReadStatus = 0;                       //读写状态标志位
uint8_t  TXBuffer[BUFFER_SIZE];                     //发送缓冲区大小
uint8_t  RXBuffer[4096];                            //接收缓冲区大小

GT911_Coordinate_Struct GT911_coordinate;           //定义GT911结构体

const uint8_t GT911[186] =  
{
    0x5B,0x00,0x04,0x58,0x02,0x05,0x0D,0x00,0x02,0x0F,
    0x28,0x0F,0x50,0x32,0x03,0x05,0x00,0x00,0x00,0x00,
    0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x87,0x29,0x0A,
    0x2D,0x2F,0x0F,0x0A,0x00,0x00,0x00,0x02,0x02,0x1C,
    0x00,0x00,0x00,0x00,0x00,0x03,0x64,0x32,0x00,0x00,
    0x00,0x1E,0x50,0x94,0xC5,0x02,0x07,0x00,0x00,0x04,
    0xA3,0x21,0x00,0x8C,0x28,0x00,0x78,0x31,0x00,0x69,
    0x3B,0x00,0x5D,0x48,0x00,0x5D,0x00,0x00,0x00,0x00,
    0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
    0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
    0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
    0x00,0x00,0x02,0x04,0x06,0x08,0x0A,0x0C,0x0E,0x10,
    0x12,0x14,0xFF,0xFF,0xFF,0xFF,0x00,0x00,0x00,0x00,
    0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
    0x00,0x00,0x00,0x02,0x04,0x06,0x08,0x0A,0x0C,0x1D,
    0x1E,0x1F,0x20,0x21,0x22,0x24,0x26,0x28,0xFF,0xFF,
    0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0x00,0x00,
    0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
    0x00,0x00,0x00,0x00,0x27,0x01
};

/****** 定义I2C出错状态 ******/
enum {
    I2C_ERROR_NACK = 0,
    I2C_ERROR_BUS  = 1,
    I2C_ACK        = 2
}I2C_EORSta;


/****** 初始化触摸屏参数 ******/
TOUCH_PARAM_TypeDef touch_param = 
{
    .max_width       = 1024,
    .max_height      = 600,
    .config_reg_addr = 0x8050,
};

void GT911_IO_Init(void)
{
    //配置SDA
    gpio_mode_set(GT911_SDA_GPIO_PORT, GPIO_MODE_AF, GPIO_PUPD_PULLUP, GT911_SDA_PIN);
    gpio_output_options_set(GT911_SDA_GPIO_PORT, GPIO_OTYPE_OD, GPIO_OSPEED_50MHZ, GT911_SDA_PIN);
    gpio_af_set(GT911_SDA_GPIO_PORT, GPIO_AF_4, GT911_SDA_PIN);
    
    //配置SCL
    gpio_mode_set(GT911_SCL_GPIO_PORT, GPIO_MODE_AF, GPIO_PUPD_PULLUP, GT911_SCL_PIN);
    gpio_output_options_set(GT911_SCL_GPIO_PORT, GPIO_OTYPE_OD, GPIO_OSPEED_50MHZ, GT911_SCL_PIN);
    gpio_af_set(GT911_SCL_GPIO_PORT, GPIO_AF_4, GT911_SCL_PIN);
}

void GT911_I2C1_Init(void)
{
    /* configure I2C clock */
    i2c_clock_config(I2C1,100000,I2C_DTCY_2);
    
    /* configure I2C address */
    i2c_mode_addr_config(I2C1,I2C_I2CMODE_ENABLE,I2C_ADDFORMAT_7BITS,0x5d);
    
    /* enable I2C1 */
    i2c_enable(I2C1);
    
    /* enable acknowledge */
    i2c_ack_config(I2C1,I2C_ACK_ENABLE);
}

static void I2C_Start(uint32_t I2Cx, uint8_t address, uint32_t direction)
{
    i2c_start_on_bus(I2Cx);                           //发送START信号
    while(!i2c_flag_get(I2Cx, I2C_FLAG_SBSEND));      //等待起始条件发送完成
    
    i2c_master_addressing(I2Cx, address, direction);  //发送设备地址
    while(!i2c_flag_get(I2Cx, I2C_FLAG_ADDSEND));     //等待设备地址发送完成
    
    i2c_flag_clear(I2Cx, I2C_FLAG_ADDSEND);           //清除设备地址发送完成标志ADDSEND
}

void I2C_Stop(uint32_t I2Cx)
{
    i2c_stop_on_bus(I2Cx);                      //发送STOP信号
    while(I2C_CTL0(I2Cx) &I2C_CTL0_STOP);       //等待STOP发送完毕
}

void I2C_Send_Data(uint32_t I2Cx, uint8_t data)
{
    i2c_data_transmit(I2Cx, data);              //发送数据
    while(!i2c_flag_get(I2Cx, I2C_FLAG_BTC));   //等待寄存器数据发送完毕
}

uint8_t I2C_Receive_Data(uint32_t I2Cx)
{
    while(!i2c_flag_get(I2Cx, I2C_FLAG_RBNE));  //接收时，数据寄存器非空
    return i2c_data_receive(I2Cx);              //返回接受的数据
}

//24C02
void EEPROM_Read(uint32_t I2Cx, uint8_t chipadder, uint16_t address, uint8_t *data, uint32_t len)
{
    uint32_t i;
    uint8_t address_H;
    
    while(i2c_flag_get(I2Cx, I2C_FLAG_I2CBSY));       //等待总线空闲，防止多主机总线竞争
    
    I2C_Start(I2Cx, chipadder, I2C_TRANSMITTER);      //起始信号
    
    address_H = (uint8_t)((address>>8)&0xff);         //地址高8位
    I2C_Send_Data(I2Cx, address_H);                   //发送高8位地址
    address_H = (uint8_t)(address&0xff);              //地址低8位
    I2C_Send_Data(I2Cx, address_H);                   //发送低8位地址
    while(!i2c_flag_get(I2Cx, I2C_FLAG_BTC)){};       //等待发送完毕
    
    I2C_Start(I2Cx, chipadder, I2C_RECEIVER);         //重启动START信号，准备接收
    
    for(i=0;i<len;i++)
    {
        if(i==len-1)
        {
            i2c_ack_config(I2Cx, I2C_ACK_DISABLE);
        }
        *(i+data) = I2C_Receive_Data(I2Cx);           //读取接收数据
    }
    
    I2C_Stop(I2Cx);                                   //停止信号
    i2c_ack_config(I2Cx, I2C_ACK_ENABLE);
}

void EEPROM_Write(uint32_t I2Cx, uint8_t chipadder, uint16_t address, uint8_t *data, uint8_t len)
{
    uint8_t address_H;
    uint8_t i;
    
    while(i2c_flag_get(I2Cx, I2C_FLAG_I2CBSY));    //等待总线空闲,防止多主机总线竞争
    
    I2C_Start(I2Cx, chipadder, I2C_TRANSMITTER);   //启动总线发送和设备寻址
    
    /*发送地址 */
    address_H = (uint8_t)((address>>8)&0xff);
    I2C_Send_Data(I2Cx, address_H);
    address_H = (uint8_t)(address&0xff);
    I2C_Send_Data(I2Cx, address_H); 
    
    for(i=0;i<len;i++)
    {
        I2C_Send_Data(I2Cx, *(data+i));            //发送待写入的字节数据
    }
    
    I2C_Stop(I2Cx);                                //发送结束信号
}

uint8_t GT9147_Send_Cfg(uint8_t mode)
{
    uint8_t buf[2]={0,0};
    uint8_t i=0;
    
    buf[1]=mode;                                    //是否写入到GT9147 FLASH  即是否掉电保存
    
    for(i=0;i<sizeof(GT911);i++) 
        buf[0] += GT911[i];                         //计算校验和
    
    buf[0] = (~buf[0])+1;
    
    EEPROM_Write(I2C1, CHIPADDER, GT_CFGS_REG, (uint8_t*)GT911, 186);     //发送寄存器配置
    delay_1ms(5);
    
    EEPROM_Write(I2C1,CHIPADDER,GT_CHECK_REG,buf,2);        //写入校验和，和配置更新标志位
    
    EEPROM_Read (I2C1, CHIPADDER, GT_CFGS_REG, RXBuffer, sizeof(GT911)); 
    return 0;
}

void GT911_Init(void)
{
    uint8_t id;
    
    EEPROM_Read (I2C1,CHIPADDER,GT_PID_REG, RXBuffer, 1);      //读取IP号
    id = RXBuffer[0];
    
    RXBuffer[0] = 0x2;
    EEPROM_Write(I2C1, CHIPADDER, GT_CTRL_REG, RXBuffer, 1);    //软件复位GT911
    EEPROM_Read (I2C1,CHIPADDER,GT_CFGS_REG, RXBuffer, 186);    //读取GT_CFGS_REG寄存器
    delay_1ms(20);
    
    GT9147_Send_Cfg(1);
    delay_1ms(5);
    
    RXBuffer[0] = 0;
    EEPROM_Write(I2C1, CHIPADDER, GT_CTRL_REG, RXBuffer, 1);    //结束复位
}

void GT911_id(void)
{
    gpio_mode_set(LCD_INT_GPIO_PORT, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, LCD_INT_PIN);
    gpio_output_options_set(LCD_INT_GPIO_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_MAX, LCD_INT_PIN);
    
    gpio_bit_reset(LCD_RST_GPIO_PORT, LCD_RST_PIN);                 //复位
    gpio_bit_reset(LCD_INT_GPIO_PORT, LCD_INT_PIN); 
    
    gpio_bit_set(LCD_BL_GPIO_PORT, LCD_BL_PIN);   //开背光
    delay_1ms(12);
    
    gpio_bit_set(LCD_RST_GPIO_PORT, LCD_RST_PIN);
    delay_1ms(60);
    
    gpio_mode_set(LCD_INT_GPIO_PORT, GPIO_MODE_INPUT, GPIO_PUPD_NONE, LCD_INT_PIN);
    gpio_output_options_set(LCD_INT_GPIO_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_MAX, LCD_INT_PIN);
    delay_1ms(2);
}

void GT911_GetCoordinateX1_Y1(void)
{
    GT911_coordinate.GT911_X1 = ((RXBuffer[0x11]<<8) | RXBuffer[0x10]);
    GT911_coordinate.GT911_Y1 = ((RXBuffer[0x13]<<8) | RXBuffer[0x12]);
}

void GT911_GetCoordinateX2_Y2(void)
{
    GT911_coordinate.GT911_X2 = ((RXBuffer[0x19]<<8) | RXBuffer[0x18]);
    GT911_coordinate.GT911_Y2 = ((RXBuffer[0x1b]<<8) | RXBuffer[0x1a]);
}

void GT911_GetCoordinateX3_Y3(void)
{
    GT911_coordinate.GT911_X3 = ((RXBuffer[0x21]<<8) | RXBuffer[0x20]);
    GT911_coordinate.GT911_Y3 = ((RXBuffer[0x23]<<8) | RXBuffer[0x22]);
}

void GT911_GetCoordinateX4_Y4(void)
{
    GT911_coordinate.GT911_X4 = ((RXBuffer[0x29]<<8) | RXBuffer[0x28]);
    GT911_coordinate.GT911_Y4 = ((RXBuffer[0x2b]<<8) | RXBuffer[0x2a]);
}

void GT911_GetCoordinateX5_Y5(void)
{
    GT911_coordinate.GT911_X5 = ((RXBuffer[0x31]<<8) | RXBuffer[0x30]);
    GT911_coordinate.GT911_Y5 = ((RXBuffer[0x3b]<<8) | RXBuffer[0x3a]);
}


void GT911_GetCoordinate(uint8_t touch_number)
{
    uint16_t x,y;
    
    if(touch_number == 0x01)
    {
        GT911_GetCoordinateX1_Y1();
    }else if(touch_number == 0x02)
    {
        GT911_GetCoordinateX1_Y1();
        GT911_GetCoordinateX2_Y2();
    }else if(touch_number == 0x03)
    {
        GT911_GetCoordinateX1_Y1();
        GT911_GetCoordinateX2_Y2();
        GT911_GetCoordinateX3_Y3();
    }else if(touch_number == 0x04)
    {
        GT911_GetCoordinateX1_Y1();
        GT911_GetCoordinateX2_Y2();
        GT911_GetCoordinateX3_Y3();
        GT911_GetCoordinateX4_Y4();
    }else if(touch_number == 0x05)
    {
        GT911_GetCoordinateX1_Y1();
        GT911_GetCoordinateX2_Y2();
        GT911_GetCoordinateX3_Y3();
        GT911_GetCoordinateX4_Y4();
        GT911_GetCoordinateX5_Y5();
    }
}

uint8_t GT911_IsPressed(void)
{
    uint8_t flag = 0;
    
    memset(RXBuffer,0,sizeof(RXBuffer));
    EEPROM_Read (I2C1,CHIPADDER,GT_COORD_REG, RXBuffer,0x36);
    
    if((RXBuffer[0x0e] & 0x80) && (RXBuffer[0x0e]&0x0F))
    {
        flag = 1;
#if FIVE_TOUCH_ENABLE
        GT911_GetCoordinate(RXBuffer[0]&0x0F);
#else
        GT911_GetCoordinateX1_Y1();
#endif
    }
    
    RXBuffer[0] = 0;
    EEPROM_Write(I2C1,CHIPADDER,GT_GSTID_REG,RXBuffer,1);
    return flag;
}