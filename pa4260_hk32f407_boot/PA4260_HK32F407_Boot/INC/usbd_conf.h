/*******************************************************************************
* @copyright: Shenzhen Hangshun Chip Technology R&D Co., Ltd
* @filename:  usbd_conf.h
* @brief:     USB Device configuration file
* @author:    AE Team
*******************************************************************************/


/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __USBD_CONF_H
#define __USBD_CONF_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "usb_conf.h"

/** @addtogroup HK32_USB_OTG_DEVICE_LIBRARY
  * @{
  */

/** @defgroup USBD_CONF
  * @brief This file is the device library configuration file
  * @{
  */

/** @defgroup USB_CONF_Exported_TypesDefinitions
  * @{
  */

/* Exported types ------------------------------------------------------------*/

/**
  * @}
  */

/** @defgroup USBD_CONF_Exported_Defines
  * @{
  */

/* Exported constants --------------------------------------------------------*/

#define USBD_CFG_MAX_NUM             1
#define USBD_ITF_MAX_NUM             1
#define USB_MAX_STR_DESC_SIZ         64

#define USBD_SELF_POWERED

/* Class Layer Parameter */

#define MSC_IN_EP                    0x81
#define MSC_OUT_EP                   0x01
#ifdef USE_USB_OTG_HS
#ifdef USE_ULPI_PHY
#define MSC_MAX_PACKET               512
#else
#define MSC_MAX_PACKET               64
#endif
#else  /*USE_USB_OTG_FS*/
#define MSC_MAX_PACKET               64
#endif


#define MSC_MEDIA_PACKET             4096

/**
  * @}
  */



/** @defgroup USB_CONF_Exported_Macros
  * @{
  */

/* Exported macro ------------------------------------------------------------*/

/**
  * @}
  */

/** @defgroup USB_CONF_Exported_Variables
  * @{
  */

/**
  * @}
  */

/** @defgroup USB_CONF_Exported_FunctionsPrototype
  * @{
  */
/* Exported functions ------------------------------------------------------- */
/**
  * @}
  */

/**
  * @}
  */

/**
  * @}
  */

#ifdef __cplusplus
}
#endif

#endif /*__USBD_CONF_H */




