//#include "application.h"
#include "bsp_eeprom.h"


//#define DBG_printf                          DBG_printf

#if 1//PRODUCT_EEP_STORAGE
void eeprom_read(uint32_t Address, uint8_t *pDatas, uint32_t length)
{
  uint8_t dev_addr;
  
  if((Address >= EEPROM_SIZE)||((Address+length)>=EEPROM_SIZE))
  {
    DBG_printf(("EEPROM READ ADDRESS OUT OF RANGE!\r\n"));
    return;
  }
  
  if(length <= 0)
    return;

  dev_addr = (((Address&(1<<16))==(1<<16))<<1) | EEPROM_DEVICE_ADDR;
  I2C_readBytes(EEPROM_I2CBUS_ID, pDatas, dev_addr, (uint16_t)(Address&0xFFFF),\
            length,  EEPROM_WFLAG);
}

void eeprom_write(uint32_t Address, uint8_t *pDatas, uint32_t length)
{
  uint8_t dev_addr, first_page_bytes =0, last_page_bytes = 0;
  uint16_t pages_number = 0, i;
  uint32_t remain_wr_size = 0;

  if((Address >= EEPROM_SIZE)||((Address+length)>=EEPROM_SIZE))
  {
    DBG_printf(("EEPROM WRITE ADDRESS OUT OF RANGE!\r\n"));
    return;
  }
  
  if(length <= 0)
    return;

  first_page_bytes = EEPROM_PAGE_SIZE - (Address%EEPROM_PAGE_SIZE);
  if(length>first_page_bytes)
  {
    remain_wr_size = length - first_page_bytes;
    if(remain_wr_size >= EEPROM_PAGE_SIZE)
    {
      pages_number = remain_wr_size/EEPROM_PAGE_SIZE;
      last_page_bytes =remain_wr_size - (pages_number*EEPROM_PAGE_SIZE);
    }
    else
    {
      last_page_bytes = remain_wr_size;
    }
  }
  else
  {
    first_page_bytes = length;
  }

  dev_addr = (((Address&(1<<16))==(1<<16))<<1) | EEPROM_DEVICE_ADDR;
  I2C_writeBytes(EEPROM_I2CBUS_ID, pDatas, dev_addr, (uint16_t)(Address&0xFFFF),\
              first_page_bytes, EEPROM_WFLAG);
  I2C_EE_WaitDeviceStandbyState(EEPROM_I2CBUS_ID, dev_addr);
  Address += first_page_bytes;
  pDatas += first_page_bytes;

  if(pages_number > 0)
  {
    for(i=0; i<pages_number; i++)
    {
      dev_addr = (((Address&(1<<16))==(1<<16))<<1) | EEPROM_DEVICE_ADDR;
      I2C_writeBytes(EEPROM_I2CBUS_ID, pDatas, dev_addr, (uint16_t)(Address&0xFFFF),\
              EEPROM_PAGE_SIZE, EEPROM_WFLAG);
      I2C_EE_WaitDeviceStandbyState(EEPROM_I2CBUS_ID, dev_addr);
      Address += EEPROM_PAGE_SIZE;
      pDatas += EEPROM_PAGE_SIZE;
    }
  }

  if(last_page_bytes > 0)
  {
    dev_addr = (((Address&(1<<16))==(1<<16))<<1) | EEPROM_DEVICE_ADDR;
    I2C_writeBytes(EEPROM_I2CBUS_ID, pDatas, dev_addr, (uint16_t)(Address&0xFFFF),\
              last_page_bytes, EEPROM_WFLAG);
    I2C_EE_WaitDeviceStandbyState(EEPROM_I2CBUS_ID, dev_addr);
  }
}
#endif


//void eeprom_read(uint32_t Address, uint8_t *pDatas, uint32_t length)
//{
//	return;
//}


//void eeprom_write(uint32_t Address, uint8_t *pDatas, uint32_t length)
//{
//	event_delete(event_SaveToEEP);
//	event_add(event_SaveToEEP, 0, 1000);
//	return;
//}
