/*******************************************************************************
* @copyright: Shenzhen Hangshun Chip Technology R&D Co., Ltd
* @filename:  usb_hcd.c
* @brief:     Host Interface Layer
* @author:    AE Team
* @version:   V1.0.0/2024-04-16
*             1.Initial version
* @log:
*******************************************************************************/


/* Includes ------------------------------------------------------------------*/
#include "usb_core.h"
#include "usb_hcd.h"
#include "usb_conf.h"
#include "usb_bsp.h"


/** @addtogroup HK32_USB_OTG_Driver
  * @{
  */

/** @defgroup USB_HCD USB_HCD
  * @brief This file is the interface between EFSL ans Host mass-storage class
  * @{
  */


/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
/* Private macro -------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
/* Private function prototypes -----------------------------------------------*/
/* Private functions ---------------------------------------------------------*/

 
/** @defgroup USB_HCD_Private_Functions USB_HCD_Private_Functions
  * @{
  */

/**
  * @brief  HCD_Init
  *         Initialize the HOST portion of the driver.
  * @param  pdev: Selected device
  * @param  coreID: OTG ID
  * @retval Status
  */
uint32_t HCD_Init(USB_OTG_CORE_HANDLE *pdev,
                  USB_OTG_CORE_ID_TypeDef coreID)
{
    uint8_t i = 0;
    pdev->host.ConnSts = 0;

    for (i = 0; i < USB_OTG_MAX_TX_FIFOS; i++)
    {
        pdev->host.ErrCnt[i]  = 0;
        pdev->host.XferCnt[i]   = 0;
        pdev->host.HC_Status[i]   = HC_IDLE;
    }

    pdev->host.hc[0].max_packet  = 8;

    USB_OTG_SelectCore(pdev, coreID);

    USB_OTG_DisableGlobalInt(pdev);
    USB_OTG_CoreInit(pdev);

    /* Force Host Mode*/
    USB_OTG_SetCurrentMode(pdev, HOST_MODE);
    USB_OTG_CoreInitHost(pdev);
    USB_OTG_EnableGlobalInt(pdev);

    return 0;
}


/**
  * @brief  HCD_GetCurrentSpeed
  *         Get Current device Speed.
  * @param  pdev : Selected device
  * @retval Status
  */

uint32_t HCD_GetCurrentSpeed (USB_OTG_CORE_HANDLE *pdev)
{
    USB_OTG_HPRT0_TypeDef  HPRT0;
    HPRT0.d32 = USB_OTG_READ_REG32(pdev->regs.HPRT0);

    return HPRT0.b.prtspd;
}

/**
  * @brief  HCD_ResetPort
  *         Issues the reset command to device
  * @param  pdev : Selected device
  * @retval Status
  */
uint32_t HCD_ResetPort(USB_OTG_CORE_HANDLE *pdev)
{
    /*
    Before starting to drive a USB reset, the application waits for the OTG
    interrupt triggered by the denounce done bit (DBCDNE bit in OTG_FS_GOTGINT),
    which indicates that the bus is stable again after the electrical denounce
    caused by the attachment of a pull-up resistor on DP (FS) or DM (LS).
    */

    USB_OTG_ResetPort(pdev);
    return 0;
}

/**
  * @brief  HCD_IsDeviceConnected
  *         Check if the device is connected.
  * @param  pdev : Selected device
  * @retval Device connection status. 1 -> connected and 0 -> disconnected
  *
  */
uint32_t HCD_IsDeviceConnected(USB_OTG_CORE_HANDLE *pdev)
{
    return (pdev->host.ConnSts);
}


/**
  * @brief  HCD_IsPortEnabled
  *         This function checks if port is enabled
  * @param  pdev : Selected device
  * @retval Frame number
  *
  */
uint32_t HCD_IsPortEnabled(USB_OTG_CORE_HANDLE *pdev)
{
    return (pdev->host.PortEnabled);
}

/**
  * @brief  HCD_GetCurrentFrame
  *         This function returns the frame number for sof packet
  * @param  pdev : Selected device
  * @retval Frame number
  *
  */
uint32_t HCD_GetCurrentFrame (USB_OTG_CORE_HANDLE *pdev)
{
    return (USB_OTG_READ_REG32(&pdev->regs.HREGS->HFNUM) & 0xFFFF) ;
}

/**
  * @brief  HCD_GetURB_State
  *         This function returns the last URBstate
  * @param  pdev: Selected device
  * @param  ch_num: Channel number
  * @retval URB_STATE
  *
  */
URB_STATE HCD_GetURB_State (USB_OTG_CORE_HANDLE *pdev, uint8_t ch_num)
{
    return pdev->host.URB_State[ch_num] ;
}

/**
  * @brief  HCD_GetXferCnt
  *         This function returns the last URBstate
  * @param  pdev: Selected device
  * @param  ch_num: Channel number
  * @retval No. of data bytes transferred
  *
  */
uint32_t HCD_GetXferCnt (USB_OTG_CORE_HANDLE *pdev, uint8_t ch_num)
{
    return pdev->host.XferCnt[ch_num] ;
}



/**
  * @brief  HCD_GetHCState
  *         This function returns the HC Status
  * @param  pdev: Selected device
  * @param  ch_num: Channel number
  * @retval HC_STATUS
  *
  */
HC_STATUS HCD_GetHCState (USB_OTG_CORE_HANDLE *pdev,  uint8_t ch_num)
{
    return pdev->host.HC_Status[ch_num] ;
}

/**
  * @brief  HCD_HC_Init
  *         This function prepare a HC and start a transfer
  * @param  pdev: Selected device
  * @param  hc_num: Channel number
  * @retval status
  */
uint32_t HCD_HC_Init (USB_OTG_CORE_HANDLE *pdev, uint8_t hc_num)
{
    return USB_OTG_HC_Init(pdev, hc_num);
}

/**
  * @brief  HCD_SubmitRequest
  *         This function prepare a HC and start a transfer
  * @param  pdev: Selected device
  * @param  hc_num: Channel number
  * @retval status
  */
uint32_t HCD_SubmitRequest (USB_OTG_CORE_HANDLE *pdev, uint8_t hc_num)
{

    pdev->host.URB_State[hc_num] =   URB_IDLE;
    pdev->host.hc[hc_num].xfer_count = 0 ;
    return USB_OTG_HC_StartXfer(pdev, hc_num);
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


/************************ (C) COPYRIGHT HKMicroelectronics *****END OF FILE****/
