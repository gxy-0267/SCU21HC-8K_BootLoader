/*******************************************************************************
* @copyright: Shenzhen Hangshun Chip Technology R&D Co., Ltd
* @filename:  hk32f4xx_crc.c
* @brief:     CRC init and functions configure
* @author:    AE Team
* @version:   V1.0.0/2024-04-18
*             1.Initial version
* @log:
*******************************************************************************/


/* Includes ------------------------------------------------------------------*/
#include "hk32f4xx_crc.h"

/** @addtogroup HK32F4xx_StdPeriph_Driver
  * @{
  */

/** @defgroup CRC CRC
  * @brief CRC driver modules
  * @{
  */

/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
/* Private macro -------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
/* Private function prototypes -----------------------------------------------*/
/* Private functions ---------------------------------------------------------*/

/** @defgroup CRC_Private_Functions CRC_Private_Functions
  * @{
  */

/**
  * @brief  Resets the CRC Data register (DR).
  * @retval None
  */
void CRC_ResetDR(void)
{
    /* Reset CRC generator */
    CRC->CR |= CRC_CR_RESET;
}

/**
  * @brief  Computes the 32-bit CRC of a given data word(32-bit).
  * @param  Data: data word(32-bit) to compute its CRC
  * @retval 32-bit CRC
  */
uint32_t CRC_CalcCRC(uint32_t Data)
{
    CRC->DR = Data;

    return (CRC->DR);
}

/**
  * @brief  Computes the 32-bit CRC of a given buffer of data word(32-bit).
  * @param  pBuffer: pointer to the buffer containing the data to be computed
  * @param  BufferLength: length of the buffer to be computed
  * @retval 32-bit CRC
  */
uint32_t CRC_CalcBlockCRC(uint32_t pBuffer[], uint32_t BufferLength)
{
    uint32_t index = 0;

    for (index = 0; index < BufferLength; index++)
    {
        CRC->DR = pBuffer[index];
    }

    return (CRC->DR);
}

/**
  * @brief  Returns the current CRC value.
  * @retval 32-bit CRC
  */
uint32_t CRC_GetCRC(void)
{
    return (CRC->DR);
}

/**
  * @brief  Stores a 8-bit data in the Independent Data(ID) register.
  * @param  IDValue: 8-bit value to be stored in the ID register
  * @retval None
  */
void CRC_SetIDRegister(uint8_t IDValue)
{
    CRC->IDR = IDValue;
}

/**
  * @brief  Returns the 8-bit data stored in the Independent Data(ID) register
  * @retval 8-bit value of the ID register
  */
uint8_t CRC_GetIDRegister(void)
{
    return (CRC->IDR);
}

/**
  * @brief  Configuration polynomial .
  * @param  PolySize: Polynomial size.
  *            @arg CRC_Polynomial_Size32: 32bits
  *            @arg CRC_Polynomial_Size16: 16bits
  *            @arg CRC_Polynomial_Size8:  8bits
  *            @arg CRC_Polynomial_Size7:  7bits
  * @param  Polynomial: Polynomial program.
  * @retval None
  */
void CRC_PolynomialConfig(uint32_t PolySize, uint32_t Polynomial)
{
    /* Check the parameters */
    assert_param(IS_CRC_Polynomial_Size(PolySize));
    assert_param(IS_CRC_Polynomial_Program(Polynomial));

    CRC->CR &= ~CRC_CR_POLYSIZE;
    CRC->CR |= PolySize;
    /*Polynomial keep pace with Polysize */
    CRC->POL = Polynomial;
}

/**
  * @brief  Configuration CRC input and output data revert.
  * @param  InputDataRevert: Input data revert.
  *            @arg CRC_InputData_NoRevert: No revert
  *            @arg CRC_InputData_RevertBit: Revert bit
  *            @arg CRC_InputData_RevertHalfword:  Revert halfword
  *            @arg CRC_InputData_RevertWord:  Revert word
  * @param  OutputDataRevert: Output data revert.
  *            @arg CRC_OutputData_NoRevert: No revert
  *            @arg CRC_OutputData_Revert: Revert
  * @retval None
  */
void CRC_InputOutputDataRevertConfig(uint32_t InputDataRevert, uint32_t OutputDataRevert)
{
    /* Check the parameters */
    assert_param(IS_CRC_InputData_Revert(InputDataRevert));
    assert_param(IS_CRC_OutputData_Revert(OutputDataRevert));

    CRC->CR &= ~((uint32_t)0x07 << 5);
    CRC->CR |= (InputDataRevert | OutputDataRevert);

}


/**
  * @brief  Write INIT register.
  * @param  INITValue: 32-bit value to be writed in the INIT register
  * @retval None
  */
void CRC_SetInitialValueRegister(uint32_t INITValue)
{
    CRC->INIT = INITValue;
}

/**
  * @brief  Read INIT register
  * @retval 32-bit value of the INIT register
  */
uint32_t CRC_GetInitialValueRegister(void)
{
    return (CRC->INIT);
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

