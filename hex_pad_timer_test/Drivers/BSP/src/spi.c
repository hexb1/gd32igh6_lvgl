#include "spi.h"

/******
*@func : SPI4_Init()
*@role : 初始化SPI4，对SPI控制器配置
*@para : void
*@retu : void
******/
void SPI4_Init(void)
{
    //定义SPI4结构体
    spi_parameter_struct spi4_init;
    
    //配置SPI4_NSS
    gpio_mode_set(SPI4_NSS_GPIO_PORT, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, SPI4_NSS_PIN);
    gpio_output_options_set (SPI4_NSS_GPIO_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ, SPI4_NSS_PIN);
    
    //配置SPI4_SCK
    gpio_mode_set(SPI4_SCK_GPIO_PORT, GPIO_MODE_AF, GPIO_PUPD_NONE, SPI4_SCK_PIN);
    gpio_output_options_set (SPI4_SCK_GPIO_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ, SPI4_SCK_PIN);
    gpio_af_set(SPI4_SCK_GPIO_PORT, GPIO_AF_5, SPI4_SCK_PIN);
    
    //配置SPI4_MISO
    gpio_mode_set(SPI4_MISO_GPIO_PORT, GPIO_MODE_AF, GPIO_PUPD_NONE, SPI4_MISO_PIN);
    gpio_output_options_set (SPI4_MISO_GPIO_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ, SPI4_MISO_PIN);
    gpio_af_set(SPI4_MISO_GPIO_PORT, GPIO_AF_5, SPI4_MISO_PIN);
    
    //配置SPI4_MOSI
    gpio_mode_set(SPI4_MOSI_GPIO_PORT, GPIO_MODE_AF, GPIO_PUPD_NONE, SPI4_MOSI_PIN);
    gpio_output_options_set (SPI4_MOSI_GPIO_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ, SPI4_MOSI_PIN);
    gpio_af_set(SPI4_MOSI_GPIO_PORT, GPIO_AF_5, SPI4_MOSI_PIN);
    
    //配置SPI4
    spi4_init.clock_polarity_phase  = SPI_CK_PL_LOW_PH_1EDGE;      //时钟极性:CKPL = 0,即空闲低电平；时钟相位:CKPH=0，即在第一个时钟跳变沿采集一个数据
    spi4_init.device_mode           = SPI_MASTER;                  //主机模式
    spi4_init.endian                = SPI_ENDIAN_MSB;              //LF = 0，即MSB模式
    spi4_init.frame_size            = SPI_FRAMESIZE_8BIT;          //FF16 = 0,即8位数据帧格式
    spi4_init.nss                   = SPI_NSS_SOFT;                //SWNSSEN = 1,即软件模式，即NSS电平取决去SWNSS位
    spi4_init.prescale              = SPI_PSC_2;                   //主时钟预分频模式2,即PCLK/2
    spi4_init.trans_mode            = SPI_TRANSMODE_FULLDUPLEX;    //全双工模式
    spi_init(SPI4, &spi4_init);
    
    spi_enable(SPI4);       //使能SPI4
}

/******
*@func : SPI4_Init()
*@role : 发送一个字节
*@para : byte  发送的数据
*@retu : 返回spi状态
******/
uint8_t SPI4_Flash_Send_Byte(uint8_t byte)
{
    /* 等待发送区空 */
    while(RESET == spi_i2s_flag_get(SPI4, SPI_FLAG_TBE));
    
    /* 发送一个byte */
    spi_i2s_data_transmit(SPI4, byte);
    
    /* 等待接收完一个byte */
    while(RESET == spi_i2s_flag_get(SPI4, SPI_FLAG_RBNE));
    
    /* return the byte read from the SPI bus */
    return(spi_i2s_data_receive(SPI4));
}

/******
*@func : SPI4_Flash_Read_Byte()
*@role : 接收一个字节
*@para : void
*@retu : 返回接收数据
******/
uint8_t SPI4_Flash_Read_Byte(void)
{
  return(SPI4_Flash_Send_Byte(DUMMY_BYTE));
}

/******
*@func : SPI4__Flash_Write_Enable()
*@role : 写使能
*@para : void
*@retu : void
******/
void SPI4__Flash_Write_Enable(void)
{
    /* select the flash: chip select low */
    SPI4_FLASH_CS_L;

    /* send "write enable" instruction */
    SPI4_Flash_Send_Byte(WREN);

    /* deselect the flash: chip select high */
    SPI4_FLASH_CS_H;
}

/******
*@func : SPI4__Flash_Write_Enable()
*@role : 判w25q128是否忙 05命令读取
*@para : void
*@retu : void
******/
void SPI4_Flash_Wait_For_Write_End(void)
{
    uint8_t flash_status = 0;
    
    /* select the flash: chip select low */
    SPI4_FLASH_CS_L;

    /* send "read status register" instruction */
    SPI4_Flash_Send_Byte(RDSR);
    
    /* loop as long as the memory is busy with a write cycle */
    do {
      /* send a dummy byte to generate the clock needed by the flash
      and put the value of the status register in flash_status variable */
      flash_status = SPI4_Flash_Send_Byte(DUMMY_BYTE);
    } while(SET == (flash_status & WIP_FLAG));
    
    /* deselect the flash: chip select high */
    SPI4_FLASH_CS_H;
}

/******
*@func : SPI4_Flash_Sector_Erase()
*@role : 擦除扇区(4K)
*@para : sector_addr  擦除的地址
*@retu : void
******/
void SPI4_Flash_Sector_Erase(uint32_t sector_addr)
{
    /* enable the write access to the flash */
    SPI4__Flash_Write_Enable();     //写使能
    
    /* select the flash: chip select low */
    SPI4_FLASH_CS_L;
    
    SPI4_Flash_Send_Byte(SE);       //擦除指令
    
    /* send sector_addr high nibble address byte to write to */
    SPI4_Flash_Send_Byte((sector_addr & 0xFF0000) >> 16);
    
    /* send sector_addr medium nibble address byte to write to */
    SPI4_Flash_Send_Byte((sector_addr & 0xFF00) >> 8);
    
    /* send sector_addr low nibble address byte to write to */
    SPI4_Flash_Send_Byte(sector_addr & 0xFF);
    
    /* deselect the flash: chip select high */
    SPI4_FLASH_CS_H;
    
    /* wait the end of flash writing */
    SPI4_Flash_Wait_For_Write_End();
}

/******
*@func : SPI4_Flash_Page_Write()
*@role : 向闪存写入多个字节
*   @note : 最大不能超过一页（256）字节，跨页写丢失后面的数据
*@para : pbuffer            要写的数据
*        write_addr         写入数据的地址
*        num_byte_to_write  要写入的字节总数
*@retu : void
******/
void SPI4_Flash_Page_Write(uint8_t *pbuffer, uint32_t write_addr, uint16_t num_byte_to_write)
{
    /* enable the write access to the flash */
    SPI4__Flash_Write_Enable();
    
    /* select the flash: chip select low */
    SPI4_FLASH_CS_L;
    
    /* send "write to memory" instruction */
    SPI4_Flash_Send_Byte(WRITE);
    
    /* send write_addr high nibble address byte to write to */
    SPI4_Flash_Send_Byte((write_addr & 0xFF0000) >> 16);
    
    /* send write_addr medium nibble address byte to write to */
    SPI4_Flash_Send_Byte((write_addr & 0xFF00) >> 8);
    
    /* send write_addr low nibble address byte to write to */
    SPI4_Flash_Send_Byte(write_addr & 0xFF);
    
    /* while there is data to be written on the flash */
    while(num_byte_to_write--) 
    {
        /* send the current byte */
        SPI4_Flash_Send_Byte(*pbuffer);
        
        /* point on the next byte to be written */
        pbuffer++;
    }
    
    /* deselect the flash: chip select high */
    SPI4_FLASH_CS_H;
    
    /* wait the end of flash writing */
    SPI4_Flash_Wait_For_Write_End();
}

/******
*@func : SPI4_Flash_Buffer_Write()
*@role : 向闪存写入数据
*@para : pbuffer            要写的数据
*        write_addr         写入数据的地址
*        num_byte_to_write  要写入的字节总数
*@retu : void
******/
void SPI4_Flash_Buffer_Write(uint8_t *pbuffer, uint32_t write_addr, uint16_t num_byte_to_write)
{
    uint8_t num_of_page = 0, num_of_single = 0, addr = 0, count = 0, temp = 0;
    
    addr          = write_addr % SPI4_FLASH_PAGE_SIZE;
    count         = SPI4_FLASH_PAGE_SIZE - addr;
    num_of_page   = num_byte_to_write / SPI4_FLASH_PAGE_SIZE;
    num_of_single = num_byte_to_write % SPI4_FLASH_PAGE_SIZE;
    
    /* write_addr is SPI4_FLASH_PAGE_SIZE aligned */
    if(0 == addr) {
       /* num_byte_to_write < SPI_FLASH_PAGE_SIZE */
       if(0 == num_of_page) {
           SPI4_Flash_Page_Write(pbuffer, write_addr, num_byte_to_write);
       } else {
           /* num_byte_to_write >= SPI_FLASH_PAGE_SIZE */
           while(num_of_page--) {
               SPI4_Flash_Page_Write(pbuffer, write_addr, SPI4_FLASH_PAGE_SIZE);
               write_addr += SPI4_FLASH_PAGE_SIZE;
               pbuffer += SPI4_FLASH_PAGE_SIZE;
           }
           SPI4_Flash_Page_Write(pbuffer, write_addr, num_of_single);
       }
    } else {
       /* write_addr is not SPI_FLASH_PAGE_SIZE aligned */
       if(0 == num_of_page) {
           /* (num_byte_to_write + write_addr) > SPI_FLASH_PAGE_SIZE */
           if(num_of_single > count) {
               temp = num_of_single - count;
               SPI4_Flash_Page_Write(pbuffer, write_addr, count);
               write_addr += count;
               pbuffer += count;
               SPI4_Flash_Page_Write(pbuffer, write_addr, temp);
           } else {
               SPI4_Flash_Page_Write(pbuffer, write_addr, num_byte_to_write);
           }
       } else {
           /* num_byte_to_write >= SPI_FLASH_PAGE_SIZE */
           num_byte_to_write -= count;
           num_of_page = num_byte_to_write / SPI4_FLASH_PAGE_SIZE;
           num_of_single = num_byte_to_write % SPI4_FLASH_PAGE_SIZE;
            
           SPI4_Flash_Page_Write(pbuffer, write_addr, count);
           write_addr += count;
           pbuffer += count;
           
           while(num_of_page--) {//发送完剩余的整页数
               SPI4_Flash_Page_Write(pbuffer, write_addr, SPI4_FLASH_PAGE_SIZE);
               write_addr += SPI4_FLASH_PAGE_SIZE;
               pbuffer += SPI4_FLASH_PAGE_SIZE;
           }
           
           if(0 != num_of_single) {//还剩没法送完的
               SPI4_Flash_Page_Write(pbuffer, write_addr, num_of_single);
           }
       }
    }
}

/******
*@func : SPI4_Flash_Buffer_Read()
*@role : 从闪存中读取数据
*@para : pbuffer            要存放读出的数据
*        read_addr         要读数据的地址
*        num_byte_to_read  要读数据的字节总数
*@retu : void
******/
void SPI4_Flash_Buffer_Read(uint8_t *pbuffer, uint32_t read_addr, uint32_t num_byte_to_read)
{
    /* select the flash: chip slect low */
    SPI4_FLASH_CS_L;
    
    /* send "read from memory " instruction */
    SPI4_Flash_Send_Byte(READ);
    
    /* send read_addr high nibble address byte to read from */
    SPI4_Flash_Send_Byte((read_addr & 0xFF0000) >> 16);
    
    /* send read_addr medium nibble address byte to read from */
    SPI4_Flash_Send_Byte((read_addr & 0xFF00) >> 8);
    
    /* send read_addr low nibble address byte to read from */
    SPI4_Flash_Send_Byte(read_addr & 0xFF);
    
    /* while there is data to be read */
    while(num_byte_to_read--) {
        /* read a byte from the flash */
        *pbuffer = SPI4_Flash_Send_Byte(DUMMY_BYTE);
        
        /* point to the next location where the byte read will be saved */
        pbuffer++;
    }
    
    /* deselect the flash: chip select high */
    SPI4_FLASH_CS_H;
}