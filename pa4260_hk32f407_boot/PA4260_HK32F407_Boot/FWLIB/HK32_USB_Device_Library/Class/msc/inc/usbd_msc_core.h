/*******************************************************************************
* @copyright: Shenzhen Hangshun Chip Technology R&D Co., Ltd
* @filename:  usbd_msc_core.h
* @brief:     header for the usbd_msc_core.c file
* @author:    AE Team
*******************************************************************************/


/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __USB_MSC_CORE_H
#define __USB_MSC_CORE_H

/* Includes ------------------------------------------------------------------*/
#include  "usbd_ioreq.h"

/** @addtogroup usbd_msc_core
  * @{
  */

/** @defgroup USBD_BOT_Exported_Defines USBD_BOT_Exported_Defines
  * @{
  */


#define BOT_GET_MAX_LUN              0xFE
#define BOT_RESET                    0xFF
#define USB_MSC_CONFIG_DESC_SIZ      32

#define MSC_EPIN_SIZE                MSC_MAX_PACKET
#define MSC_EPOUT_SIZE               MSC_MAX_PACKET

/**
  * @}
  */

/** @defgroup USB_CORE_Exported_Types USB_CORE_Exported_Types
  * @{
  */

extern USBD_Class_cb_TypeDef  USBD_MSC_cb;
/**
  * @}
  */

/**
  * @}
  */
#endif /*__USB_MSC_CORE_H */

/************************ (C) COPYRIGHT HKMicroelectronics *****END OF FILE****/
