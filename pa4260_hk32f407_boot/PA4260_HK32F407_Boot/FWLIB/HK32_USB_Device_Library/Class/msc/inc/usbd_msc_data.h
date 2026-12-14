/*******************************************************************************
* @copyright: Shenzhen Hangshun Chip Technology R&D Co., Ltd
* @filename:  usbd_msc_data.h
* @brief:     header for the usbd_msc_data.c file
* @author:    AE Team
*******************************************************************************/


/* Define to prevent recursive inclusion -------------------------------------*/

#ifndef __USBD_MSC_DATA_H
#define __USBD_MSC_DATA_H

/* Includes ------------------------------------------------------------------*/
#include "usbd_conf.h"

/** @addtogroup usbd_msc_data
  * @{
  */

/** @defgroup USB_INFO_Exported_Defines USB_INFO_Exported_Defines
  * @{
  */
#define MODE_SENSE6_LEN          8
#define MODE_SENSE10_LEN         8
#define LENGTH_INQUIRY_PAGE00        7
#define LENGTH_FORMAT_CAPACITIES        20

/**
  * @}
  */


/** @defgroup USBD_INFO_Exported_Variables USBD_INFO_Exported_Variables
  * @{
  */
extern const uint8_t MSC_Page00_Inquiry_Data[];
extern const uint8_t MSC_Mode_Sense6_data[];
extern const uint8_t MSC_Mode_Sense10_data[] ;

/**
  * @}
  */

#endif /*__USBD_MSC_DATA_H */

/**
  * @}
  */

/************************ (C) COPYRIGHT HKMicroelectronics *****END OF FILE****/
