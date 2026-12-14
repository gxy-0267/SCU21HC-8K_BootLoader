/*******************************************************************************
* @copyright: Shenzhen Hangshun Chip Technology R&D Co., Ltd
* @filename:  usbd_audio_out_if.h
* @brief:     header file for the usbd_audio_out_if.c file.
* @author:    AE Team
*******************************************************************************/


/* Define to prevent recursive  ----------------------------------------------*/
#ifndef __USB_AUDIO_OUT_IF_H_
#define __USB_AUDIO_OUT_IF_H_

/* Includes ------------------------------------------------------------------*/
#include "hk324xx_usb_audio_codec.h"


/** @addtogroup usbd_audio_out_if
  * @brief This file is the Header file for usbd_audio_out_if.c
  * @{
  */
  
/* Exported defines ----------------------------------------------------------*/

/** @defgroup usbd_audio_Exported_Defines usbd_audio_Exported_Defines
  * @{
  */
/* Audio Commands enumeration */
typedef enum
{
    AUDIO_CMD_PLAY = 1,
    AUDIO_CMD_PAUSE,
    AUDIO_CMD_STOP,
} AUDIO_CMD_TypeDef;

/* Mute commands */
#define AUDIO_MUTE                      0x01
#define AUDIO_UNMUTE                    0x00

/* Functions return value */
#define AUDIO_OK                        0x00
#define AUDIO_FAIL                      0xFF

/* Audio Machine States */
#define AUDIO_STATE_INACTIVE            0x00
#define AUDIO_STATE_ACTIVE              0x01
#define AUDIO_STATE_PLAYING             0x02
#define AUDIO_STATE_PAUSED              0x03
#define AUDIO_STATE_STOPPED             0x04
#define AUDIO_STATE_ERROR               0x05

/**
  * @}
  */

/* Exported Variables --------------------------------------------------------*/

/** @defgroup USBD_CORE_Exported_Variables USBD_CORE_Exported_Variables
  * @{
  */

extern AUDIO_FOPS_TypeDef  AUDIO_OUT_fops;

/**
  * @}
  */


#endif  /*__USB_AUDIO_OUT_IF_H */
/**
  * @}
  */


/************************ (C) COPYRIGHT HKMicroelectronics *****END OF FILE****/
