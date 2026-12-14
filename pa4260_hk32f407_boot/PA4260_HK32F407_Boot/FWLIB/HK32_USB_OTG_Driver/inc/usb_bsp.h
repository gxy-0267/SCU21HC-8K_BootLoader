/*******************************************************************************
* @copyright: Shenzhen Hangshun Chip Technology R&D Co., Ltd
* @filename:  usb_bsp.h
* @brief:     Specific api's relative to the used hardware platform
* @author:    AE Team
*******************************************************************************/


/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __USB_BSP__H__
#define __USB_BSP__H__

/* Includes ------------------------------------------------------------------*/
#include "usb_core.h"

/** @addtogroup USB_BSP
  * @brief This file is the
  * @{
  */
/* Exported types ------------------------------------------------------------*/
/* Exported constants --------------------------------------------------------*/
/* Exported macro ------------------------------------------------------------*/
/* Exported functions --------------------------------------------------------*/

/** @defgroup USB_BSP_Exported_FunctionsPrototype USB_BSP_Exported_FunctionsPrototype
  * @{
  */
void BSP_Init(void);

void USB_OTG_BSP_Init (USB_OTG_CORE_HANDLE *pdev);
void USB_OTG_BSP_uDelay (const uint32_t usec);
void USB_OTG_BSP_mDelay (const uint32_t msec);
void USB_OTG_BSP_EnableInterrupt (USB_OTG_CORE_HANDLE *pdev);
void USB_OTG_BSP_TimerIRQ (void);
#ifdef USE_HOST_MODE
    void USB_OTG_BSP_ConfigVBUS(USB_OTG_CORE_HANDLE *pdev);
    void USB_OTG_BSP_DriveVBUS(USB_OTG_CORE_HANDLE *pdev, uint8_t state);
    void USB_OTG_BSP_Resume(USB_OTG_CORE_HANDLE *pdev) ;
    void USB_OTG_BSP_Suspend(USB_OTG_CORE_HANDLE *pdev);

#endif /* USE_HOST_MODE */

void USB_Reconnect_Simulation(void);
/**
  * @}
  */

#endif /* __USB_BSP__H__ */

/**
  * @}
  */

/************************ (C) COPYRIGHT HKMicroelectronics *****END OF FILE****/

