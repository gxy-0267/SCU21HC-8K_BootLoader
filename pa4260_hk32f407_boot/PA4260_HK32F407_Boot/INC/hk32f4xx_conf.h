/*******************************************************************************
* @copyright: Shenzhen Hangshun Chip Technology R&D Co., Ltd
* @filename:  hk32f4xx_conf.h
* @brief:     This file contains the configure information.
* @author:    AE Team
*******************************************************************************/


/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __HK32F4XX_CONF_H
#define __HK32F4XX_CONF_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/


/* Exported types ------------------------------------------------------------*/
/* Exported constants --------------------------------------------------------*/

/** @addtogroup HK32F4xx_System_Private_Defines HK32F4xx_System_Private_Defines
  * @{
  */

#define SYSCLK_SRC_PLL          0x1
#define SYSCLK_SRC_HSI16M       0x2
#define SYSCLK_SRC_HSI64M       0x3

#define SYSCLK_SRC_HSE          0x4
#define SYSCLK_SRC_HSE_BYPASS   0x5
#define SYSCLK_SRC_EXTCLK_IO    0x6
#define SYSCLK_SRC_LSI          0x7
#define SYSCLK_SRC_LSE          0x8

/* select sysclk source here */
#define SYSCLK_SOURCE   SYSCLK_SRC_PLL

/* Uncomment the following line if you need to use sysclk freq*/
#if(SYSCLK_SOURCE==SYSCLK_SRC_PLL)
      //#define SYSCLK_HSE_PLL_FREQ_48MHz        48000000
      //#define SYSCLK_HSE_PLL_FREQ_72MHz        72000000
      //#define SYSCLK_HSE_PLL_FREQ_96MHz        96000000
      //#define SYSCLK_HSE_PLL_FREQ_120MHz       120000000
      //#define SYSCLK_HSE_PLL_FREQ_144MHz       144000000
      #define SYSCLK_HSE_PLL_FREQ_168MHz       168000000
      //#define SYSCLK_HSE_PLL_FREQ_200MHz       200000000

      //#define SYSCLK_HSI_PLL_FREQ_48MHz        48000000
      //#define SYSCLK_HSI_PLL_FREQ_72MHz        72000000
      //#define SYSCLK_HSI_PLL_FREQ_96MHz        96000000
      //#define SYSCLK_HSI_PLL_FREQ_120MHz       120000000
      //#define SYSCLK_HSI_PLL_FREQ_144MHz       144000000
      //#define SYSCLK_HSI_PLL_FREQ_168MHz       168000000
      //#define SYSCLK_HSI_PLL_FREQ_200MHz       200000000

    #elif(SYSCLK_SOURCE == SYSCLK_SRC_HSE |SYSCLK_SOURCE == SYSCLK_SRC_HSE_BYPASS)
    #define SYSCLK_FREQ_HSE                 HSE_VALUE
    #elif(SYSCLK_SOURCE == SYSCLK_SRC_HSI16M)
    #define SYSCLK_FREQ_HSI_16M             16000000
    #elif(SYSCLK_SOURCE == SYSCLK_SRC_HSI64M)
    #define SYSCLK_FREQ_HSI_64M             64000000
    #elif(SYSCLK_SOURCE == SYSCLK_SRC_EXTCLK_IO)
    #define SYSCLK_FREQ_EXTCLK              EXTCLK_VALUE
    #elif(SYSCLK_SOURCE == SYSCLK_SRC_LSI)
    #define SYSCLK_FREQ_LSI             LSI_VALUE
    #elif(SYSCLK_SOURCE == SYSCLK_SRC_LSE)
    #define SYSCLK_FREQ_LSE             LSE_VALUE
#endif


/*!< Uncomment the following line if you need to relocate your vector Table in
     Internal SRAM. */
/* #define VECT_TAB_SRAM */
#define VECT_TAB_OFFSET  0x00 /*!< Vector Table base offset field. 
                                   This value must be a multiple of 0x200. */

/*!< Uncomment the following line if you need to use external SRAM as data memory */
/* #define DATA_IN_ExtSRAM */


/* ########################## Oscillator Values adaptation ####################*/
/* In the following line adjust the value of External High Speed oscillator (HSE)
   used in your application range 4M-32M*/
#define HSE_VALUE    	        ((uint32_t)25000000) /*!< Value of the External oscillator in Hz */

/* In the following line adjust the External High Speed oscillator (HSE) Startup Timeout value*/
#define HSE_STARTUP_TIMEOUT     ((uint16_t)0xFFFF)   /*!< Time out for HSE start up */
#define HSI_STARTUP_TIMEOUT     ((uint16_t)0xFFFF)   /*!< Time out for HSI start up */

#define HSI_VALUE    	        ((uint32_t)64000000) /*!< Value of the Internal oscillator in Hz*/
#define HSI16M_VALUE    	    ((uint32_t)16000000) /*!< Value of the Internal oscillator in Hz*/

#define LSE_VALUE    	        ((uint32_t)32768)    /*!< Value of the LSE in Hz*/
#define LSI_VALUE    	        ((uint32_t)32000)    /*!< Value of the LSI in Hz*/

#define EXTCLK_VALUE	        ((uint32_t)56000000) /*!< Value of the Internal oscillator in Hz*/

#define FLASH_BASE              ((uint32_t)0x08000000) /*!< FLASH(up to 1 MB) base address in the alias region                         */
#define CCMDATARAM_BASE         ((uint32_t)0x10000000) /*!< CCM(core coupled memory) data RAM(64 KB) base address in the alias region  */
#define SRAM1_BASE              ((uint32_t)0x20000000) /*!< SRAM1(112 KB) base address in the alias region                             */
#define SRAM2_BASE              ((uint32_t)0x2001C000) /*!< SRAM2(80 KB) base address in the alias region                              */
#define PERIPH_BASE             ((uint32_t)0x40000000) /*!< Peripheral base address in the alias region                                */
#define BKPSRAM_BASE            ((uint32_t)0x40024000) /*!< Backup SRAM(4 KB) base address in the alias region                         */
#define PERIPH_BASE             ((uint32_t)0x40000000) /*!< Peripheral base address in the alias region */
                                
#define SRAM1_BB_BASE           ((uint32_t)0x22000000) /*!< SRAM base address in the bit-band region */
#define PERIPH_BB_BASE          ((uint32_t)0x42000000) /*!< Peripheral base address in the bit-band region */

#define SRAM_BASE               SRAM1_BASE
#define SRAM_BB_BASE            SRAM1_BB_BASE


/* Includes ------------------------------------------------------------------*/
/* Uncomment the line below to enable peripheral header file inclusion */
#include "hk32f4xx_adc.h"
#include "hk32f4xx_aes.h"
#include "hk32f4xx_crc.h"
#include "hk32f4xx_can.h"
#include "hk32f4xx_dbgmcu.h"
#include "hk32f4xx_dma.h"
#include "hk32f4xx_exti.h"
#include "hk32f4xx_flash.h"
#include "hk32f4xx_gpio.h"
#include "hk32f4xx_i2c.h"
#include "hk32f4xx_iwdg.h"
#include "hk32f4xx_pwr.h"
#include "hk32f4xx_rcc.h"
#include "hk32f4xx_rtc.h"
#include "hk32f4xx_sdio.h"
#include "hk32f4xx_spi.h"
#include "hk32f4xx_syscfg.h"
#include "hk32f4xx_tim.h"
#include "hk32f4xx_usart.h"
#include "hk32f4xx_wwdg.h"
#include "hk32f4xx_misc.h"               /* High level functions for NVIC and SysTick (add-on to CMSIS functions) */
#include "hk32f4xx_hash.h"
#include "hk32f4xx_trng.h"
#include "hk32f4xx_can.h"
#include "hk32f4xx_dac.h"
#include "hk32f4xx_dcmi.h"
#include "hk32f4xx_fsmc.h"

/* Exported macro ------------------------------------------------------------*/
#ifdef  USE_FULL_ASSERT

/**
  * @brief  The assert_param macro is used for function's parameters check.
  * @param  expr: If expr is false, it calls assert_failed function
  *   which reports the name of the source file and the source
  *   line number of the call that failed. 
  *   If expr is true, it returns no value.
  * @retval None
  */
  #define assert_param(expr) ((expr) ? (void)0 : assert_failed((uint8_t *)__FILE__, __LINE__))
/* Exported functions ------------------------------------------------------- */
  void assert_failed(uint8_t* file, uint32_t line);
#else
  #define assert_param(expr) ((void)0)
#endif /* USE_FULL_ASSERT */
  
#ifdef __cplusplus
}
#endif  /* End of __cplusplus */  

#endif /*__HK32F4XX_CONF_H */


/**
  * @}
  */
