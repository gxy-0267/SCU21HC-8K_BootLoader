#ifndef __BSP_EEPROM_H
#define  __BSP_EEPROM_H
#include "App.h"

#define EEPROM_I2CBUS_ID                      eI2CBus_EEP     //eI2CBUS_ID
#define EEPROM_24C1024_ADDRESS                0xA0            //i2c device addr


#ifdef EEPROM_24C02_ADDRESS
#define EEPROM_DEVICE_ADDR                  EEPROM_24C02_ADDRESS
#define EEPROM_SIZE                         256
#define EEPROM_PAGE_SIZE                    8
#define EEPROM_WFLAG                        0    
#endif

#ifdef EEPROM_24C32_ADDRESS
#define EEPROM_DEVICE_ADDR                  EEPROM_24C32_ADDRESS
#define EEPROM_SIZE                         4096
#define EEPROM_PAGE_SIZE                    32
#define EEPROM_WFLAG                        1    
#endif

#ifdef EEPROM_24C256_ADDRESS
#define EEPROM_DEVICE_ADDR                  EEPROM_24C256_ADDRESS
#define EEPROM_SIZE                         32768
#define EEPROM_PAGE_SIZE                    64
#define EEPROM_WFLAG                        1    
#endif

#ifdef EEPROM_24C1024_ADDRESS
#define EEPROM_DEVICE_ADDR                  EEPROM_24C1024_ADDRESS
#define EEPROM_SIZE                         131072
#define EEPROM_PAGE_SIZE                    256
#define EEPROM_WFLAG                        1    
#endif


void eeprom_read(uint32_t Address, uint8_t *pDatas, uint32_t length);
void eeprom_write(uint32_t Address, uint8_t *pDatas, uint32_t length);

  
#endif
