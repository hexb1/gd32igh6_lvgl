#include "sdram.h"

/****************************
*@func : EXMC_SDRAM_IO_Init
*@role : 初始化SDRAMIO口
*@parm : void
*@retu : void
****************************/
void EXMC_SDRAM_IO_Init(void)
{
     /* SDNE0(PC2),SDCKE0(PC3) pin configuration */
    gpio_af_set(GPIOC, GPIO_AF_12, GPIO_PIN_2|GPIO_PIN_3);
    gpio_mode_set(GPIOC, GPIO_MODE_AF, GPIO_PUPD_PULLUP, GPIO_PIN_2|GPIO_PIN_3);
    gpio_output_options_set(GPIOC, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_2|GPIO_PIN_3);

    /* D2(PD0),D3(PD1),D13(PD8),D14(PD9),D15(PD10),D0(PD14),D1(PD15) pin configuration */
    gpio_af_set(GPIOD, GPIO_AF_12, GPIO_PIN_0|GPIO_PIN_1|GPIO_PIN_8|GPIO_PIN_9|GPIO_PIN_10|GPIO_PIN_14|GPIO_PIN_15);
    gpio_mode_set(GPIOD, GPIO_MODE_AF, GPIO_PUPD_PULLUP, GPIO_PIN_0|GPIO_PIN_1|GPIO_PIN_8|GPIO_PIN_9|GPIO_PIN_10|GPIO_PIN_14|GPIO_PIN_15);
    gpio_output_options_set(GPIOD, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_0|GPIO_PIN_1|GPIO_PIN_8|GPIO_PIN_9|GPIO_PIN_10|GPIO_PIN_14|GPIO_PIN_15);

    /* NBL0(PE0),NBL1(PE1),D4(PE7),D5(PE8),D6(PE9),D7(PE10),D8(PE11),D9(PE12),D10(PE13),D11(PE14),D12(PE15) pin configuration */
    gpio_af_set(GPIOE, GPIO_AF_12, GPIO_PIN_0|GPIO_PIN_1|GPIO_PIN_7|GPIO_PIN_8|GPIO_PIN_9|GPIO_PIN_10|GPIO_PIN_11|GPIO_PIN_12|GPIO_PIN_13|GPIO_PIN_14|GPIO_PIN_15);
    gpio_mode_set(GPIOE, GPIO_MODE_AF, GPIO_PUPD_PULLUP, GPIO_PIN_0|GPIO_PIN_1|GPIO_PIN_7|GPIO_PIN_8|GPIO_PIN_9|GPIO_PIN_10|GPIO_PIN_11|GPIO_PIN_12|GPIO_PIN_13|GPIO_PIN_14|GPIO_PIN_15);
    gpio_output_options_set(GPIOE, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_0|GPIO_PIN_1|GPIO_PIN_7|GPIO_PIN_8|GPIO_PIN_9|GPIO_PIN_10|GPIO_PIN_11|GPIO_PIN_12|GPIO_PIN_13|GPIO_PIN_14|GPIO_PIN_15);

    /* A0(PF0),A1(PF1),A2(PF2),A3(PF3),A4(PF4),A5(PF5),NRAS(PF11),A6(PF12),A7(PF13),A8(PF14),A9(PF15) pin configuration */
    gpio_af_set(GPIOF, GPIO_AF_12, GPIO_PIN_0|GPIO_PIN_1|GPIO_PIN_2|GPIO_PIN_3|GPIO_PIN_4|GPIO_PIN_5|GPIO_PIN_11|GPIO_PIN_12|GPIO_PIN_13|GPIO_PIN_14|GPIO_PIN_15);
    gpio_mode_set(GPIOF, GPIO_MODE_AF, GPIO_PUPD_PULLUP, GPIO_PIN_0|GPIO_PIN_1|GPIO_PIN_2|GPIO_PIN_3|GPIO_PIN_4| GPIO_PIN_5|GPIO_PIN_11|GPIO_PIN_12|GPIO_PIN_13|GPIO_PIN_14|GPIO_PIN_15);
    gpio_output_options_set(GPIOF, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_0|GPIO_PIN_1|GPIO_PIN_2|GPIO_PIN_3|GPIO_PIN_4|GPIO_PIN_5|GPIO_PIN_11|GPIO_PIN_12|GPIO_PIN_13|GPIO_PIN_14|GPIO_PIN_15);

    /* A10(PG0),A11(PG1),A12(PG2),A14(PG4),A15(PG5),SDCLK(PG8),NCAS(PG15) pin configuration */
    gpio_af_set(GPIOG, GPIO_AF_12, GPIO_PIN_0|GPIO_PIN_1|GPIO_PIN_2|GPIO_PIN_8|GPIO_PIN_15);
    gpio_mode_set(GPIOG, GPIO_MODE_AF, GPIO_PUPD_PULLUP, GPIO_PIN_0|GPIO_PIN_1|GPIO_PIN_2|GPIO_PIN_8|GPIO_PIN_15);
    gpio_output_options_set(GPIOG, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_0|GPIO_PIN_1|GPIO_PIN_2|GPIO_PIN_8|GPIO_PIN_15);
    
    /* SDNWE(PC0) pin configuration */
    gpio_af_set(GPIOC, GPIO_AF_12, GPIO_PIN_0);
    gpio_mode_set(GPIOC, GPIO_MODE_AF, GPIO_PUPD_PULLUP, GPIO_PIN_0);
    gpio_output_options_set(GPIOC, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_0);
}

/****************************
*@func : EXMC_SDRAMx_Init
*@role : 对SDRAM的初始化
*@parm : sdram_device     选择 SDRAM DEVICE
*@retu : void
****************************/
void EXMC_SDRAMx_Init(uint32_t sdram_device)
{
    //定义EXMC_SDRAM(控制寄存器)结构体
    exmc_sdram_parameter_struct             sdram_init_struct;
    
    //定义EXMC_Timing(时序寄存器)结构体
    exmc_sdram_timing_parameter_struct      sdram_timing_init_struct;
    
    //定义EXMC_Command(命令寄存器)结构体
    exmc_sdram_command_parameter_struct     sdram_command_init_struct;
    
    uint32_t command_content = 0;       //指令数量
    uint32_t bank_select;               //SDRAM device选择
    uint32_t timeout = SDRAM_TIMEOUT;   //超时时间
    
    if(EXMC_SDRAM_DEVICE0 == sdram_device)
    {
        bank_select = EXMC_SDRAM_DEVICE0_SELECT;
    }else {
        bank_select = EXMC_SDRAM_DEVICE1_SELECT;
    }
    
    /* EXMC SDRAM device initialization sequence */
    
    /* Step 1 : configure SDRAM timing registers (配置时序寄存器) */
    /* LMRD: min = 2tck */
    sdram_timing_init_struct.load_mode_register_delay = 2;//初始化等待时间，标准延时2个周期
    /* XSRD: min = 72ns */
    sdram_timing_init_struct.exit_selfrefresh_delay = 9;//退出自刷新延时，通常设置7到10个时钟周期
    /* RASD: min=42ns , max=100k (ns) */
    sdram_timing_init_struct.row_address_select_delay = 6;//行地址选择延迟参数 慢速6-8个周期
    /* ARFD: min=60ns */
    sdram_timing_init_struct.auto_refresh_delay = 8;//用于配置 SDRAM 自动刷新延时参数 快速模式为5-10个周期
    /* WRD:  min=2tck */
    sdram_timing_init_struct.write_recovery_delay = 2;//写恢复延时参数 标准1-2个时钟周期
    /* RPD:  min=15ns */
    sdram_timing_init_struct.row_precharge_delay = 2;//配置 SDRAM 行预充电延迟的参数 标准2-4个周期
    /* RCD:  min=15ns */
    sdram_timing_init_struct.row_to_column_delay = 2;//配置 SDRAM 行到列延迟  标准2-4个周期

    /* step 2 : configure SDRAM control registers (配置SDRAM控制器) */
    sdram_init_struct.sdram_device = sdram_device;                          //SDRAM device 选择
    sdram_init_struct.column_address_width = EXMC_SDRAM_COW_ADDRESS_9;      //列地址位宽 9位
    sdram_init_struct.row_address_width = EXMC_SDRAM_ROW_ADDRESS_13;        //行地址位宽 13位
    sdram_init_struct.data_width = EXMC_SDRAM_DATABUS_WIDTH_16B;            //数据总线宽度 16位
    sdram_init_struct.internal_bank_number = EXMC_SDRAM_4_INTER_BANK;       //内部bank数量 4个
    sdram_init_struct.cas_latency = EXMC_CAS_LATENCY_3_SDCLK;               //CAS延迟 3个周期
    sdram_init_struct.write_protection = DISABLE;                           //禁用写保护
    sdram_init_struct.sdclock_config = EXMC_SDCLK_PERIODS_2_HCLK;           //时钟配置 2个HCLK 240/2 = 120MHZ
    sdram_init_struct.burst_read_switch = ENABLE;                           //使能突发读
    sdram_init_struct.pipeline_read_delay = EXMC_PIPELINE_DELAY_2_HCLK;     //流水线都延迟 2个HCLK
    sdram_init_struct.timing  = &sdram_timing_init_struct;
    /* EXMC SDRAM bank initialization */
    exmc_sdram_init(&sdram_init_struct);

    /* step 3 : configure CKE high command */
    sdram_command_init_struct.command = EXMC_SDRAM_CLOCK_ENABLE;            //时钟使能命令
    sdram_command_init_struct.bank_select = bank_select;                    //选择SDRAM bank
    sdram_command_init_struct.auto_refresh_number = EXMC_SDRAM_AUTO_REFLESH_2_SDCLK;    //2个自动刷新周期
    sdram_command_init_struct.mode_register_content = 0;                    //模式寄存器内容
    /* wait until the SDRAM controller is ready */
    while((exmc_flag_get(sdram_device, EXMC_SDRAM_FLAG_NREADY) != RESET) && (timeout > 0)) {  //EXMC_SDRAM_FLAG_NREADY 未准备就绪态
        timeout--;
    }
    /* send the command */
    exmc_sdram_command_config(&sdram_command_init_struct);

    /* step 4 : insert 10ms delay */
    delay_1ms(10);

    /* step 5 : configure precharge all command */
    sdram_command_init_struct.command = EXMC_SDRAM_PRECHARGE_ALL;       //所有存储区预充电命令
    sdram_command_init_struct.bank_select = bank_select;                //选择SDRAM bank
    sdram_command_init_struct.auto_refresh_number = EXMC_SDRAM_AUTO_REFLESH_2_SDCLK;    //2个自动刷新周期
    sdram_command_init_struct.mode_register_content = 0;                //模式寄存器内容
    /* wait until the SDRAM controller is ready */
    timeout = SDRAM_TIMEOUT;
    while((exmc_flag_get(sdram_device, EXMC_SDRAM_FLAG_NREADY) != RESET) && (timeout > 0)) {
        timeout--;
    }
    /* send the command */
    exmc_sdram_command_config(&sdram_command_init_struct);

    /* step 6 : configure Auto-Refresh command */
    sdram_command_init_struct.command = EXMC_SDRAM_AUTO_REFRESH;        //自动刷新命令
    sdram_command_init_struct.bank_select = bank_select;                //选择SDRAM bank
    sdram_command_init_struct.auto_refresh_number = EXMC_SDRAM_AUTO_REFLESH_9_SDCLK;    //9个自动刷新周期
    sdram_command_init_struct.mode_register_content = 0;                //模式寄存器内容
    /* wait until the SDRAM controller is ready */
    timeout = SDRAM_TIMEOUT;
    while((exmc_flag_get(sdram_device, EXMC_SDRAM_FLAG_NREADY) != RESET) && (timeout > 0)) {
        timeout--;
    }
    /* send the command */
    exmc_sdram_command_config(&sdram_command_init_struct);

    /* step 7 : configure load mode register command */
    /* program mode register */
    command_content = (uint32_t)SDRAM_MODEREG_BURST_LENGTH_4|//突发长度4
                      SDRAM_MODEREG_BURST_TYPE_SEQUENTIAL   | //顺寻突发
                      SDRAM_MODEREG_CAS_LATENCY_3           | //列选通潜伏期
                      SDRAM_MODEREG_OPERATING_MODE_STANDARD |  //Operating Mode 运行模式  标准
                      SDRAM_MODEREG_WRITEBURST_MODE_SINGLE;                 //模式寄存器内容
    sdram_command_init_struct.command = EXMC_SDRAM_LOAD_MODE_REGISTER;      //加载模式寄存器命令
    sdram_command_init_struct.bank_select = bank_select;                    //选择SDRAM bank
    sdram_command_init_struct.auto_refresh_number = EXMC_SDRAM_AUTO_REFLESH_2_SDCLK;    ///2个自动刷新周期
    sdram_command_init_struct.mode_register_content = command_content;      //配置模式寄存器内容
    
    /* wait until the SDRAM controller is ready */
    timeout = SDRAM_TIMEOUT;
    while((exmc_flag_get(sdram_device, EXMC_SDRAM_FLAG_NREADY) != RESET) && (timeout > 0)) {
        timeout--;
    }
    /* send the command */
    exmc_sdram_command_config(&sdram_command_init_struct);

    /* step 8 : set the auto-refresh rate counter (自动刷新间隔寄存器) */
    /* 64ms, 8192-cycle refresh, 64ms/8192=7.81us
     * SDCLK_Freq = SYS_Freq/2  (SYS_Freq = 200)
     * (7.81 us * SDCLK_Freq) - 20 */
    exmc_sdram_refresh_count_set(761);

    /* wait until the SDRAM controller is ready */
    timeout = SDRAM_TIMEOUT;
    while((exmc_flag_get(sdram_device, EXMC_SDRAM_FLAG_NREADY) != RESET) && (timeout > 0)) {
        timeout--;
    }
}

/****************************
*@func : Fill_Buffer
*@role : 指定值填充缓冲区
*@parm : pbuffer         缓冲区
*        buffer_lengh    缓冲区长度
*        offset          要写入的值
*@retu : void
****************************/
void Fill_Buffer(uint8_t *pbuffer, uint16_t buffer_lengh, uint16_t offset)
{
    uint16_t index;
    
    for(index = 0;index < buffer_lengh;index++)
    {
        pbuffer[index] = index + offset;
    }
}

/****************************
*@func : SDRAM_WriteBuffer_8
*@role : 将缓冲区的数据写入寄存器中
*@parm : sdram_device   设备选择
*        pbuffer         缓冲区
*        writeaddr       写入数据的寄存器地址
*        numbytetowrite  要写入多少数据
*@retu : void
****************************/
void SDRAM_WriteBuffer_8(uint32_t sdram_device, uint8_t *pbuffer, uint32_t writeaddr, uint32_t numbytetowrite)
{
    uint32_t temp_addr;

    /* select the base address according to EXMC_Bank */
    if(sdram_device == EXMC_SDRAM_DEVICE0) {
        temp_addr = SDRAM_DEVICE0_ADDR;
    } else {
        temp_addr = SDRAM_DEVICE1_ADDR;
    }

    /* while there is data to write */
    for(; numbytetowrite != 0; numbytetowrite--)
    {
        /* transfer data to the memory */
        *(uint8_t *)(temp_addr + writeaddr) = *pbuffer++;
        
        /* increment the address */
        writeaddr += 1;
    }
}

/****************************
*@func : SDRAM_ReadBuffer_8
*@role : 将数据读入缓冲区中
*@parm : sdram_device   设备选择
*        pbuffer         缓冲区
*        readaddr        读取数据的寄存器地址
*        numbytetoread   要读出多少数据
*@retu : void
****************************/
void SDRAM_ReadBuffer_8(uint32_t sdram_device, uint8_t *pbuffer, uint32_t readaddr, uint32_t numbytetoread)
{
     uint32_t temp_addr;

    /* select the base address according to EXMC_Bank */
    if(sdram_device == EXMC_SDRAM_DEVICE0) {
        temp_addr = SDRAM_DEVICE0_ADDR;
    } else {
        temp_addr = SDRAM_DEVICE1_ADDR;
    }

    /* while there is data to read */
    for(; numbytetoread != 0; numbytetoread--) {
        /* read a byte from the memory */
        *pbuffer++ = *(uint8_t *)(temp_addr + readaddr);
        
        /* increment the address */
        readaddr += 1;
    }
}