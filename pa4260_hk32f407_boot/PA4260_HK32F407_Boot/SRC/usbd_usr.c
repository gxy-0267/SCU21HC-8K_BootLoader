/*******************************************************************************
* @copyright: Shenzhen Hangshun Chip Technology R&D Co., Ltd
* @filename:  usbd_usr.c
* @brief:     This file includes the user application layer.
* @author:    AE Team
* @version:   V1.0.0/2024-07-09
*             1.Initial version
* @log:
*******************************************************************************/


/* Includes ------------------------------------------------------------------*/
#include "usbd_usr.h"
#include "bsp_uart.h"
#include "main.h"
/** @addtogroup USBD_USER
  * @{
  */

/** @addtogroup USBD_MSC_DEMO_USER_CALLBACKS
  * @{
  */

/** @defgroup USBD_USR
  * @brief    This file includes the user application layer
  * @{
  */


/** @defgroup USBD_USR_Private_TypesDefinitions
  * @{
  */
/* Private typedef -----------------------------------------------------------*/

/**
  * @}
  */


/** @defgroup USBD_USR_Private_Defines
  * @{
  */
/* Private define ------------------------------------------------------------*/

/**
  * @}
  */


/** @defgroup USBD_USR_Private_Macros
  * @{
  */
/* Private macro -------------------------------------------------------------*/

/**
  * @}
  */


/** @defgroup USBD_USR_Private_Variables
  * @{
  */
/* Private variables ---------------------------------------------------------*/

/* Points to the DEVICE_PROP structure of current device */
/* The purpose of this register is to speed up the execution */

USBD_Usr_cb_TypeDef USR_cb =
{
    USBD_USR_Init,
    USBD_USR_DeviceReset,
    USBD_USR_DeviceConfigured,
    USBD_USR_DeviceSuspended,
    USBD_USR_DeviceResumed,

    USBD_USR_DeviceConnected,
    USBD_USR_DeviceDisconnected,
};

extern USB_OTG_CORE_HANDLE USB_OTG_dev;

/**
  * @}
  */

/** @defgroup USBD_USR_Private_Constants
  * @{
  */

#define USER_INFORMATION1  (uint8_t*)"INFO : Single Lun configuration"
#define USER_INFORMATION2  (uint8_t*)"INFO : microSD is used"
/**
  * @}
  */



/** @defgroup USBD_USR_Private_FunctionPrototypes
  * @{
  */
/* Private function prototypes -----------------------------------------------*/


/**
  * @}
  */


/** @defgroup USBD_USR_Private_Functions
  * @{
  */

/* Private functions ---------------------------------------------------------*/

/**
  * @brief  Displays the message on LCD on device lib initialization
  * @param  None
  * @retval None
  */
void USBD_USR_Init(void)
{
//    printf("Device Is Init\r\n");
}

/**
  * @brief  Displays the message on LCD on device reset event
  * @param  speed : device speed
  * @retval None
  */
void USBD_USR_DeviceReset(uint8_t speed)
{
//    printf("Device Is Reset\r\n");
}


/**
  * @brief  Displays the message on LCD on device config event
  * @param  None
  * @retval Status
  */
void USBD_USR_DeviceConfigured(void)
{
    switch (USB_OTG_dev.cfg.speed)
    {
        case USB_OTG_SPEED_HIGH:
            USB_Log(("> USB Device Library V1.2.1 [HS]\n"));

            break;

        case USB_OTG_SPEED_FULL:
            USB_Log(("> USB Device Library V1.2.1 [FS]\n"));

            break;

        default:
            USB_Log(("> USB Device Library V1.2.1 [??]\n"));

            break;
    }

    USB_Log(("> MSC Interface started.\n"));
}

/**
  * @brief  Displays the message on LCD on device suspend event
  * @param  None
  * @retval None
  */
void USBD_USR_DeviceSuspended(void)
{
    USB_Log(("> Device In suspend mode.\n"));
}


/**
  * @brief  Displays the message on LCD on device resume event
  * @param  None
  * @retval None
  */
void USBD_USR_DeviceResumed(void)
{
    USB_Log(("> USB Device in Idle Mode.\n"));
}

/**
  * @brief  USBD_USR_DeviceConnected
  *         Displays the message on LCD on device connection Event
  * @param  None
  * @retval Status
  */
void USBD_USR_DeviceConnected(void)
{
    USB_Log(("> USB Device Connected.\n"));
}


/**
  * @brief  USBD_USR_DeviceDisonnected
  *         Displays the message on LCD on device disconnection Event
  * @param  None
  * @retval Status
  */
void USBD_USR_DeviceDisconnected(void)
{
    USB_Log(("> USB Device Disconnected.\n"));
}

/**
  * @}
  */

/**
  * @}
  */

/**
  * @}
  */

/**
  * @}
  */

