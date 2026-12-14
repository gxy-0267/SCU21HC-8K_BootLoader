/*******************************************************************************
* @copyright: Shenzhen Hangshun Chip Technology R&D Co., Ltd
* @filename:  hk32f4xx_trng.h
* @brief:     TRNG initialization and configuration
* @author:    AE Team
*******************************************************************************/


/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __HK32F4XX_TRNG_H
#define __HK32F4XX_TRNG_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "hk32f4xx.h"

/** @addtogroup TRNG TRNG
  * @{
  */
/* Exported types ------------------------------------------------------------*/
/* Exported constants --------------------------------------------------------*/

/** @defgroup TRNG_Exported_Constants TRNG_Exported_Constants
  * @{
  */

/** @defgroup TRNG_flags_definition TRNG_flags_definition
  * @{
  */
#define TRNG_FLAG_DRDY                ((uint8_t)0x0001) /*!< Data ready */
#define TRNG_FLAG_SECS                ((uint8_t)0x0004) /*!< Seed error current status */

#define IS_TRNG_GET_FLAG(TRNG_FLAG)   (((TRNG_FLAG) == TRNG_FLAG_DRDY) || ((TRNG_FLAG) == TRNG_FLAG_SECS))
#define IS_TRNG_CLEAR_FLAG(TRNG_FLAG) ((TRNG_FLAG) == TRNG_FLAG_SECS)
/**
  * @}
  */

/** @defgroup TRNG_interrupts_definition TRNG_interrupts_definition
  * @{
  */
#define TRNG_IT_SEI                   ((uint8_t)0x40) /*!< Seed error interrupt */
#define IS_TRNG_IT(IT)                ((IT) == TRNG_IT_SEI)
#define IS_TRNG_GET_IT(TRNG_IT)       ((TRNG_IT) == TRNG_IT_SEI)
/**
  * @}
  */

/**
  * @}
  */

/* Exported macro ------------------------------------------------------------*/
/* Exported functions --------------------------------------------------------*/
/** @defgroup TRNG_Exported_Functions TRNG_Exported_Functions
  * @{
  */

/*  Function used to set the TRNG configuration to the default reset state *****/
void TRNG_DeInit(void);

/* Configuration function *****************************************************/
void TRNG_Cmd(FunctionalState NewState);

/* Get 32 bit Random number function ******************************************/
uint32_t TRNG_GetRandomNumber(void);

/* Interrupts and flags management functions **********************************/
void TRNG_ITConfig(FunctionalState NewState);
FlagStatus TRNG_GetFlagStatus(uint8_t TRNG_FLAG);
void TRNG_ClearFlag(uint8_t TRNG_FLAG);
ITStatus TRNG_GetITStatus(uint8_t TRNG_IT);
void TRNG_ClearITPendingBit(uint8_t TRNG_IT);

/**
  * @}
  */
#ifdef __cplusplus
}
#endif

#endif /*__HK32F4XX_TRNG_H */

/**
  * @}
  */

