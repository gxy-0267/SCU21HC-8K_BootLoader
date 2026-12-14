/*
            2MB NorFlash
            511 Sector(4k-byte)
            0x000000-0x1ffff
            此驱动仅用于模拟SPI 驱动MX25V1606F
            可用模式0,3 此驱动使用模式0
            作者：xuwj
*/

#include "bsp_MX25V1606F.h"

/*
    指令  名称          作用
    0x06  写使能        写入数据/擦除之前，必须先发送该指令
    0x05  读SR1         判定FLASH是否处于空闲状态，擦除用
    0x03  读数据        用于读取NOR Flash数据
    0x02  页写          用于写入NOR Flash，最多写256字节
    0x20  扇区擦除      扇区擦除指令，最小擦除单位（4096字节）
*/

void MySPI_W_SS(uint8_t BitValue)
{
	GPIO_WriteBit(MX25V1606F_CS_PORT, MX25V1606F_CS_PIN, BitValue);
}

void MySPI_W_SCK(uint8_t BitValue)
{
	GPIO_WriteBit(MX25V1606F_SCL_PORT, MX25V1606F_SCL_PIN, BitValue);
}

void MySPI_W_MOSI(uint8_t BitValue)
{
	GPIO_WriteBit(MX25V1606F_SDAOUT_PORT, MX25V1606F_SDAOUT_PIN, BitValue);
}

uint8_t MySPI_R_MISO(void)
{
	uint8_t PIN_STATE;
	PIN_STATE = GPIO_ReadInputDataBit(MX25V1606F_SDAIN_PORT, MX25V1606F_SDAIN_PIN);
	return PIN_STATE;
}

void bsp_MX_SPIBusInit(void)
{
    unsigned char cBusId = 0;

    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA, ENABLE);
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOB, ENABLE);
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOC, ENABLE);
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOD, ENABLE);
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOE, ENABLE);
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOF, ENABLE);
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOH, ENABLE);

    GPIO_InitTypeDef  GPIO_InitStructure;
    /* Configure SPI pins: SCL and SDAIN  and SDAOUT and CS STB*/
    GPIO_InitStructure.GPIO_Pin =  MX25V1606F_SDAIN_PIN;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_Level_4;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN;
    GPIO_InitStructure.GPIO_PuPd= GPIO_PuPd_NOPULL;
    GPIO_Init(MX25V1606F_SDAIN_PORT, &GPIO_InitStructure);

    GPIO_InitStructure.GPIO_Pin =  MX25V1606F_SDAOUT_PIN;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_Level_4;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;
    GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
    GPIO_InitStructure.GPIO_PuPd= GPIO_PuPd_UP;
    GPIO_Init(MX25V1606F_SDAOUT_PORT, &GPIO_InitStructure);
    
    GPIO_InitStructure.GPIO_Pin =   MX25V1606F_SCL_PIN;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_Level_4;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;
    GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
    GPIO_InitStructure.GPIO_PuPd= GPIO_PuPd_UP;
    GPIO_Init(MX25V1606F_SCL_PORT, &GPIO_InitStructure);

    GPIO_InitStructure.GPIO_Pin =   MX25V1606F_CS_PIN;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_Level_4;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;
    GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
    GPIO_InitStructure.GPIO_PuPd= GPIO_PuPd_UP;
    GPIO_Init(MX25V1606F_CS_PORT, &GPIO_InitStructure);

    MySPI_W_SS(1);//上电初始化 默认不选中从机
	MySPI_W_SCK(0);// 默认选择模式0
}

void MySPI_Start(void)
{
	MySPI_W_SS(0);
}

void MySPI_Stop(void)
{
	MySPI_W_SS(1);
}


void SPI_delay(void)
{
    u8 i = 100; //这里可以优化速度
    while (i)
    {
        i--;
    }
}

uint8_t MySPI_SwapByte(uint8_t ByteSend)
{
	uint8_t ByteReceive = 0x00;
	uint8_t i ;
	for(i = 0; i < 8; i++)
	{
		MySPI_W_MOSI(ByteSend & (0x80>>i));//通过掩码进行数据交换
		MySPI_W_SCK(1);
		if(MySPI_R_MISO() == 1)
        {
            ByteReceive |= (0x80 >> i);
        }
		MySPI_W_SCK(0);
	}
	return ByteReceive;
}

//读取SPI_FLASH的状态寄存器
//BIT7  6   5   4   3   2   1   0
//SPR   RV  TB BP2 BP1 BP0 WEL BUSY
//SPR:默认0,状态寄存器保护位,配合WP使用
//TB,BP2,BP1,BP0:FLASH区域写保护设置
//WEL:写使能锁定
//BUSY:忙标记位(1,忙;0,空闲)
//默认:0x00
uint8_t Norflash_ReadSR(void)
{
    uint8_t byte = 0;
    byte = MySPI_SwapByte(FLASH_ReadStatusReg);
    return byte;
}

//SPI_FLASH写使能
//将WEL置位
void Norflash_Write_Enable(void)
{
    MySPI_Start();
	MySPI_SwapByte(FLASH_WriteEnable);
	MySPI_Stop();
}

//SPI_FLASH写禁止
//将WEL清零
void Norflash_Write_Disable(void)
{
    MySPI_Start();
    MySPI_SwapByte(FLASH_WriteDisable);
    MySPI_Stop();
}

//读取芯片ID 
//MID 厂商ID
//DID 设备ID
void Norflash_ReadID(uint8_t *MID, uint16_t *DID)
{
	MySPI_Start();
	MySPI_SwapByte(FLASH_JedecDeviceID);
	*MID = MySPI_SwapByte(FLASH_Dummy_Byte);
	*DID = MySPI_SwapByte(FLASH_Dummy_Byte);		
	*DID <<= 8;
	*DID |= MySPI_SwapByte(FLASH_Dummy_Byte);
	MySPI_Stop();
}

//等待空闲 待优化超时等待
void Norflash_Wait_Busy(void)
{
    uint32_t Timeout;
	MySPI_Start();
	MySPI_SwapByte(FLASH_ReadStatusReg);//BUSY寄存器为1代表在忙 0跳出循环
	Timeout = 1000000;
	while((MySPI_SwapByte(FLASH_Dummy_Byte) & 0x01) == 0x01)
	{
		Timeout--;
		if(Timeout == 0)
		{
			break;
		}
	}
	MySPI_Stop();
}

//擦除整个芯片
//整片擦除时间:
//等待时间超长...
void Norflash_Erase_Chip(void)
{
    Norflash_Write_Enable();                    //SET WEL
    Norflash_Wait_Busy();
    MySPI_Start();                              //使能器件
    MySPI_SwapByte(FLASH_ChipErase);            //发送片擦除命令
    MySPI_Stop();                               //取消片选
    Norflash_Wait_Busy();   				    //等待芯片擦除结束
}

//擦除一个扇区
//Dst_Addr:扇区地址 0~511
//擦除一个扇区的时间:？150ms
void Norflash_Erase_Sector(uint32_t Dst_Addr)
{
//    Dst_Addr *= 4096;
    Norflash_Write_Enable();                        //SET WEL
    Norflash_Wait_Busy();
    MySPI_Start();                                  //使能器件
    MySPI_SwapByte(FLASH_SectorErase);              //发送扇区擦除指令
    MySPI_SwapByte((uint8_t)((Dst_Addr) >> 16));    //发送24bit地址
    MySPI_SwapByte((uint8_t)((Dst_Addr) >> 8));
    MySPI_SwapByte((uint8_t)((Dst_Addr)));
    MySPI_Stop();                                   //取消片选
    Norflash_Wait_Busy();   				        //等待擦除完成
}

//擦除一个Block
//Dst_Addr:块地址 0~31
//擦除一个扇区的时间:？150ms
void Norflash_Erase_Block(uint32_t Dst_Addr)
{
    Dst_Addr *= 65536;
    Norflash_Write_Enable();                        //SET WEL
    Norflash_Wait_Busy();
    MySPI_Start();                                  //使能器件
    MySPI_SwapByte(FLASH_SectorErase);              //发送扇区擦除指令
    MySPI_SwapByte((uint8_t)((Dst_Addr) >> 16));    //发送24bit地址
    MySPI_SwapByte((uint8_t)((Dst_Addr) >> 8));
    MySPI_SwapByte((uint8_t)((Dst_Addr)));
    MySPI_Stop();                                   //取消片选
    Norflash_Wait_Busy();   				        //等待擦除完成
}

//读取SPI FLASH
//在指定地址开始读取指定长度的数据
//pBuffer:数据存储区
//ReadAddr:开始读取的地址(24bit)
//NumByteToRead:要读取的字节数(最大65535)
void Norflash_Read(uint8_t *pBuffer, uint32_t ReadAddr, uint16_t NumByteToRead)
{
    uint16_t i;
    MySPI_Start();                                                              //使能器件
    MySPI_SwapByte(FLASH_ReadData);                                             //发送读取命令 
    MySPI_SwapByte((uint8_t)((ReadAddr) >> 16));//发送24bit地址
    MySPI_SwapByte((uint8_t)((ReadAddr) >> 8));
    MySPI_SwapByte((uint8_t)((ReadAddr)));

    for (i = 0; i < NumByteToRead; i++)
    {
        pBuffer[i] = MySPI_SwapByte(FLASH_Dummy_Byte); //循环读数
    }

    MySPI_Stop();                          //取消片选
}

//SPI在一页(0~65535)内写入少于256个字节的数据
//在指定地址开始写入最大256字节的数据
//pBuffer:数据存储区
//WriteAddr:开始写入的地址(24bit)
//NumByteToWrite:要写入的字节数(最大256),该数不应该超过该页的剩余字节数!!!
void Norflash_Write_Page(uint8_t *pBuffer, uint32_t WriteAddr, uint16_t NumByteToWrite)
{
    uint16_t i;
    Norflash_Write_Enable();                    //SET WEL
    MySPI_Start();                              //使能器件             
    MySPI_SwapByte(FLASH_PageProgram); //发送读取命令
    MySPI_SwapByte((uint8_t)((WriteAddr) >> 16));//发送24bit地址
    MySPI_SwapByte((uint8_t)((WriteAddr) >> 8));
    MySPI_SwapByte((uint8_t)((WriteAddr)));

    for (i = 0; i < NumByteToWrite; i++)
        MySPI_SwapByte(pBuffer[i]);                 //循环写数

    MySPI_Stop();                                   //取消片选
    Norflash_Wait_Busy();					        //等待写入结束
}

//无检验写SPI FLASH
//必须确保所写的地址范围内的数据全部为0XFF,否则在非0XFF处写入的数据将失败!
//具有自动换页功能
//在指定地址开始写入指定长度的数据,但是要确保地址不越界!
//pBuffer:数据存储区
//WriteAddr:开始写入的地址(24bit)
//NumByteToWrite:要写入的字节数(最大65535)
//CHECK OK
void Norflash_Write_NoCheck(uint8_t *pBuffer, uint32_t WriteAddr, uint16_t NumByteToWrite)
{
    uint16_t pageremain;
    pageremain = 256 - WriteAddr % 256; //单页剩余的字节数

    if (NumByteToWrite <= pageremain)pageremain = NumByteToWrite; //不大于256个字节

    while (1)
    {
        Norflash_Write_Page(pBuffer, WriteAddr, pageremain);

        if (NumByteToWrite == pageremain)break; //写入结束了
        else //NumByteToWrite>pageremain
        {
            pBuffer += pageremain;
            WriteAddr += pageremain;

            NumByteToWrite -= pageremain;			 //减去已经写入了的字节数

            if (NumByteToWrite > 256)
                pageremain = 256;                //一次可以写入256个字节
            else 
                pageremain = NumByteToWrite; 	 //不够256个字节了
        }
    };
}

//写SPI FLASH
//在指定地址开始写入指定长度的数据
//该函数带擦除操作!
//pBuffer:数据存储区
//WriteAddr:开始写入的地址(24bit)
//NumByteToWrite:要写入的字节数(最大65535)
void Norflash_Write(uint8_t *pBuffer, uint32_t WriteAddr, uint16_t NumByteToWrite)
{
    uint32_t secpos;
    uint32_t blopos;
    uint16_t secoff;
    uint16_t secremain;
    uint16_t i;

    secpos = WriteAddr / 4096; //扇区地址 0~511 for mx25v1505f
    blopos = secpos / 16;
    secoff = WriteAddr % 4096; //在扇区内的偏移
    secremain = 4096 - secoff; //扇区剩余空间大小

    if (NumByteToWrite <= secremain)
        secremain = NumByteToWrite; //不大于4096个字节

    while (1)
    {   //块擦除  GUI升级，不用在此擦除，直接擦除所有块
//        if(WriteAddr == ADDR_FLASH_BLOCK_0 || WriteAddr == ADDR_FLASH_BLOCK_1 || WriteAddr == ADDR_FLASH_BLOCK_2
//        || WriteAddr == ADDR_FLASH_BLOCK_3 || WriteAddr == ADDR_FLASH_BLOCK_4 || WriteAddr == ADDR_FLASH_BLOCK_5
//        || WriteAddr == ADDR_FLASH_BLOCK_6 || WriteAddr == ADDR_FLASH_BLOCK_7 || WriteAddr == ADDR_FLASH_BLOCK_8
//        || WriteAddr == ADDR_FLASH_BLOCK_9 || WriteAddr == ADDR_FLASH_BLOCK_10)
//        {
//            Norflash_Erase_Block(blopos);
//        }
        
        Norflash_Write_NoCheck(pBuffer, WriteAddr, secremain); 

        if (NumByteToWrite == secremain)
            break; //写入结束了
        else//写入未结束
        {
            secpos++;//扇区地址增1
            secoff = 0; //偏移位置为0

            pBuffer += secremain; //指针偏移
            WriteAddr += secremain; //写地址偏移
            NumByteToWrite -= secremain;				//字节数递减

            if (NumByteToWrite > 4096)
                secremain = 4096;	                //下一个扇区还是写不完
            else 
                secremain = NumByteToWrite;			//下一个扇区可以写完了
        }
    }
}
