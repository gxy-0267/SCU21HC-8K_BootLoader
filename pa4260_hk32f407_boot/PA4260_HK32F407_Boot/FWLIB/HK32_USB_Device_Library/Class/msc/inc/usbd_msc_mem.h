/*******************************************************************************
* @copyright: Shenzhen Hangshun Chip Technology R&D Co., Ltd
* @filename:  usbd_msc_mem.h
* @brief:     header for the STORAGE DISK file file
* @author:    AE Team
*******************************************************************************/


/* Define to prevent recursive inclusion -------------------------------------*/

#ifndef __USBD_MEM_H
#define __USBD_MEM_H

/* Includes ------------------------------------------------------------------*/
#include "usbd_def.h"

/** @addtogroup USBD_MSC_CLASS
  * @{
  */

/** @defgroup usbd_msc_mem usbd_msc_mem
  * @{
  */

/** @defgroup USBD_MEM_Exported_Defines USBD_MEM_Exported_Defines
  * @{
  */
#define USBD_STD_INQUIRY_LENGTH     36
/**
  * @}
  */


/** @defgroup USBD_MEM_Exported_TypesDefinitions USBD_MEM_Exported_TypesDefinitions
  * @{
  */

typedef struct _USBD_STORAGE
{
    int8_t (* Init) (uint8_t lun);
    int8_t (* GetCapacity) (uint8_t lun, uint32_t *block_num, uint32_t *block_size);
    int8_t (* IsReady) (uint8_t lun);
    int8_t (* IsWriteProtected) (uint8_t lun);
    int8_t (* Read) (uint8_t lun, uint8_t *buf, uint32_t blk_addr, uint16_t blk_len);
    int8_t (* Write)(uint8_t lun, uint8_t *buf, uint32_t blk_addr, uint16_t blk_len);
    int8_t (* GetMaxLun)(void);
    int8_t *pInquiry;

} USBD_STORAGE_cb_TypeDef;
/**
  * @}
  */


/** @defgroup USBD_MEM_Exported_FunctionsPrototype USBD_MEM_Exported_FunctionsPrototype
  * @{
  */
extern USBD_STORAGE_cb_TypeDef *USBD_STORAGE_fops;
/**
  * @}
  */

#endif /*__USBD_MEM_H */
/**
  * @}
  */

/**
  * @}
  */

/************************ (C) COPYRIGHT HKMicroelectronics *****END OF FILE****/
