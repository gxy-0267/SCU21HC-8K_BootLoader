/*******************************************************************************
* @copyright: Shenzhen Hangshun Chip Technology R&D Co., Ltd
* @filename:  usbd_cdc_core_loopback.h
* @brief:     header file for the usbd_cdc_core_loopback.c file.
* @author:    AE Team
*******************************************************************************/


/* Define to prevent recursive  ----------------------------------------------*/
#ifndef __USB_CDC_CORE_H
#define __USB_CDC_CORE_H

/* Includes ------------------------------------------------------------------*/
#include  "usbd_ioreq.h"


/** @addtogroup usbd_cdc_core_loopback
  * @brief This file is the Header file for usbd_cdc_core_loopback.c
  * @{
  */


/** @defgroup usbd_cdc_Exported_Defines usbd_cdc_Exported_Defines
  * @{
  */
#define USB_CDC_CONFIG_DESC_SIZ                (67)
#define USB_CDC_DESC_SIZ                       (67-9)

#define DEVICE_CLASS_CDC                        0x02
#define DEVICE_SUBCLASS_CDC                     0x00

#define CDC_DATA_IN_PACKET_SIZE                CDC_DATA_MAX_PACKET_SIZE

#define CDC_DATA_OUT_PACKET_SIZE               CDC_DATA_MAX_PACKET_SIZE

/**
  * @}
  */
/** @defgroup USBD_CORE_Exported_TypesDefinitions USBD_CORE_Exported_TypesDefinitions
  * @{
  */
typedef struct _CDC_IF_PROP
{
    uint16_t (*pIf_DataTx)   (void);
    uint16_t (*pIf_DataRx)   (uint32_t Len);
}
CDC_IF_Prop_TypeDef;
/**
  * @}
  */


/** @defgroup USBD_CORE_Exported_Variables USBD_CORE_Exported_Variables
  * @{
  */

extern USBD_Class_cb_TypeDef  USBD_CDC_cb;
/**
  * @}
  */

#endif  /*__USB_CDC_CORE_H */
/**
  * @}
  */

/************************ (C) COPYRIGHT HKMicroelectronics *****END OF FILE****/
