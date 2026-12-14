/*******************************************************************************
* @copyright: Shenzhen Hangshun Chip Technology R&D Co., Ltd
* @filename:  hk32f4xx_eval_sram.h
* @brief:     This file contains all the functions prototypes for the
*             HK32F4xx_eval_sram.c driver.
* @author:    AE Team
*******************************************************************************/


/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __HK32F4XX_EVAL_SRAM_H
#define __HK32F4XX_EVAL_SRAM_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "hk32f4xx.h"


/** @addtogroup HK32F4xx_EVAL
  * @{
  */
  
/* Exported types ------------------------------------------------------------*/
/* Exported constants --------------------------------------------------------*/
/* Exported macro ------------------------------------------------------------*/
/* Exported functions ------------------------------------------------------- */

/** @defgroup HK32F4xx_EVAL_FMC_SRAM_Exported_Types
  * @{
  */
/**
  * @}
  */

/** @defgroup HK32F4xx_EVAL_FMC_SRAM_Exported_Constants
  * @{
  */
/**
  * @}
  */

/** @defgroup HK32F4xx_EVAL_FMC_SRAM_Exported_Macros
  * @{
  */
/**
  * @}
  */

/** @defgroup HK32F4xx_EVAL_FMC_SRAM_Exported_Functions
  * @{
  */

void SRAM_Init(void);
void SRAM_WriteBuffer(uint16_t* pBuffer, uint32_t WriteAddr, uint32_t NumHalfwordToWrite);
void SRAM_ReadBuffer(uint16_t* pBuffer, uint32_t ReadAddr, uint32_t NumHalfwordToRead);

#ifdef __cplusplus
}
#endif

#endif /*__HK32F4XX_EVAL_SRAM_H */

/**
  * @}
  */

/**
  * @}
  */

