/*******************************************************************************
* @copyright: Shenzhen Hangshun Chip Technology R&D Co., Ltd
* @filename:  usbd_conf_template.h
* @brief:     usb device configuration template file
* @author:    AE Team
*******************************************************************************/


/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __USBD_CONF_H
#define __USBD_CONF_H

/* Includes ------------------------------------------------------------------*/
#include "usb_conf.h"

/** @addtogroup USBD_LIB_CORE
  * @{
  */

/** @defgroup USBD_CONF USBD_CONF
  * @brief usb otg low level driver configuration file
  * @{
  */

/* Exported constants --------------------------------------------------------*/

/** @defgroup USB_CONF_Exported_Defines USB_CONF_Exported_Defines
  * @{
  */
#define USE_USB_OTG_HS

#define USBD_CFG_MAX_NUM           1
#define USB_MAX_STR_DESC_SIZ       64
#define USBD_EP0_MAX_PACKET_SIZE   64

/**
  * @}
  */


/* Exported types ------------------------------------------------------------*/
/* Exported macro ------------------------------------------------------------*/
/* Exported functions --------------------------------------------------------*/

/**
  * @}
  */
  
/**
  * @}
  */

#endif /*__USBD_CONF_H */

/************************ (C) COPYRIGHT HKMicroelectronics *****END OF FILE****/

