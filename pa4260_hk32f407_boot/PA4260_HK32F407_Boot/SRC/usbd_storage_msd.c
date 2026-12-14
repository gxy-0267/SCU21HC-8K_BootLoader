/*******************************************************************************
* @copyright: Shenzhen Hangshun Chip Technology R&D Co., Ltd
* @filename:  usbd_storage_msd.c
* @brief:     This file provides the disk operations functions.
* @author:    AE Team
* @version:   V1.0.0/2024-07-19
*             1.Initial version
* @log:
*******************************************************************************/


/* Includes ------------------------------------------------------------------*/
#include "usbd_msc_mem.h"
#include "FAT16.h"

#define STORAGE_BLK_SIZ16   	2048
#define STORAGE_BLK_NUM16  		50*1024

extern u8 Uartboot;

/** @addtogroup HK32_USB_OTG_DEVICE_LIBRARY
  * @{
  */


/** @defgroup STORAGE
  * @brief media storage application module
  * @{
  */

/** @defgroup STORAGE_Private_TypesDefinitions
  * @{
  */
/* Private typedef -----------------------------------------------------------*/

/**
  * @}
  */


/** @defgroup STORAGE_Private_Defines
  * @{
  */
/* Private define ------------------------------------------------------------*/
#define STORAGE_LUN_NBR                  1
/**
  * @}
  */


/** @defgroup STORAGE_Private_Macros
  * @{
  */
/* Private macro -------------------------------------------------------------*/

/**
  * @}
  */


/** @defgroup STORAGE_Private_Variables
  * @{
  */
/* Private variables ---------------------------------------------------------*/
/* USB Mass storage Standard Inquiry Data */
const int8_t STORAGE_Inquirydata[] = {
    0x00,        // 直接访问设备
    0x80,        // 可移除介质
    0x02,        // 版本
    0x02,        // 响应数据格式
    36 - 5,      // 附加长度
    0x00,        // 保留
    0x00,        // 保留
    0x00,        // 保留
    'H', 'K', '3', '2', ' ', ' ', ' ', ' ', // 厂商：8字节
    'V', 'i', 'r', 't', 'u', 'a', 'l', ' ', // 产品：16字节
    'D', 'i', 's', 'k', ' ', ' ', ' ', ' ',
    '1', '.', '0', '0'                      // 版本：4字节
};

extern SD_CardInfo SDCardInfo;

__IO uint32_t count = 0;

/**
  * @}
  */

/* Private function prototypes -----------------------------------------------*/
/** @defgroup STORAGE_Private_FunctionPrototypes
  * @{
  */
int8_t STORAGE_Init(uint8_t lun);

int8_t STORAGE_GetCapacity(uint8_t lun,
                           uint32_t * block_num, uint32_t * block_size);

int8_t STORAGE_IsReady(uint8_t lun);

int8_t STORAGE_IsWriteProtected(uint8_t lun);

int8_t STORAGE_Read(uint8_t lun,
                    uint8_t * buf, uint32_t blk_addr, uint16_t blk_len);

int8_t STORAGE_Write(uint8_t lun,
                     uint8_t * buf, uint32_t blk_addr, uint16_t blk_len);

int8_t STORAGE_GetMaxLun(void);

USBD_STORAGE_cb_TypeDef USBD_MICRO_SDIO_fops =
{
    STORAGE_Init,
    STORAGE_GetCapacity,
    STORAGE_IsReady,
    STORAGE_IsWriteProtected,
    STORAGE_Read,
    STORAGE_Write,
    STORAGE_GetMaxLun,
    (int8_t *) STORAGE_Inquirydata,
};

USBD_STORAGE_cb_TypeDef *USBD_STORAGE_fops = &USBD_MICRO_SDIO_fops;

/**
  * @}
  */


/** @defgroup STORAGE_Private_Functions
  * @{
  */

/* Private functions ---------------------------------------------------------*/
/**
  * @brief  Initialize the storage medium
  * @param  lun : logical unit number
  * @retval Status
  */
int8_t STORAGE_Init(uint8_t lun)
{
//    NVIC_InitTypeDef NVIC_InitStructure;
//    NVIC_InitStructure.NVIC_IRQChannel = SDIO_IRQn;
//    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;
//    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;
//    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
//    NVIC_Init(&NVIC_InitStructure);

//    if (SD_Init() != 0)
//    {
//        return (-1);
//    }

    return (0);

}

/**
  * @brief  return medium capacity and block size
  * @param  lun : logical unit number
  * @param  block_num :  number of physical block
  * @param  block_size : size of a physical block
  * @retval Status
  */
int8_t STORAGE_GetCapacity(uint8_t lun, uint32_t * block_num,
                           uint32_t * block_size)
{

//    if (SD_GetStatus() != 0)
//    {
//        return (-1);
//    }

//    *block_size = 512; //512 SDCardInfo.CardBlockSize
//    *block_num = SDCardInfo.CardCapacity / 512;
	
	 // 设置块大小为512字节（标准U盘块大小）
    *block_size = STORAGE_BLK_SIZ16;
    
    // 1TB = 1024GB = 1024 * 1024MB = 1024 * 1024 * 1024KB = 1024 * 1024 * 1024 * 1024字节
    // 块数 = 总容量 / 块大小
    // 1TB的块数 = 1024 * 1024 * 1024 * 1024 / 512 = 2 * 1024 * 1024 * 1024 = 2147483648块
    //*block_num = 1024 * 1024 / 512;//2147483648/1024;
	*block_num = STORAGE_BLK_NUM16;//2147483648/1024/1024;
	
    return (0);
}

/**
  * @brief  check whether the medium is ready
  * @param  lun : logical unit number
  * @retval Status
  */
int8_t STORAGE_IsReady(uint8_t lun)
{
    return (0);
}

/**
  * @brief  check whether the medium is write-protected
  * @param  lun : logical unit number
  * @retval Status
  */
int8_t STORAGE_IsWriteProtected(uint8_t lun)
{
    return 0;
}

/**
  * @brief  Read data from the medium
  * @param  lun : logical unit number
  * @param  buf : Pointer to the buffer to save data
  * @param  blk_addr :  address of 1st block to be read
  * @param  blk_len : nmber of blocks to be read
  * @retval Status
  */
int8_t STORAGE_Read(uint8_t lun,
                    uint8_t * buf, uint32_t blk_addr, uint16_t blk_len)
{

	uint16_t result = USBD_FAIL;
	Uartboot = 1;//进入这里代表usb协议启动
	if(0 == lun)
	{
		//printf("%#x %d\r\n", blk_addr, blk_len);
		uint32_t n , i;
		for(n=0;n<blk_len;n++)
		{
		//.	for(i=0;i<STORAGE_BLK_SIZ;i++){
		//	buf[n*STORAGE_BLK_SIZ+i]=  mscdatakk[blk_addr+10][i];
//			if(0== FATReadLBA((blk_addr+n)*STORAGE_BLK_SIZ,buf,STORAGE_BLK_SIZ))
//			{
//			}
			FATReadLBA((blk_addr + n), (buf + n * STORAGE_BLK_SIZ), STORAGE_BLK_SIZ);
		}
		result = USBD_OK;
	}
	
	 /* USER CODE BEGIN 6 */
	//uint32_t copyNum = blk_len * (512 >> 1);	//SRAM是16位宽数据总线，1次读取2字节加快速度
 
//	for(int i = 0; i < blk_len; i++)
//	{
//		//STMFLASH_Read(0x8010000 + blk_addr * STORAGE_BLK_SIZ16, (uint16_t *)buf, STORAGE_BLK_SIZ16);
//	}

	return 0;
}

/**
  * @brief  Write data to the medium
  * @param  lun : logical unit number
  * @param  buf : Pointer to the buffer to write from
  * @param  blk_addr :  address of 1st block to be written
  * @param  blk_len : nmber of blocks to be read
  * @retval Status
  */
int8_t STORAGE_Write(uint8_t lun,
                     uint8_t * buf, uint32_t blk_addr, uint16_t blk_len)
{

	uint32_t n , i;

	for(n=0;n<blk_len;n++)
	{
		//STMFLASH_Write(APP_ADDR+(blk_addr+n)*STORAGE_BLK_SIZ,(u16 *)buf, (blk_addr+n)*STORAGE_BLK_SIZ/2);
		FATWriteLBA((blk_addr + n), (buf + n * STORAGE_BLK_SIZ), STORAGE_BLK_SIZ);
		//FATWriteLBA((blk_addr+n)*STORAGE_BLK_SIZ,buf,STORAGE_BLK_SIZ);
//		for(uint16_t i = 0; i < STORAGE_BLK_SIZ; i++)
//		{
//			printf("%#x ", buf[i]);
//			if(i % 10 == 0)
//				printf("\r\n");
//		}
//		printf("\r\n");
	}
	
	//uint32_t copyNum = blk_len * (512 >> 1);	//SRAM是16位宽数据总线，1次读取2字节加快速度
 
//	for(int i = 0; i < blk_len; i++)
//	{
//		STMFLASH_Write(0x8010000 + blk_addr * STORAGE_BLK_SIZ16, (uint16_t *)buf, STORAGE_BLK_SIZ16);
//	}

    return (0);
}

/**
  * @brief  Return number of supported logical unit
  * @param  None
  * @retval number of logical unit
  */
int8_t STORAGE_GetMaxLun(void)
{
    return (STORAGE_LUN_NBR - 1);
}

/**
  * @}
  */


/**
  * @}
  */


/**
  * @}
  */

