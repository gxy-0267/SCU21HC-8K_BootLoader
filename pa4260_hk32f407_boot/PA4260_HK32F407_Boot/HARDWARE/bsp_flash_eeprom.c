#include "bsp_flash_eeprom.h"
#define  DEBUG_EEP_FLASH  0
/*
 * Must call this first to enable writing
 */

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

uint32_t bsp_GetSector_HKF407_Size(uint32_t Sector)
{
switch(Sector)
{
    case FLASH_Sector_0:
    case FLASH_Sector_1:
    case FLASH_Sector_2:
    case FLASH_Sector_3:
        return 1024*16;
    case FLASH_Sector_4:
        return 1024*64;
    case FLASH_Sector_5:
    case FLASH_Sector_6:
    case FLASH_Sector_7:
    case FLASH_Sector_8:
    case FLASH_Sector_9:
    case FLASH_Sector_10:
    case FLASH_Sector_11:
        return 1024*128;
    default:
        return 0;
    }
}
