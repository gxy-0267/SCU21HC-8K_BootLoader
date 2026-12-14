#include "bsp_flash.h"

uint32_t GetSector(uint32_t Address);
  
static void FLASH_Write_NoCheck(uint32_t WriteAddr,uint16_t *pBuffer,uint16_t NumToWrite)
{             
    uint16_t i;
    for(i=0;i<NumToWrite;i++)
    {
        FLASH_ProgramHalfWord(WriteAddr,pBuffer[i]);
        WriteAddr+=FLASH_PROGRAMBYTE;
    }  
}

//FLASH_Status FLASH_EraseSector_noCheck(uint32_t FLASH_Sector, uint8_t VoltageRange)
//{
//  uint32_t tmp_psize = 0x0;
//  FLASH_Status status = FLASH_COMPLETE;

//  /* Check the parameters */
//  //assert_param(IS_FLASH_SECTOR(FLASH_Sector));
//  assert_param(IS_VOLTAGERANGE(VoltageRange));
//  
//  if(VoltageRange == VoltageRange_1)
//  {
//     tmp_psize = FLASH_PSIZE_BYTE;
//  }
//  else if(VoltageRange == VoltageRange_2)
//  {
//    tmp_psize = FLASH_PSIZE_HALF_WORD;
//  }
//  else if(VoltageRange == VoltageRange_3)
//  {
//    tmp_psize = FLASH_PSIZE_WORD;
//  }
//  else
//  {
//    tmp_psize = FLASH_PSIZE_DOUBLE_WORD;
//  }
//  /* Wait for last operation to be completed */
//  status = FLASH_WaitForLastOperation();

//  if(status == FLASH_COMPLETE)
//  { 
//    /* if the previous operation is completed, proceed to erase the sector */
//    FLASH->CR &= CR_PSIZE_MASK;
//    FLASH->CR |= tmp_psize;
//    FLASH->CR &= SECTOR_MASK;
//    FLASH->CR |= FLASH_CR_SER | FLASH_Sector;
//    FLASH->CR |= FLASH_CR_STRT;
//    
//    /* Wait for last operation to be completed */
//    status = FLASH_WaitForLastOperation();

//    /* if the erase operation is completed, disable the SER Bit */
//    FLASH->CR &= (~FLASH_CR_SER);
//    FLASH->CR &= SECTOR_MASK; 
//  }
//  /* Return the Erase Status */
//  return status;
//}
    
void BSP_FLASH_Write(uint32_t WriteAddr,uint16_t *pBuffer,uint16_t NumToWrite)    //该函数暂未完善
{
    FLASH_Unlock();

    if(WriteAddr==ADDR_FLASH_SECTOR_4||WriteAddr==ADDR_FLASH_SECTOR_5||WriteAddr==ADDR_FLASH_SECTOR_6||WriteAddr==ADDR_FLASH_SECTOR_7||\
    WriteAddr==ADDR_FLASH_SECTOR_8||WriteAddr==ADDR_FLASH_SECTOR_9||WriteAddr==ADDR_FLASH_SECTOR_10||WriteAddr==ADDR_FLASH_SECTOR_11||\
    WriteAddr==ADDR_FLASH_SECTOR_0||WriteAddr==ADDR_FLASH_SECTOR_1||WriteAddr==ADDR_FLASH_SECTOR_2||WriteAddr==ADDR_FLASH_SECTOR_3)
    {
        FLASH_ClearFlag(FLASH_FLAG_EOP | FLASH_FLAG_OPERR | FLASH_FLAG_WRPERR | 
                            FLASH_FLAG_PGAERR | FLASH_FLAG_PGPERR|FLASH_FLAG_PGSERR);
        FLASH_EraseSector(GetSector(WriteAddr));
    }
    //else
    {
    //    FLASH_ClearFlag(FLASH_FLAG_EOP | FLASH_FLAG_OPERR | FLASH_FLAG_WRPERR | 
    //                        FLASH_FLAG_PGAERR | FLASH_FLAG_PGPERR|FLASH_FLAG_PGSERR);
    //	FLASH_EraseSector_noCheck(GetSector(WriteAddr), VoltageRange_3);
    }
      
	FLASH_WaitForLastOperation();
    STMFLASH_Write_NoCheck(WriteAddr,pBuffer,NumToWrite); 
    FLASH_Lock();
}

void BSP_FLASH_Read(uint32_t ReadAddr,uint16_t *pBuffer,uint16_t NumToRead)     
{
    uint16_t i;

    for(i=0;i<NumToRead;i++)
    {
        pBuffer[i] = *(uint16_t*)ReadAddr; 
        ReadAddr += FLASH_PROGRAMBYTE;  
    }
}

uint32_t GetSector(uint32_t Address)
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
  else if((Address < ADDR_FLASH_SECTOR_12) && (Address >= ADDR_FLASH_SECTOR_11))
  {
    sector = FLASH_Sector_11;
  }
  else if((Address < ADDR_FLASH_SECTOR_13) && (Address >= ADDR_FLASH_SECTOR_12))
  {
    sector = FLASH_Sector_12;
  }
  else if((Address < ADDR_FLASH_SECTOR_14) && (Address >= ADDR_FLASH_SECTOR_13))
  {
    sector = FLASH_Sector_13;
  }
  else if((Address < ADDR_FLASH_SECTOR_15) && (Address >= ADDR_FLASH_SECTOR_14))
  {
    sector = FLASH_Sector_14;
  }
  else if((Address < ADDR_FLASH_SECTOR_16) && (Address >= ADDR_FLASH_SECTOR_15))
  {
    sector = FLASH_Sector_15;
  }
  else if((Address < ADDR_FLASH_SECTOR_17) && (Address >= ADDR_FLASH_SECTOR_16))
  {
    sector = FLASH_Sector_16;
  }
  else if((Address < ADDR_FLASH_SECTOR_18) && (Address >= ADDR_FLASH_SECTOR_17))
  {
    sector = FLASH_Sector_17;
  }
  else if((Address < ADDR_FLASH_SECTOR_19) && (Address >= ADDR_FLASH_SECTOR_18))
  {
    sector = FLASH_Sector_18;
  }
  else if((Address < ADDR_FLASH_SECTOR_20) && (Address >= ADDR_FLASH_SECTOR_19))
  {
    sector = FLASH_Sector_19;
  }
  else if((Address < ADDR_FLASH_SECTOR_21) && (Address >= ADDR_FLASH_SECTOR_20))
  {
    sector = FLASH_Sector_20;
  }
  else if((Address < ADDR_FLASH_SECTOR_22) && (Address >= ADDR_FLASH_SECTOR_21))
  {
    sector = FLASH_Sector_21;
  }
  else if((Address < ADDR_FLASH_SECTOR_23) && (Address >= ADDR_FLASH_SECTOR_22))
  {
    sector = FLASH_Sector_22;
  }
  else if((Address < ADDR_FLASH_SECTOR_24) && (Address >= ADDR_FLASH_SECTOR_23))
  {
    sector = FLASH_Sector_23;
  }
  else
  {
	sector = FLASH_Sector_24;
  }
  return sector;
}
