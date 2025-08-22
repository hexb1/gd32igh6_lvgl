#ifndef _SPI_H
#define _SPI_H

#include "gd32f4xx.h"
#include "systick.h"

/****** SPI操作W25Q128寄存器指令 ******/
#define  WRITE                   0x02     /* write to memory instruction */
#define  QUADWRITE               0x32     /* quad write to memory instruction */
#define  WRSR                    0x01     /* write status register instruction */
#define  WREN                    0x06     /* write enable instruction */

#define  READ                    0x03     /* read from memory instruction */
#define  QUADREAD                0x6B     /* read from memory instruction */
#define  RDSR                    0x05     /* read status register instruction */
#define  RDID                    0x9F     /* read identification */
#define  SE                      0x20     /* sector erase instruction */
#define  BE                      0xC7     /* bulk erase instruction */

#define  WTSR                    0x05     /* write status register instruction */

#define  WIP_FLAG                0x01     /* write in progress(wip) flag */
#define  DUMMY_BYTE              0xA5     /* receive data instruction */


/****** SPI4引脚定义 ******/
#define SPI4_NSS_PIN        GPIO_PIN_6
#define SPI4_NSS_GPIO_PORT  GPIOF

#define SPI4_SCK_PIN        GPIO_PIN_7
#define SPI4_SCK_GPIO_PORT  GPIOF

#define SPI4_MISO_PIN        GPIO_PIN_8
#define SPI4_MISO_GPIO_PORT  GPIOF

#define SPI4_MOSI_PIN        GPIO_PIN_9
#define SPI4_MOSI_GPIO_PORT  GPIOF

/****** SPI4参数定义 ******/
#define SPI4_FLASH_PAGE_SIZE     256
#define SPI4_FLASH_CS_L          gpio_bit_reset(SPI4_NSS_GPIO_PORT,SPI4_NSS_PIN)
#define SPI4_FLASH_CS_H          gpio_bit_set(SPI4_NSS_GPIO_PORT,SPI4_NSS_PIN)

/****** 函数部分 ******/
void SPI4_Init(void);
void SPI4_Flash_Sector_Erase(uint32_t sector_addr);
void SPI4_Flash_Buffer_Write(uint8_t *pbuffer, uint32_t write_addr, uint16_t num_byte_to_write);
void SPI4_Flash_Buffer_Read(uint8_t *pbuffer, uint32_t read_addr, uint32_t num_byte_to_read);

#endif