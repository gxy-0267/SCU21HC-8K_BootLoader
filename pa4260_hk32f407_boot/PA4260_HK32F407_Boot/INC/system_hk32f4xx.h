/********************************************************************************
  * @Copyright: Shenzhen Hangshun Chip Technology R&D Co., Ltd
  * @Filename: system_hk32f4xx.h
  * @brief: CMSIS Cortex-M4 Device System Source File for HK32F4xx devices
  * @Author: AE Team
  * @Version: V1.0.0/2024-04-18
  *******************************************************************************/


/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __SYSTEM_HK32F4XX_H
#define __SYSTEM_HK32F4XX_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stdint.h"

/** @addtogroup CMSIS
  * @{
  */

/* Exported types ------------------------------------------------------------*/
/* Exported constants --------------------------------------------------------*/

/** @addtogroup HK32F4xx_System_Exported_types HK32F4xx_System_Exported_types
  * @{
  */

/*!< System Clock Frequency (Core Clock) */
extern uint32_t SystemCoreClock;

/**
  * @}
  */

/** @addtogroup HK32F4xx_System_Private_Macros HK32F4xx_System_Private_Macros
  * @{
  */
  
/* Exported macro ------------------------------------------------------------*/

/*!< HPRE configuration */
#define  RCC_CFGR_HPRE_DIV1                  ((uint32_t)0x00000000)                           /*!< SYSCLK not divided */
#define  RCC_CFGR_HPRE_DIV2                  ((uint32_t)0x00000008<<RCC_CFGR_HPRE_Pos)        /*!< SYSCLK divided by 2 */
#define  RCC_CFGR_HPRE_DIV4                  ((uint32_t)0x00000009<<RCC_CFGR_HPRE_Pos)        /*!< SYSCLK divided by 4 */
#define  RCC_CFGR_HPRE_DIV8                  ((uint32_t)0x0000000A<<RCC_CFGR_HPRE_Pos)        /*!< SYSCLK divided by 8 */
#define  RCC_CFGR_HPRE_DIV16                 ((uint32_t)0x0000000B<<RCC_CFGR_HPRE_Pos)        /*!< SYSCLK divided by 16 */
#define  RCC_CFGR_HPRE_DIV64                 ((uint32_t)0x0000000C<<RCC_CFGR_HPRE_Pos)        /*!< SYSCLK divided by 64 */
#define  RCC_CFGR_HPRE_DIV128                ((uint32_t)0x0000000D<<RCC_CFGR_HPRE_Pos)        /*!< SYSCLK divided by 128 */
#define  RCC_CFGR_HPRE_DIV256                ((uint32_t)0x0000000E<<RCC_CFGR_HPRE_Pos)        /*!< SYSCLK divided by 256 */
#define  RCC_CFGR_HPRE_DIV512                ((uint32_t)0x0000000F<<RCC_CFGR_HPRE_Pos)        /*!< SYSCLK divided by 512 */

#define  RCC_CFGR_PPRE1_DIV1                 ((uint32_t)0x00000000)                            /*!< HCLK not divided */
#define  RCC_CFGR_PPRE1_DIV2                 ((uint32_t)0x00000004<<RCC_CFGR_PPRE1_Pos)        /*!< HCLK divided by 2 */
#define  RCC_CFGR_PPRE1_DIV4                 ((uint32_t)0x00000005<<RCC_CFGR_PPRE1_Pos)        /*!< HCLK divided by 4 */
#define  RCC_CFGR_PPRE1_DIV8                 ((uint32_t)0x00000006<<RCC_CFGR_PPRE1_Pos)        /*!< HCLK divided by 8 */
#define  RCC_CFGR_PPRE1_DIV16                ((uint32_t)0x00000007<<RCC_CFGR_PPRE1_Pos)        /*!< HCLK divided by 16 */

#define  RCC_CFGR_PPRE2_DIV1                 ((uint32_t)0x00000000)                            /*!< HCLK not divided */
#define  RCC_CFGR_PPRE2_DIV2                 ((uint32_t)0x00000004<<RCC_CFGR_PPRE2_Pos)        /*!< HCLK divided by 2 */
#define  RCC_CFGR_PPRE2_DIV4                 ((uint32_t)0x00000005<<RCC_CFGR_PPRE2_Pos)        /*!< HCLK divided by 4 */
#define  RCC_CFGR_PPRE2_DIV8                 ((uint32_t)0x00000006<<RCC_CFGR_PPRE2_Pos)        /*!< HCLK divided by 8 */
#define  RCC_CFGR_PPRE2_DIV16                ((uint32_t)0x00000007<<RCC_CFGR_PPRE2_Pos)        /*!< HCLK divided by 16 */

#define  RCC_CFGR_I2SSRC                     ((uint32_t)0x00000001<<RCC_CFGR_I2SSCR_Pos)

#define  RCC_PLLCFGR_PLLSRC_HSE              ((uint32_t)0x00000001<<RCC_PLLCFGR_PLLSRC_Pos)
#define  RCC_PLLCFGR_PLLSRC_HSI              ((uint32_t)0x00000000)

#define  FLASH_ACR_LATENCY_0WS               ((uint32_t)0x00000000)
#define  FLASH_ACR_LATENCY_1WS               ((uint32_t)0x00000001<<FLASH_ACR_LATENCY_Pos)
#define  FLASH_ACR_LATENCY_2WS               ((uint32_t)0x00000002<<FLASH_ACR_LATENCY_Pos)
#define  FLASH_ACR_LATENCY_3WS               ((uint32_t)0x00000003<<FLASH_ACR_LATENCY_Pos)
#define  FLASH_ACR_LATENCY_4WS               ((uint32_t)0x00000004<<FLASH_ACR_LATENCY_Pos)
#define  FLASH_ACR_LATENCY_5WS               ((uint32_t)0x00000005<<FLASH_ACR_LATENCY_Pos)
#define  FLASH_ACR_LATENCY_6WS               ((uint32_t)0x00000006<<FLASH_ACR_LATENCY_Pos)
#define  FLASH_ACR_LATENCY_7WS               ((uint32_t)0x00000007<<FLASH_ACR_LATENCY_Pos)


#define  RCC_CFGR_SW_HSI                     ((uint32_t)0x00000000)                         /*!< HSI selected as system clock */
#define  RCC_CFGR_SW_HSE                     ((uint32_t)0x00000001<<RCC_CFGR_SW_Pos)        /*!< HSE selected as system clock */
#define  RCC_CFGR_SW_PLL                     ((uint32_t)0x00000002<<RCC_CFGR_SW_Pos)        /*!< PLL/PLLP selected as system clock */

/**
  * @}
  */


/** @addtogroup HK32F4xx_System_Exported_Functions HK32F4xx_System_Exported_Functions
  * @{
  */

/* Exported functions ------------------------------------------------------- */

extern void SystemInit(void);
extern void SystemCoreClockUpdate(void);
/**
  * @}
  */

#ifdef __cplusplus
}
#endif

#endif /*__SYSTEM_HK32F4XX_H */

/**
  * @}
  */


