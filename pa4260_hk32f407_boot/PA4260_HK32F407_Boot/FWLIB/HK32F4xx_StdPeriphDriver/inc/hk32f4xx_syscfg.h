/*******************************************************************************
* @copyright: Shenzhen Hangshun Chip Technology R&D Co., Ltd
* @filename:  hk32f4xx_syscfg.h
* @brief:     This file contains all the functions prototypes for the SYSCFG firmware
*             library.
* @author:    AE Team
*******************************************************************************/


/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __HK32F4XX_SYSCFG_H
#define __HK32F4XX_SYSCFG_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "hk32f4xx.h"

/** @addtogroup SYSCFG
  * @{
  */

/* Exported types ------------------------------------------------------------*/
/* Exported constants --------------------------------------------------------*/
/** @defgroup SYSCFG_Exported_Constants SYSCFG_Exported_Constants
  * @{
  */


/** @defgroup SYSCFG_EXTI_Port_Sources SYSCFG_EXTI_Port_Sources
  * @{
  */
#define EXTI_PortSourceGPIOA       ((uint8_t)0x00)
#define EXTI_PortSourceGPIOB       ((uint8_t)0x01)
#define EXTI_PortSourceGPIOC       ((uint8_t)0x02)
#define EXTI_PortSourceGPIOD       ((uint8_t)0x03)
#define EXTI_PortSourceGPIOE       ((uint8_t)0x04)
#define EXTI_PortSourceGPIOF       ((uint8_t)0x05)
#define EXTI_PortSourceGPIOG       ((uint8_t)0x06)
#define EXTI_PortSourceGPIOH       ((uint8_t)0x07)
#define EXTI_PortSourceGPIOI       ((uint8_t)0x08)
#define EXTI_PortSourceGPIOJ       ((uint8_t)0x09)
#define EXTI_PortSourceGPIOK       ((uint8_t)0x0A)

#define IS_EXTI_PORT_SOURCE(PORTSOURCE) (((PORTSOURCE) == EXTI_PortSourceGPIOA) || \
                                         ((PORTSOURCE) == EXTI_PortSourceGPIOB) || \
                                         ((PORTSOURCE) == EXTI_PortSourceGPIOC) || \
                                         ((PORTSOURCE) == EXTI_PortSourceGPIOD) || \
                                         ((PORTSOURCE) == EXTI_PortSourceGPIOE) || \
                                         ((PORTSOURCE) == EXTI_PortSourceGPIOF) || \
                                         ((PORTSOURCE) == EXTI_PortSourceGPIOG) || \
                                         ((PORTSOURCE) == EXTI_PortSourceGPIOH) || \
                                         ((PORTSOURCE) == EXTI_PortSourceGPIOI) || \
                                         ((PORTSOURCE) == EXTI_PortSourceGPIOJ) || \
                                         ((PORTSOURCE) == EXTI_PortSourceGPIOK))

/**
  * @}
  */


/** @defgroup SYSCFG_EXTI_Pin_Sources SYSCFG_EXTI_Pin_Sources
  * @{
  */
#define EXTI_PinSource0            ((uint8_t)0x00)
#define EXTI_PinSource1            ((uint8_t)0x01)
#define EXTI_PinSource2            ((uint8_t)0x02)
#define EXTI_PinSource3            ((uint8_t)0x03)
#define EXTI_PinSource4            ((uint8_t)0x04)
#define EXTI_PinSource5            ((uint8_t)0x05)
#define EXTI_PinSource6            ((uint8_t)0x06)
#define EXTI_PinSource7            ((uint8_t)0x07)
#define EXTI_PinSource8            ((uint8_t)0x08)
#define EXTI_PinSource9            ((uint8_t)0x09)
#define EXTI_PinSource10           ((uint8_t)0x0A)
#define EXTI_PinSource11           ((uint8_t)0x0B)
#define EXTI_PinSource12           ((uint8_t)0x0C)
#define EXTI_PinSource13           ((uint8_t)0x0D)
#define EXTI_PinSource14           ((uint8_t)0x0E)
#define EXTI_PinSource15           ((uint8_t)0x0F)
#define IS_EXTI_PIN_SOURCE(PINSOURCE) (((PINSOURCE) == EXTI_PinSource0)  || \
                                       ((PINSOURCE) == EXTI_PinSource1)  || \
                                       ((PINSOURCE) == EXTI_PinSource2)  || \
                                       ((PINSOURCE) == EXTI_PinSource3)  || \
                                       ((PINSOURCE) == EXTI_PinSource4)  || \
                                       ((PINSOURCE) == EXTI_PinSource5)  || \
                                       ((PINSOURCE) == EXTI_PinSource6)  || \
                                       ((PINSOURCE) == EXTI_PinSource7)  || \
                                       ((PINSOURCE) == EXTI_PinSource8)  || \
                                       ((PINSOURCE) == EXTI_PinSource9)  || \
                                       ((PINSOURCE) == EXTI_PinSource10) || \
                                       ((PINSOURCE) == EXTI_PinSource11) || \
                                       ((PINSOURCE) == EXTI_PinSource12) || \
                                       ((PINSOURCE) == EXTI_PinSource13) || \
                                       ((PINSOURCE) == EXTI_PinSource14) || \
                                       ((PINSOURCE) == EXTI_PinSource15))
/**
  * @}
  */


/** @defgroup SYSCFG_Memory_Remap_Config SYSCFG_Memory_Remap_Config
  * @{
  */
#define SYSCFG_MemoryRemap_Flash       ((uint8_t)0x00)
#define SYSCFG_MemoryRemap_SystemFlash ((uint8_t)0x01)
#define SYSCFG_MemoryRemap_FSMC        ((uint8_t)0x02)
#define SYSCFG_MemoryRemap_SRAM        ((uint8_t)0x03)

#define IS_SYSCFG_MEMORY_REMAP_CONFING(REMAP) (((REMAP) == SYSCFG_MemoryRemap_Flash)       || \
                                               ((REMAP) == SYSCFG_MemoryRemap_SystemFlash) || \
                                               ((REMAP) == SYSCFG_MemoryRemap_SRAM)        || \
                                               ((REMAP) == SYSCFG_MemoryRemap_FSMC))
/**
  * @}
  */

/** @defgroup SYSCFG_Break_Config SYSCFG_Break_Config
  * @{
  */
#define SYSCFG_Break_SRAM_PARITY     SYSCFG_CFGR2_SRAM_PARITY_LOCK
#define SYSCFG_Break_PVD             SYSCFG_CFGR2_PVDL
#define SYSCFG_Break_HardFault       SYSCFG_CFGR2_CLL

#define IS_SYSCFG_LOCK_CONFIG(BREAK) (((BREAK) == SYSCFG_CFGR2_SRAM_PARITY_LOCK)       || \
                                      ((BREAK) == SYSCFG_Break_PVD)                    || \
                                      ((BREAK) == SYSCFG_Break_HardFault))
/**
  * @}
  */


/** @defgroup SYSCFG_ETHERNET_Media_Interface SYSCFG_ETHERNET_Media_Interface
  * @{
  */
#define SYSCFG_ETH_MediaInterface_MII    ((uint32_t)0x00000000)
#define SYSCFG_ETH_MediaInterface_RMII   ((uint32_t)0x00000001)

#define IS_SYSCFG_ETH_MEDIA_INTERFACE(INTERFACE) (((INTERFACE) == SYSCFG_ETH_MediaInterface_MII) || \
                                                 ((INTERFACE) == SYSCFG_ETH_MediaInterface_RMII))
/**
  * @}
  */

/** @defgroup SYSCFG_TIM5_CH4_IN_RMP_Config SYSCFG_TIM5_CH4_IN_RMP_Config
  * @{
  */
#define SYSCFG_TIM5_CH4_IN_HSI         ((uint32_t)0x01)
#define SYSCFG_TIM5_CH4_IN_GPIO        ((uint8_t)0x00)

#define SYSCFG_TIM5_CH4_IN_RMP_CONFING(REMAP) (((REMAP) == SYSCFG_TIM5_CH4_IN_HSI)       || \
                                               ((REMAP) == SYSCFG_TIM5_CH4_IN_GPIO))
/**
  * @}
  */

/** @defgroup SYSCFG_TRACE_CLK_Config SYSCFG_TRACE_CLK_Config
  * @{
  */
#define SYSCFG_TRACE_CLK_90_DG_0_NS         ((uint32_t)0x00)
#define SYSCFG_TRACE_CLK_0_DG_0_NS          ((uint32_t)0x01)
#define SYSCFG_TRACE_CLK_90_DG_1P6_NS       ((uint32_t)0x02)
#define SYSCFG_TRACE_CLK_90_DG_4_NS       ((uint32_t)0x03)

#define SYSCFG_TRACE_CLK_CONFING(ClkCfg) (((ClkCfg) == SYSCFG_TRACE_CLK_90_DG_0_NS)       || \
                                          ((ClkCfg) == SYSCFG_TRACE_CLK_0_DG_0_NS)       || \
                                          ((ClkCfg) == SYSCFG_TRACE_CLK_90_DG_1P6_NS)       || \
                                          ((ClkCfg) == SYSCFG_TRACE_CLK_90_DG_4_NS))
/**
  * @}
  */

/**
  * @}
  */

/**
  * @}
  */

/* Exported macro ------------------------------------------------------------*/
/* Exported functions --------------------------------------------------------*/

void SYSCFG_DeInit(void);
void SYSCFG_MemoryRemapConfig(uint8_t SYSCFG_MemoryRemap);
void SYSCFG_EXTILineConfig(uint8_t EXTI_PortSourceGPIOx, uint8_t EXTI_PinSourcex);
void SYSCFG_ETHMediaInterfaceConfig(uint32_t SYSCFG_ETH_MediaInterface);
void SYSCFG_BreakConfig(uint32_t SYSCFG_Break);

FlagStatus SYSCFG_GetSRAMParityErrFlag(void);
void SYSCFG_ClearSRAMParityErrFlag(void);
void SYSCFG_SelectTim5Ch4In(uint32_t ClkSource);
void SYSCFG_PLLExtDivCmd(FunctionalState NewState);
void SYSCFG_PLLCfgCmd(FunctionalState NewState);
void SYSCFG_AHBL1BridgeCmd(FunctionalState NewState);
void SYSCFG_AHBL3BridgeCmd(FunctionalState NewState);
void SYSCFG_SbusCacheCmd(FunctionalState NewState);
void SYSCFG_DbusCacheCmd(FunctionalState NewState);
void SYSCFG_SetTraceClk(uint32_t TraceClk);
void SYSCFG_HashCircDoneCmd(FunctionalState NewState);
void SYSCFG_SpiI2sCircDoneCmd(FunctionalState NewState);
void SYSCFG_I2cCircDoneCmd(FunctionalState NewState);
void SYSCFG_ADCStopOverSelCmd(FunctionalState NewState);
void SYSCFG_ADCJdiscenDnumSelCmd(FunctionalState NewState);
void SYSCFG_ADCDiscenEocSelNCmd(FunctionalState NewState);
#ifdef __cplusplus
}
#endif

#endif /*__HK32F4XX_SYSCFG_H */
