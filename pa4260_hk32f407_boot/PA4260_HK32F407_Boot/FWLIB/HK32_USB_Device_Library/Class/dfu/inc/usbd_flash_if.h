/*******************************************************************************
* @copyright: Shenzhen Hangshun Chip Technology R&D Co., Ltd
* @filename:  usbd_flash_if.h
* @brief:     Header for usbd_flash_if.c file.
* @author:    AE Team
*******************************************************************************/


/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __FLASH_IF_MAL_H
#define __FLASH_IF_MAL_H

/* Includes ------------------------------------------------------------------*/
#include "usbd_dfu_mal.h"

/** @addtogroup usbd_flash_if
  * @brief This file is the Header file for usbd_flash_if.c
  * @{
  */

/* Exported types ------------------------------------------------------------*/
/* Exported constants --------------------------------------------------------*/

/** @defgroup usbd_dfu_Exported_Constants usbd_dfu_Exported_Constants
  * @{
  */
#define FLASH_START_ADD                0x08000000


#define FLASH_END_ADD                  0x08100000
#define FLASH_IF_STRING                (unsigned char *) "@Internal Flash   /0x08000000/03*016Ka,01*016Kg,01*064Kg,07*128Kg"

extern DFU_MAL_Prop_TypeDef DFU_Flash_cb;

/**
  * @}
  */

/* Exported macro ------------------------------------------------------------*/
/* Exported functions ------------------------------------------------------- */

#endif /*__FLASH_IF_MAL_H */

/**
  * @}
  */

/************************ (C) COPYRIGHT HKMicroelectronics *****END OF FILE****/
