/*******************************************************************************
* @copyright: Shenzhen Hangshun Chip Technology R&D Co., Ltd
* @filename:  hk32f4xx_pwr.h
* @brief:     This file provides firmware functions to manage the following
*             functionalities of the PWR peripheral:
*             + lower power mode management
*             + flags management
* @author:    AE Team
*******************************************************************************/


/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __HK32F4XX_PWR_H
#define __HK32F4XX_PWR_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "hk32f4xx.h"

/** @addtogroup PWR
  * @{
  */

/* Exported types ------------------------------------------------------------*/
/* Exported constants --------------------------------------------------------*/

/** @defgroup PWR_Exported_Constants PWR_Exported_Constants
  * @{
  */

/** @defgroup PWR_PVD_detection_level PWR_PVD_detection_level
  * @{
  */
#define PWR_PVDLevel_0                  ((uint32_t)0 << PWR_CR_PLS_Pos)
#define PWR_PVDLevel_1                  ((uint32_t)1 << PWR_CR_PLS_Pos)
#define PWR_PVDLevel_2                  ((uint32_t)2 << PWR_CR_PLS_Pos)
#define PWR_PVDLevel_3                  ((uint32_t)3 << PWR_CR_PLS_Pos)
#define PWR_PVDLevel_4                  ((uint32_t)4 << PWR_CR_PLS_Pos)
#define PWR_PVDLevel_5                  ((uint32_t)5 << PWR_CR_PLS_Pos)
#define PWR_PVDLevel_6                  ((uint32_t)6 << PWR_CR_PLS_Pos)
#define PWR_PVDLevel_7                  ((uint32_t)7 << PWR_CR_PLS_Pos)

#define IS_PWR_PVD_LEVEL(LEVEL) (((LEVEL) == PWR_PVDLevel_0) || ((LEVEL) == PWR_PVDLevel_1)|| \
                                 ((LEVEL) == PWR_PVDLevel_2) || ((LEVEL) == PWR_PVDLevel_3)|| \
                                 ((LEVEL) == PWR_PVDLevel_4) || ((LEVEL) == PWR_PVDLevel_5)|| \
                                 ((LEVEL) == PWR_PVDLevel_6) || ((LEVEL) == PWR_PVDLevel_7))
/**
  * @}
  */

/** @defgroup PWR_LVDL_level PWR_LVDL_level
  * @{
  */
#define PWR_LVDLLevel_0                  ((uint32_t)0 << PWR_LVDL_LS_Pos)
#define PWR_LVDLLevel_1                  ((uint32_t)1 << PWR_LVDL_LS_Pos)
#define PWR_LVDLLevel_2                  ((uint32_t)2 << PWR_LVDL_LS_Pos)
#define PWR_LVDLLevel_3                  ((uint32_t)3 << PWR_LVDL_LS_Pos)

#define IS_PWR_LVDL_LEVEL(LEVEL) (((LEVEL) == PWR_LVDLLevel_0) || ((LEVEL) == PWR_LVDLLevel_1)|| \
                                 ((LEVEL) == PWR_LVDLLevel_2) || ((LEVEL) == PWR_LVDLLevel_3))
/**
  * @}
  */

/** @defgroup PWR_Regulator_state_in_STOP_mode PWR_Regulator_state_in_STOP_mode
  * @{
  */
#define PWR_MainRegulator_ON                        ((uint32_t)0x00000000)
#define PWR_LowPowerRegulator_ON                    PWR_CR_LPDS

/* --- PWR_Legacy ---*/
#define PWR_Regulator_ON                            PWR_MainRegulator_ON
#define PWR_Regulator_LowPower                      PWR_LowPowerRegulator_ON

#define IS_PWR_REGULATOR(REGULATOR) (((REGULATOR) == PWR_MainRegulator_ON) || \
                                     ((REGULATOR) == PWR_LowPowerRegulator_ON))

/**
  * @}
  */


/** @defgroup PWR_Wake_Up_Pin PWR_Wake_Up_Pin
  * @{
  */
#define PWR_WakeUp_Pin1           ((uint32_t)0x00)
#define PWR_WakeUp_Pin2           ((uint32_t)0x01)
#define PWR_WakeUp_Pin3           ((uint32_t)0x02)

#define IS_PWR_WAKEUP_PIN(PIN) (((PIN) == PWR_WakeUp_Pin1) || ((PIN) == PWR_WakeUp_Pin2) || \
                                ((PIN) == PWR_WakeUp_Pin3))
/**
  * @}
  */

/** @defgroup PWR_SLEEP_mode_entry PWR_SLEEP_mode_entry
  * @{
  */
#define PWR_SLEEPEntry_WFI               ((uint8_t)0x01)
#define PWR_SLEEPEntry_WFE               ((uint8_t)0x02)

#define IS_PWR_SLEEP_ENTRY(ENTRY) (((ENTRY) == PWR_SLEEPEntry_WFI)   \
                                    || ((ENTRY) == PWR_SLEEPEntry_WFE))
/**
  * @}
  */


/** @defgroup PWR_STOP_mode_entry PWR_STOP_mode_entry
  * @{
  */
#define PWR_STOPEntry_WFI               ((uint8_t)0x01)
#define PWR_STOPEntry_WFE               ((uint8_t)0x02)
#define IS_PWR_STOP_ENTRY(ENTRY) (((ENTRY) == PWR_STOPEntry_WFI) || ((ENTRY) == PWR_STOPEntry_WFE))
/**
  * @}
  */

/** @defgroup PWR_Regulator_Voltage_Scale PWR_Regulator_Voltage_Scale
  * @{
  */
#define PWR_Regulator_Voltage_Scale1    ((uint32_t)0x0000C000)
#define PWR_Regulator_Voltage_Scale2    ((uint32_t)0x00008000)
#define PWR_Regulator_Voltage_Scale3    ((uint32_t)0x00004000)
#define IS_PWR_REGULATOR_VOLTAGE(VOLTAGE) (((VOLTAGE) == PWR_Regulator_Voltage_Scale1) || \
                                           ((VOLTAGE) == PWR_Regulator_Voltage_Scale2) || \
                                           ((VOLTAGE) == PWR_Regulator_Voltage_Scale3))
/**
  * @}
  */

/** @defgroup PWR_Flag PWR_Flag
  * @{
  */
#define PWR_FLAG_WU                     PWR_CSR_WUF
#define PWR_FLAG_SB                     PWR_CSR_SBF
#define PWR_FLAG_PVDO                   PWR_CSR_PVDO
#define PWR_FLAG_BRR                    PWR_CSR_BRR
#define PWR_FLAG_VREFINTRDY             PWR_CSR_VREFINTRDY
#define PWR_FLAG_SB_WU_SHIFT            PWR_CR_CWUF_Pos

/* --- FLAG Legacy ---*/
#define PWR_FLAG_REGRDY                  PWR_FLAG_VOSRDY

#define IS_PWR_GET_FLAG(FLAG) (((FLAG) == PWR_FLAG_WU) || ((FLAG) == PWR_FLAG_SB) || \
                               ((FLAG) == PWR_FLAG_PVDO) || ((FLAG) == PWR_FLAG_BRR) || \
                               ((FLAG) == PWR_FLAG_VREFINTRDY))


#define IS_PWR_CLEAR_FLAG(FLAG) (((FLAG) == PWR_FLAG_WU) || ((FLAG) == PWR_FLAG_SB))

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

/* Function used to set the PWR configuration to the default reset state ******/
void PWR_DeInit(void);

/* Backup Domain Access function **********************************************/
void PWR_BackupAccessCmd(FunctionalState NewState);

/* PVD configuration functions ************************************************/
void PWR_PVDLevelConfig(uint32_t PWR_PVDLevel);
void PWR_PVDCmd(FunctionalState NewState);
void PWR_LVDLLevelConfig(uint32_t PWR_LVDLLevel);
void PWR_LVDLCmd(FunctionalState NewState);

/* WakeUp pins configuration functions ****************************************/
void PWR_WakeUpPinCmd(uint32_t PWR_WakeUpPinx, FunctionalState NewState);
void PWR_RTCWakeUpCmd(FunctionalState NewState);

/* Main Regulators configuration functions *************************/
void PWR_MainRegulatorModeConfig(uint32_t PWR_Regulator_Voltage);

/* FLASH Power Down configuration functions ***********************************/
void PWR_FlashPowerDownCmd(FunctionalState NewState);

/* Low Power modes configuration functions ************************************/
void PWR_EnterSleepMode(uint8_t PWR_SleepEntry);

void PWR_EnterSTOPMode(uint32_t PWR_Regulator, uint8_t PWR_STOPEntry);
void PWR_EnterUnderDriveSTOPMode(uint32_t PWR_Regulator, uint8_t PWR_STOPEntry);
void PWR_EnterSTANDBYMode(void);

/* Flags management functions *************************************************/
FlagStatus PWR_GetFlagStatus(uint32_t PWR_FLAG);
void PWR_ClearFlag(uint32_t PWR_FLAG);

#ifdef __cplusplus
}
#endif

#endif /*__HK32F4XX_PWR_H */

