#include "stmflash.h"


//////////////////////////////////////////////////////////////////////////////////	 
//本程序只供学习使用，未经作者许可，不得用于其它任何用途
//ALIENTEK战舰STM32开发板
//STM32 FLASH 驱动代码
//正点原子@ALIENTEK
//技术论坛:www.openedv.com
//修改日期:2012/9/13
//版本：V1.0
//版权所有，盗版必究。
//Copyright(C) 广州市星翼电子科技有限公司 2009-2019
//All rights reserved									  
//////////////////////////////////////////////////////////////////////////////////
 
//读取指定地址的半字(16位数据)
//faddr:读地址(此地址必须为2的倍数!!)
//返回值:对应数据.
u16 STMFLASH_ReadHalfWord(u32 faddr)
{
	return *(u16*)faddr; 
}
#if STM32_FLASH_WREN	//如果使能了写
//不检查的写入
//WriteAddr:起始地址
//pBuffer:数据指针
//NumToWrite:半字(16位)数
//注意：由于HK的半字写入是不支持的，所以在此强行半字合一
void STMFLASH_Write_NoCheck(u32 WriteAddr,u16 *pBuffer,u16 NumToWrite)   
{ 			 		 
	u16 i;
    u32 data = 0;
	FLASH_Status status;
	for(i=0;i<NumToWrite;i++)
	{
        if((i+1) == NumToWrite)
            data = (u32)pBuffer[i] | 0xFF << 16;
        else
            data = (u32)pBuffer[i+1] << 16 | (u32)pBuffer[i];
		status = FLASH_ProgramWord(WriteAddr,data);
	    WriteAddr+=4;//地址增加2.
        i++;
        //printf("WriteAddr: %#x\r\n", WriteAddr);
	} 
	if(status != FLASH_COMPLETE)
        DBG_printf(("Write Error %d\r\n", status));
} 
//从指定地址开始写入指定长度的数据
//WriteAddr:起始地址(此地址必须为2的倍数!!)
//pBuffer:数据指针
//NumToWrite:半字(16位)数(就是要写入的16位数据的个数.)
#if STM32_FLASH_SIZE<256
#define STM_SECTOR_SIZE 1024 //字节
#else 
#define STM_SECTOR_SIZE	  2048
#endif		 
u16 STMFLASH_BUF[STM_SECTOR_SIZE/2];//最多是2K字节

extern uint32_t flash_flag;

void STMFLASH_Write(u32 WriteAddr,u16 *pBuffer,u16 NumToWrite)	
{

	u32 secpos;	   //扇区地址
	u16 secoff;	   //扇区内偏移地址(16位字计算)
	u16 secremain; //扇区内剩余地址(16位字计算)
 	u16 i;    
	u32 offaddr;   //去掉0X08000000后的地址

	FLASH_Unlock();				                //解锁
    
    FLASH_ClearFlag(FLASH_FLAG_EOP | FLASH_FLAG_OPERR | FLASH_FLAG_WRPERR |
                    FLASH_FLAG_PGAERR | FLASH_FLAG_PGPERR | FLASH_FLAG_PGSERR);
    
    FLASH_DataCacheCmd(DISABLE);//FLASH擦除期间,必须禁止数据缓存
                        
	offaddr=WriteAddr-STM32_FLASH_BASE;		    //实际偏移地址.
	secpos=offaddr/STM_SECTOR_SIZE;			    //扇区地址  0~127 for STM32F103RBT6
	secoff=(offaddr%STM_SECTOR_SIZE)/2;		    //在扇区内的偏移(2个字节为基本单位.)
	secremain=STM_SECTOR_SIZE/2-secoff;		    //扇区剩余空间大小
	if(NumToWrite<=secremain)secremain=NumToWrite;//不大于该扇区范围
	while(1) 
	{	
#if 0
		STMFLASH_Read(secpos*STM_SECTOR_SIZE+STM32_FLASH_BASE,STMFLASH_BUF,STM_SECTOR_SIZE/2);//读出整个扇区的内容
		for(i=0;i<secremain;i++)//校验数据
		{
			if(STMFLASH_BUF[secoff+i]!=0XFFFF)break;//需要擦除
		}
        if(i<secremain)//需要擦除
		{
#else
        u8 need_erase=0;
        switch(WriteAddr){
        case ADDR_FLASH_SECTOR_0:
            if(WriteAddr>=APP_ADDR)
            {
                need_erase=1;
            }
            break;
        case ADDR_FLASH_SECTOR_1:
            if(WriteAddr>=APP_ADDR)
            {
                need_erase=1;
            }
            break;
        case ADDR_FLASH_SECTOR_2:
            if(WriteAddr>=APP_ADDR)
            {
                need_erase=1;
            }
            break;
        case ADDR_FLASH_SECTOR_3:
            if(WriteAddr>=APP_ADDR)
            {
                need_erase=1;
            }
            break;
        case ADDR_FLASH_SECTOR_4:
            if(WriteAddr>=APP_ADDR)
            {
                need_erase=1;
            }
            break;
        case ADDR_FLASH_SECTOR_5:
            if(WriteAddr>=APP_ADDR)                   
            {
                need_erase=1;
            }
            break;
        case ADDR_FLASH_SECTOR_6:
            if(WriteAddr>=APP_ADDR)
            {
                need_erase=1;
            }
            break;
        case ADDR_FLASH_SECTOR_7:
            if(WriteAddr>=APP_ADDR)
            {
                need_erase=1;
            }
            break;
        case ADDR_FLASH_SECTOR_8:
            if(WriteAddr>=APP_ADDR)
            {
                need_erase=1;
            }
            break;
        case ADDR_FLASH_SECTOR_9:
            if(WriteAddr>=APP_ADDR)
            {
                need_erase=1;
            }
            break;
        case ADDR_FLASH_SECTOR_10:
            if(WriteAddr>=APP_ADDR)
            {
                need_erase=1;
            }
            break;
        case ADDR_FLASH_SECTOR_11:
            if(WriteAddr>=APP_ADDR)
            {
                need_erase=1;
            }
            break;
        }
		if(need_erase)
        {
#endif
	        FLASH_Status status = FLASH_EraseSector(bsp_GetSector_HKF407(secpos*STM_SECTOR_SIZE+STM32_FLASH_BASE));
            if(status != FLASH_COMPLETE)
                DBG_printf(("Write Error %d\r\n", status));
	        FLASH_WaitForLastOperation();
	        //.	FLASH_ErasePage(secpos*STM_SECTOR_SIZE+STM32_FLASH_BASE);//擦除这个扇区
			for(i=0;i<secremain;i++)//复制
			{
				STMFLASH_BUF[i+secoff]=pBuffer[i];	  
			}
			STMFLASH_Write_NoCheck(secpos*STM_SECTOR_SIZE+STM32_FLASH_BASE,STMFLASH_BUF,STM_SECTOR_SIZE/2);//写入整个扇区
            u32 arg = secpos*STM_SECTOR_SIZE+STM32_FLASH_BASE;
            //printf("\r\nflashtemp_addr : %#x %#x\r\n", arg, secpos*STM_SECTOR_SIZE+STM32_FLASH_BASE);
		}
        else 
        {
            STMFLASH_Write_NoCheck(WriteAddr,pBuffer,secremain);//写已经擦除了的,直接写入扇区剩余区间.
            //printf("\r\nflashtemp_addr : %#x %d\r\n", WriteAddr, secremain);
        }
		if(NumToWrite==secremain)break;//写入结束了
		else//写入未结束
		{
			secpos++;				//扇区地址增1
			secoff=0;				//偏移位置为0
		   	pBuffer+=secremain;  	//指针偏移
			WriteAddr+=secremain;	//写地址偏移
		   	NumToWrite-=secremain;	//字节(16位)数递减
			if(NumToWrite>(STM_SECTOR_SIZE/2))secremain=STM_SECTOR_SIZE/2;//下一个扇区还是写不完
			else secremain=NumToWrite;//下一个扇区可以写完了
		}	 
	};	
    FLASH_DataCacheCmd(ENABLE);	//FLASH擦除结束,开启数据缓存
	FLASH_Lock();//上锁
}
#endif

//从指定地址开始读出指定长度的数据
//ReadAddr:起始地址
//pBuffer:数据指针
//NumToWrite:半字(16位)数
void STMFLASH_Read(u32 ReadAddr,u16 *pBuffer,u16 NumToRead)   	
{
//    uint32_t addr = 0x08016000 + 400*1024;
    u16 i;
    
//    if(ReadAddr >= addr)
//    {
//        for(i=0;i<NumToRead;i++)
//        {
//            pBuffer[i]=0x0000;
//        }
//        
//        return;
//    }
    
	for(i=0;i<NumToRead;i++)
	{
		pBuffer[i]=STMFLASH_ReadHalfWord(ReadAddr);//读取2个字节.
		ReadAddr+=2;//偏移2个字节.
	}
}

//////////////////////////////////////////////////////////////////////////////////////////////////////
//WriteAddr:起始地址
//WriteData:要写入的数据
void Test_Write(u32 WriteAddr,u16 WriteData)   	
{
	STMFLASH_Write(WriteAddr,&WriteData,1);//写入一个字
}



uint32_t bsp_GetSector_HKF407(uint32_t Address)
{
    uint32_t sector = 0;

    if((Address<ADDR_FLASH_SECTOR_1)&&(Address >= ADDR_FLASH_SECTOR_0))
    {
        sector = FLASH_Sector_0;
    }
    else if((Address < ADDR_FLASH_SECTOR_2) && (Address >= ADDR_FLASH_SECTOR_1))
    {
        sector = FLASH_Sector_1;
    }
    else if((Address < ADDR_FLASH_SECTOR_3) && (Address >= ADDR_FLASH_SECTOR_2))
    {
        sector = FLASH_Sector_2;
    }
    else if((Address < ADDR_FLASH_SECTOR_4) && (Address >= ADDR_FLASH_SECTOR_3))
    {
        sector = FLASH_Sector_3;
    }
    else if((Address < ADDR_FLASH_SECTOR_5) && (Address >= ADDR_FLASH_SECTOR_4))
    {
        sector = FLASH_Sector_4;
    }
    else if((Address < ADDR_FLASH_SECTOR_6) && (Address >= ADDR_FLASH_SECTOR_5))
    {
        sector = FLASH_Sector_5;
    }
    else if((Address < ADDR_FLASH_SECTOR_7) && (Address >= ADDR_FLASH_SECTOR_6))
    {
        sector = FLASH_Sector_6;
    }
    else if((Address < ADDR_FLASH_SECTOR_8) && (Address >= ADDR_FLASH_SECTOR_7))
    {
        sector = FLASH_Sector_7;
    }
    else if((Address < ADDR_FLASH_SECTOR_9) && (Address >= ADDR_FLASH_SECTOR_8))
    {
        sector = FLASH_Sector_8;
    }
    else if((Address < ADDR_FLASH_SECTOR_10) && (Address >= ADDR_FLASH_SECTOR_9))
    {
        sector = FLASH_Sector_9;
    }
    else if((Address < ADDR_FLASH_SECTOR_11) && (Address >= ADDR_FLASH_SECTOR_10))
    {
        sector = FLASH_Sector_10;
    }
    else/*(Address < FLASH_END_ADDR) && (Address >= ADDR_FLASH_SECTOR_11))*/
    {
        sector = FLASH_Sector_11;
    }
    return sector;
}



