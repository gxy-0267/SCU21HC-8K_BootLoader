/*******************************************************************************
* @copyright: Shenzhen Hangshun Chip Technology R&D Co., Ltd
* @filename:  usbd_hid_core.h
* @brief:     header file for the usbd_hid_core.c file.
* @author:    AE Team
*******************************************************************************/


/* Define to prevent recursive  ----------------------------------------------*/
#ifndef __USB_HID_CORE_H
#define __USB_HID_CORE_H

/* Includes ------------------------------------------------------------------*/
#include  "usbd_ioreq.h"

/** @addtogroup usbd_hid_core
  * @brief This file is the Header file for usbd_hid_core.c
  * @{
  */


/** @defgroup USBD_HID_Exported_Defines USBD_HID_Exported_Defines
  * @{
  */
#define USB_HID_CONFIG_DESC_SIZ       34
#define USB_HID_DESC_SIZ              9
#define HID_MOUSE_REPORT_DESC_SIZE    74

#define HID_DESCRIPTOR_TYPE           0x21
#define HID_REPORT_DESC               0x22

#define HID_HS_BINTERVAL              0x07
#define HID_FS_BINTERVAL              0x0A

#define HID_REQ_SET_PROTOCOL          0x0B
#define HID_REQ_GET_PROTOCOL          0x03

#define HID_REQ_SET_IDLE              0x0A
#define HID_REQ_GET_IDLE              0x02

#define HID_REQ_SET_REPORT            0x09
#define HID_REQ_GET_REPORT            0x01
/**
  * @}
  */


/** @defgroup USBD_CORE_Exported_Variables USBD_CORE_Exported_Variables
  * @{
  */

extern USBD_Class_cb_TypeDef  USBD_HID_cb;
/**
  * @}
  */

/** @defgroup USB_CORE_Exported_Functions USB_CORE_Exported_Functions
  * @{
  */
uint8_t USBD_HID_SendReport (USB_OTG_CORE_HANDLE  *pdev,
                             uint8_t *report,
                             uint16_t len);

uint32_t USBD_HID_GetPollingInterval (USB_OTG_CORE_HANDLE *pdev);

/**
  * @}
  */

#endif  /*__USB_HID_CORE_H */
/**
  * @}
  */

/************************ (C) COPYRIGHT HKMicroelectronics *****END OF FILE****/
