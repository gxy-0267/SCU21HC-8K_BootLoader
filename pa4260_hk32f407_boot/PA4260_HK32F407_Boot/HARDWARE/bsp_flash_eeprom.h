/*
 * bsp_flash_eeprom.h
 *
 *  Created on: 2022年05月13日
 *      Author: linfeng
 */
#ifndef   _BSP_FLASH_EEPROM_H_
#define   _BSP_FLASH_EEPROM_H_

#include  "App.h"

#define EEP_START_ADDRESS   EEP_INTNAL_FLASH // EEPROM emulation start address: after 255KByte of used Flash memory
#ifdef    EEP_BACKUP_INTNAL_FLASH
#define EEP_BACKUP_START_ADDRESS   EEP_BACKUP_INTNAL_FLASH // EEPROM emulation start address: after 255KByte of used Flash memory
#endif

FLASH_Status bsp_EnableEEPROMWriting(u32* write_addr); // Unlock and keep PER cleared
void bsp_EnableBackupEEPROMWriting(u32 *write_addr);
void bsp_DisableEEPROMWriting(u32* write_addr); // Lock

uint32_t bsp_GetSector_HKF407_Size(uint32_t Sector);
uint32_t bsp_GetSector_HKF407(uint32_t Address);

#define FLASH_USER_START_ADDR   ADDR_FLASH_SECTOR_4   /* Start address of user Flash area */
#define FLASH_USER_END_ADDR     ADDR_FLASH_SECTOR_11  /* End address of user Flash area */

/* Base address of the Flash sectors */
#define ADDR_FLASH_SECTOR_0     ((uint32_t)0x08000000) /* Base address of Sector 0, 16 Kbytes   */
#define ADDR_FLASH_SECTOR_1     ((uint32_t)0x08004000) /* Base address of Sector 1, 16 Kbytes   */
#define ADDR_FLASH_SECTOR_2     ((uint32_t)0x08008000) /* Base address of Sector 2, 16 Kbytes   */
#define ADDR_FLASH_SECTOR_3     ((uint32_t)0x0800C000) /* Base address of Sector 3, 16 Kbytes   */
#define ADDR_FLASH_SECTOR_4     ((uint32_t)0x08010000) /* Base address of Sector 4, 64 Kbytes   */
#define ADDR_FLASH_SECTOR_5     ((uint32_t)0x08020000) /* Base address of Sector 5, 128 Kbytes  */
#define ADDR_FLASH_SECTOR_6     ((uint32_t)0x08040000) /* Base address of Sector 6, 128 Kbytes  */
#define ADDR_FLASH_SECTOR_7     ((uint32_t)0x08060000) /* Base address of Sector 7, 128 Kbytes  */
#define ADDR_FLASH_SECTOR_8     ((uint32_t)0x08080000) /* Base address of Sector 8, 128 Kbytes  */
#define ADDR_FLASH_SECTOR_9     ((uint32_t)0x080A0000) /* Base address of Sector 9, 128 Kbytes  */
#define ADDR_FLASH_SECTOR_10    ((uint32_t)0x080C0000) /* Base address of Sector 10, 128 Kbytes */
#define ADDR_FLASH_SECTOR_11    ((uint32_t)0x080E0000) /* Base address of Sector 11, 128 Kbytes */

#define DATA_32                 ((uint32_t)0x12345678)


#if  PRODUCT_EEPROM ==EEP_INTNAL_FLASH
void bsp_eeprom_readBytes( u32 _usAddress,u8 *_pReadBuf,u32 _usSize);
void bsp_eeprom_writeBytes( u32 _usAddress,u8 *_pWriteBuf, u32  _usSize);
void bsp_eeprom_readBytes_to_previous( u32 _usAddress,u8 *_pReadBuf,u32 _usSize);
#endif

#endif /* PRODUCTOEMODM_RD_MP44_88_BSP_BSP_FLASH_EEPROM_H_ */
