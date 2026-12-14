/*******************************************************************************
* @copyright: Shenzhen Hangshun Chip Technology R&D Co., Ltd
* @filename:  usbd_otp_if.h
* @brief:     Header for usbd_otp_if.c file.
* @author:    AE Team
*******************************************************************************/


/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __OTP_IF_MAL_H
#define __OTP_IF_MAL_H

/* Includes ------------------------------------------------------------------*/
#include "usbd_dfu_mal.h"

/** @addtogroup usbd_otp_if
  * @brief This file is the Header file for usbd_otp_if.c
  * @{
  */

/* Exported types ------------------------------------------------------------*/
/* Exported constants --------------------------------------------------------*/

/** @defgroup usbd_dfu_Exported_Constants usbd_dfu_Exported_Constants
  * @{
  */

#define OTP_START_ADD                  0x1FFF7800
#define OTP_END_ADD                    (uint32_t)(OTP_START_ADD + 528)

#define OTP_IF_STRING                  (uint8_t*)"@OTP Area   /0x1FFF7800/01*512 g,01*016 g"

extern DFU_MAL_Prop_TypeDef DFU_Otp_cb;
/**
  * @}
  */


/* Exported macro ------------------------------------------------------------*/
/* Exported functions ------------------------------------------------------- */

#endif /*__OTP_IF_MAL_H */

/**
  * @}
  */

/************************ (C) COPYRIGHT HKMicroelectronics *****END OF FILE****/
