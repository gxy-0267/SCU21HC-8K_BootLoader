//#include "bsp_eeprom.h"
#include "bsp_flash.h"
#include "stmflash.h"
#include "p25q40h.h"

#define APP_ADDR					                0x8010000
#define MX_APP_ADDR                                 0x0000000
#define APP_BACKUP_ADDR					            0x8100000

#define EEP_STORAGE_ORIGIN                          0x00
#define EEP_STORAGE_MCU_UPGRADE						(EEP_STORAGE_ORIGIN + 0x04)				//0x04	2 byte
#define EEP_STORAGE_MCU_UPGRADE_FILESIZE	        (EEP_STORAGE_ORIGIN + 0x08)				//0x08	4 byte

#define VERIFY_MCU_UPGRADE							0xAA55
#define VERIFY_MCU_UPGRADE_FLASH					0xA5E6
#define VERIFY_MCU_UPGRADE_BACKUP					0xA7EE

void gpio_init(void)
{
//  GPIO_InitTypeDef GPIO_InitStruct;
//  
//  /****** LED *************/
//  __HAL_RCC_GPIOB_CLK_ENABLE();

//  HAL_GPIO_WritePin(GPIOB, GPIO_PIN_7|GPIO_PIN_3|GPIO_PIN_14|GPIO_PIN_5, GPIO_PIN_RESET);

//  GPIO_InitStruct.Pin = GPIO_PIN_7|GPIO_PIN_3|GPIO_PIN_14|GPIO_PIN_5;
//  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
//  GPIO_InitStruct.Pull = GPIO_PULLUP;
//  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
//  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
//  
//  /****** EEP_IIC *************/
//  __HAL_RCC_GPIOB_CLK_ENABLE();
//  
//  HAL_GPIO_WritePin(GPIOB, GPIO_PIN_8|GPIO_PIN_9, GPIO_PIN_RESET);

//  GPIO_InitStruct.Pin = GPIO_PIN_8|GPIO_PIN_9;
//  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_OD;
//  GPIO_InitStruct.Pull = GPIO_PULLUP;
//  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
//  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
}

#define	FLASH_READ_SIZE			(2048)

void mcu_upgrade_backup_process(void)
{
    uint8_t data[FLASH_READ_SIZE];
	uint32_t filesize;
    uint32_t WriteAddr = APP_ADDR, ReadAddr = MX_APP_ADDR;
	
    sFLASH_ReadBuffer((uint8_t *)&filesize, ADDR_UPGRADE_FILESIZE, 4);
    printf("filesize: %d\r\n", filesize);

	uint32_t count = (filesize%FLASH_READ_SIZE)?((filesize/FLASH_READ_SIZE)+1):(filesize/FLASH_READ_SIZE);
	
	for(uint32_t i = 0; i < count; i++)
	{
		memset(data, 0, FLASH_READ_SIZE);		
		if((filesize-i*FLASH_READ_SIZE)/FLASH_READ_SIZE != 0)
		{
			sFLASH_ReadBuffer(data, ReadAddr + i*FLASH_READ_SIZE, FLASH_READ_SIZE);
			// Decode_Bin(data, FLASH_READ_SIZE);
			BSP_FLASH_Write(WriteAddr + i*FLASH_READ_SIZE, (uint16_t *)data, FLASH_READ_SIZE/FLASH_PROGRAMBYTE);
			// printf("write flash: %#x\r\n", WriteAddr + i*FLASH_READ_SIZE);
		}
		else
		{
			uint16_t size = filesize-i*FLASH_READ_SIZE;
			sFLASH_ReadBuffer(data, ReadAddr + i*FLASH_READ_SIZE, size);
			// Decode_Bin(data, size);
			BSP_FLASH_Write(WriteAddr + i*FLASH_READ_SIZE, (uint16_t *)data, (size%FLASH_PROGRAMBYTE)?((size/FLASH_PROGRAMBYTE)+1):(size/FLASH_PROGRAMBYTE));
			// printf("write flash: %#x, size: %d\r\n", WriteAddr + i*FLASH_READ_SIZE, size);
		}
	}	
    sFLASH_EraseBulk();
}

void Web_Upgrade(void)
{
    uint8_t mcu_upgrade;
    //uint32_t mcu_upgrade_size;
    sFLASH_ReadBuffer(&mcu_upgrade, , 1);
    //Norflash_Read((uint8_t *)&mcu_upgrade_size, MCU_UPGRADE_SIZE, 4);
    if(mcu_upgrade == 1)
	{
		mcu_upgrade_backup_process();
	}
//	else
//	{
//		mcu_upgrade_backup_process_flash();
//	}
}

