/*******************************************************************************
* @copyright: Shenzhen Hangshun Chip Technology R&D Co., Ltd
* @filename:  hk32f4xx_crc.h
* @brief:     CRC init and functions configure
* @author:    AE Team
*******************************************************************************/


/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __HK32F4XX_CRC_H
#define __HK32F4XX_CRC_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "hk32f4xx.h"

/** @addtogroup CRC
  * @{
  */

/* Exported types ------------------------------------------------------------*/
/* Exported constants --------------------------------------------------------*/


/** @defgroup CRC_Polynomial_Size CRC_Polynomial_Size
  * @{
  */

#define CRC_Polynomial_Size32           0x0
#define CRC_Polynomial_Size16           CRC_CR_POLYSIZE_0
#define CRC_Polynomial_Size8            CRC_CR_POLYSIZE_1
#define CRC_Polynomial_Size7            (CRC_CR_POLYSIZE_0 | CRC_CR_POLYSIZE_1)

#define IS_CRC_Polynomial_Size(Size)    (((Size) == CRC_Polynomial_Size32) || \
                                        ((Size) == CRC_Polynomial_Size16) || \
                                        ((Size) == CRC_Polynomial_Size8) || \
                                        ((Size) == CRC_Polynomial_Size7))
/**
  * @}
  */

/** @defgroup CRC_Polynomial_Program CRC_Polynomial_program
  * @{
  */

#define IS_CRC_Polynomial_Program(Polynomial) (((Polynomial) >= 0x1) && ((Polynomial) <= 0xFFFFFFF))
/**
  * @}
  */

/** @defgroup CRC_InputDataRevert CRC_InputDataRevert
  * @{
  */

#define CRC_InputData_NoRevert              0x0
#define CRC_InputData_RevertBit             CRC_CR_REV_IN_0
#define CRC_InputData_RevertHalfword        CRC_CR_REV_IN_1
#define CRC_InputData_RevertWord            (CRC_CR_REV_IN_0 | CRC_CR_REV_IN_1)

#define IS_CRC_InputData_Revert(Revert)    (((Revert) == CRC_InputData_NoRevert) || \
                                            ((Revert) == CRC_InputData_RevertBit) || \
                                            ((Revert) == CRC_InputData_RevertHalfword) || \
                                            ((Revert) == CRC_InputData_RevertWord))
/**
  * @}
  */

/** @defgroup CRC_OutputDataRevert CRC_OutputDataRevert
  * @{
  */

#define CRC_OutputData_NoRevert             0x0
#define CRC_OutputData_Revert               CRC_CR_REV_OUT

#define IS_CRC_OutputData_Revert(Revert)    (((Revert) == CRC_OutputData_NoRevert) || \
                                            ((Revert) == CRC_OutputData_Revert))
/**
  * @}
  */
/* Exported macro ------------------------------------------------------------*/


/* Exported functions --------------------------------------------------------*/

void CRC_ResetDR(void);
uint32_t CRC_CalcCRC(uint32_t Data);
uint32_t CRC_CalcBlockCRC(uint32_t pBuffer[], uint32_t BufferLength);
uint32_t CRC_GetCRC(void);
void CRC_SetIDRegister(uint8_t IDValue);
uint8_t CRC_GetIDRegister(void);
void CRC_PolynomialConfig(uint32_t PolySize, uint32_t Polynomial);
void CRC_InputOutputDataRevertConfig(uint32_t InputDataRevert, uint32_t OutputDataRevert);
void CRC_SetInitialValueRegister(uint32_t INITValue);
uint32_t CRC_GetInitialValueRegister(void);

#ifdef __cplusplus
}
#endif

#endif /*__HK32F4XX_CRC_H */

/**
  * @}
  */


