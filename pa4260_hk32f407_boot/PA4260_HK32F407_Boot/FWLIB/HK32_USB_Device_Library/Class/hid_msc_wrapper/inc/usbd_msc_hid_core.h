/*******************************************************************************
* @copyright: Shenzhen Hangshun Chip Technology R&D Co., Ltd
* @filename:  usbd_msc_hid_core.h
* @brief:     header file for the usbd_msc_hid_core.c file.
* @author:    AE Team
*******************************************************************************/


/* Define to prevent recursive  ----------------------------------------------*/
#ifndef __USB_MSC_HID_CORE_H
#define __USB_MSC_HID_CORE_H

/* Includes ------------------------------------------------------------------*/
#include  "usbd_ioreq.h"

/** @addtogroup usbd_msc_hid_core
  * @{
  */

#define HID_INTERFACE 0x0
#define MSC_INTERFACE 0x1

/** @defgroup USBD_HID_Exported_Defines USBD_HID_Exported_Defines
  * @{
  */
#define USB_MSC_HID_CONFIG_DESC_SIZ  (USB_HID_CONFIG_DESC_SIZ -9 + USB_MSC_CONFIG_DESC_SIZ)
/**
  * @}
  */


/** @defgroup USBD_CORE_Exported_Variables USBD_CORE_Exported_Variables
  * @{
  */

extern USBD_Class_cb_TypeDef  USBD_MSC_HID_cb;
/**
  * @}
  */

#endif  /*__USB_HID_CORE_H */
/**
  * @}
  */


/************************ (C) COPYRIGHT HKMicroelectronics *****END OF FILE****/
