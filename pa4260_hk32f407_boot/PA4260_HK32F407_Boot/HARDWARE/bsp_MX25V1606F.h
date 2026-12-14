#ifndef __BSP_MX25V1606F_H
#define __BSP_MX25V1606F_H
#include "app.h"

#define MX25V1606F_SDAIN_PORT       GPIOB
#define MX25V1606F_SDAIN_PIN        GPIO_Pin_14
#define MX25V1606F_SDAOUT_PORT      GPIOB
#define MX25V1606F_SDAOUT_PIN       GPIO_Pin_15
#define MX25V1606F_SCL_PORT         GPIOC
#define MX25V1606F_SCL_PIN          GPIO_Pin_8

#define MX25V1606F_CS_PORT          GPIOC
#define MX25V1606F_CS_PIN           GPIO_Pin_9

#define MX25V1606F_WFLAG            1 
#define MCU_UPGRADE                 0x110000
#define MCU_UPGRADE_SIZE            0x110004

//指令表
#define FLASH_WriteEnable       0x06
#define FLASH_WriteDisable      0x04
#define FLASH_ReadStatusReg     0x05
#define FLASH_WriteStatusReg    0x01
#define FLASH_ReadData          0x03
#define FLASH_FastReadData      0x0B
#define FLASH_FastReadDual      0x3B
#define FLASH_PageProgram       0x02
#define FLASH_BlockErase        0xD8
#define FLASH_SectorErase       0x20
#define FLASH_ChipErase         0xC7
#define FLASH_PowerDown         0xB9
#define FLASH_ReleasePowerDown  0xAB
#define FLASH_DeviceID          0xAB
#define FLASH_ManufactDeviceID  0x90
#define FLASH_JedecDeviceID     0x9F
#define FLASH_Dummy_Byte        0xFF

//存放单片机的程序，小大为1M，用块擦除，扇区擦除较慢
/* Base address of the Flash sectors */
#define ADDR_FLASH_BLOCK_0     ((uint32_t)0x00000000) /* Base address of BLOCK 0 */
#define ADDR_FLASH_BLOCK_1     ((uint32_t)0x00010000) /* Base address of BLOCK 1 */
#define ADDR_FLASH_BLOCK_2     ((uint32_t)0x00020000) /* Base address of BLOCK 2 */
#define ADDR_FLASH_BLOCK_3     ((uint32_t)0x00030000) /* Base address of BLOCK 3 */
#define ADDR_FLASH_BLOCK_4     ((uint32_t)0x00040000) /* Base address of BLOCK 4 */
#define ADDR_FLASH_BLOCK_5     ((uint32_t)0x00050000) /* Base address of BLOCK 5 */
#define ADDR_FLASH_BLOCK_6     ((uint32_t)0x00060000) /* Base address of BLOCK 6 */
#define ADDR_FLASH_BLOCK_7     ((uint32_t)0x00070000) /* Base address of BLOCK 7 */
#define ADDR_FLASH_BLOCK_8     ((uint32_t)0x00080000) /* Base address of BLOCK 8 */
#define ADDR_FLASH_BLOCK_9     ((uint32_t)0x00090000) /* Base address of BLOCK 9 */
#define ADDR_FLASH_BLOCK_10    ((uint32_t)0x000A0000) /* Base address of BLOCK 10 */
#define ADDR_FLASH_BLOCK_11    ((uint32_t)0x000B0000) /* Base address of BLOCK 11 */
#define ADDR_FLASH_BLOCK_12    ((uint32_t)0x000C0000) /* Base address of BLOCK 12 */
#define ADDR_FLASH_BLOCK_13    ((uint32_t)0x000D0000) /* Base address of BLOCK 13 */
#define ADDR_FLASH_BLOCK_14    ((uint32_t)0x000E0000) /* Base address of BLOCK 14 */
#define ADDR_FLASH_BLOCK_15    ((uint32_t)0x000F0000) /* Base address of BLOCK 15 */
#define ADDR_FLASH_BLOCK_16    ((uint32_t)0x00100000) /* Base address of BLOCK 16 */
#define ADDR_FLASH_BLOCK_17    ((uint32_t)0x00110000) /* Base address of BLOCK 17 */

void Norflash_Erase_Block(uint32_t Dst_Addr);
void Norflash_Erase_Sector(uint32_t Dst_Addr);
void Norflash_Read(uint8_t *pBuffer, uint32_t ReadAddr, uint16_t NumByteToRead);
void Norflash_Write_NoCheck(uint8_t *pBuffer, uint32_t WriteAddr, uint16_t NumByteToWrite);
void Norflash_Write(uint8_t *pBuffer, uint32_t WriteAddr, uint16_t NumByteToWrite);
void SPI_delay(void);
void bsp_MX_SPIBusInit(void);
void Norflash_ReadID(uint8_t *MID, uint16_t *DID);

#endif
