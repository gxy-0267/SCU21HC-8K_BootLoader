/*******************************************************************************
* @copyright: Shenzhen Hangshun Chip Technology R&D Co., Ltd
* @filename:  hk32f4xx_trng.c
* @brief:     This file provides all the TRNG firmware functions.
* @author:    AE Team
* @version:   V1.0.0/2024-04-28
*             1.Initial version
* @log:
*******************************************************************************/


/* Includes ------------------------------------------------------------------*/
#include "hk32f4xx_trng.h"

/** @addtogroup HK32F4xx_StdPeriph_Driver
  * @{
  */

/** @defgroup TRNG TRNG
  * @brief TRNG driver modules
  * @{
  */
/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
/* Private macro -------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
/* Private function prototypes -----------------------------------------------*/
/* Private functions ---------------------------------------------------------*/

/** @defgroup TRNG_Private_Functions TRNG_Private_Functions
  * @{
  */

/** @defgroup TRNG_Group1 Initialization and Configuration functions
 *  @brief    Initialization and Configuration functions
 *
@verbatim
 ===============================================================================
             ##### Initialization and Configuration functions #####
 ===============================================================================
 [..] This section provides functions allowing to
   (+) Initialize the TRNG peripheral
   (+) Enable or disable the TRNG peripheral

@endverbatim
  * @{
  */

/**
  * @brief  De-initializes the TRNG peripheral registers to their default reset values.
  * @retval None
  */
void TRNG_DeInit(void)
{
    /* Enable TRNG reset state */
    RCC_AHB2PeriphResetCmd(RCC_AHB2Periph_TRNG, ENABLE);
    /* Release TRNG from reset state */
    RCC_AHB2PeriphResetCmd(RCC_AHB2Periph_TRNG, DISABLE);
}

/**
  * @brief  Enables or disables the TRNG peripheral.
  * @param  NewState: new state of the TRNG peripheral.
  *         This parameter can be: ENABLE or DISABLE.
  * @retval None
  */
void TRNG_Cmd(FunctionalState NewState)
{
    /* Check the parameters */
    assert_param(IS_FUNCTIONAL_STATE(NewState));

    if (NewState != DISABLE)
    {
        /* Enable the TRNG */
        TRNG->CR |= TRNG_CR_RNGEN;
    }
    else
    {
        /* Disable the TRNG */
        TRNG->CR &= ~TRNG_CR_RNGEN;
    }
}
/**
  * @}
  */

/** @defgroup TRNG_Group2 Get 32 bit Random number function
 *  @brief    Get 32 bit Random number function
 *
@verbatim
 ===============================================================================
                 ##### Get 32 bit Random number function #####
 ===============================================================================
 [..] This section provides functions allowing to
   (+) Returns a 32-bit random number
@endverbatim
  * @{
  */
/**
  * @brief  Returns a 32-bit random number.
  * @retval 32-bit random number.
  */
uint32_t TRNG_GetRandomNumber(void)
{
    /* Return the 32 bit random number from the DR register */
    return TRNG->DR;
}

/**
  * @}
  */

/** @defgroup TRNG_Group3 Interrupts and flags management functions
 *  @brief   Interrupts and flags management functions
 *
@verbatim
 ===============================================================================
             ##### Interrupts and flags management functions #####
 ===============================================================================
 [..] This section provides functions allowing to
   (+) Enables or disables the TRNG interrupt
   (+) Checks whether the specified TRNG flag is set or not
   (+) Clears the TRNG flags
   (+) Checks whether the specified TRNG interrupt has occurred or not
   (+) Clears the TRNG interrupt pending bit
@endverbatim
  * @{
  */

/**
  * @brief  Enables or disables the TRNG interrupt.
  * @note   The TRNG provides 2 interrupt sources,
  *         - Computed data is ready event (DRDY)
  *         - Seed error Interrupt (SEI)
  *         all these interrupts sources are enabled by setting the IE bit in
  *         CR register. However, each interrupt have its specific status bit
  *         (see TRNG_GetITStatus() function) and clear bit except the DRDY event
  *         (see TRNG_ClearITPendingBit() function).
  * @param  NewState: new state of the TRNG interrupt.
  *         This parameter can be: ENABLE or DISABLE.
  * @retval None
  */
void TRNG_ITConfig(FunctionalState NewState)
{
    /* Check the parameters */
    assert_param(IS_FUNCTIONAL_STATE(NewState));

    if (NewState != DISABLE)
    {
        /* Enable the TRNG interrupt */
        TRNG->CR |= TRNG_CR_IE;
    }
    else
    {
        /* Disable the TRNG interrupt */
        TRNG->CR &= ~TRNG_CR_IE;
    }
}

/**
  * @brief  Checks whether the specified TRNG flag is set or not.
  * @param  TRNG_FLAG: specifies the TRNG flag to check.
  *         This parameter can be one of the following values:
  *            @arg TRNG_FLAG_DRDY: Data Ready flag.
  *            @arg TRNG_FLAG_SECS: Seed Error Current flag.
  * @retval The new state of TRNG_FLAG (SET or RESET).
  */
FlagStatus TRNG_GetFlagStatus(uint8_t TRNG_FLAG)
{
    FlagStatus bitstatus = RESET;
    /* Check the parameters */
    assert_param(IS_TRNG_GET_FLAG(TRNG_FLAG));

    /* Check the status of the specified TRNG flag */
    if ((TRNG->SR & TRNG_FLAG) != (uint8_t)RESET)
    {
        /* TRNG_FLAG is set */
        bitstatus = SET;
    }
    else
    {
        /* TRNG_FLAG is reset */
        bitstatus = RESET;
    }

    /* Return the TRNG_FLAG status */
    return  bitstatus;
}


/**
  * @brief  Clears the TRNG flags.
  * @param  TRNG_FLAG: specifies the flag to clear.
  *         This parameter can be any combination of the following values:
  *            @arg TRNG_FLAG_SECS: Seed Error Current flag.
  * @note   TRNG_FLAG_DRDY can not be cleared by TRNG_ClearFlag() function.
  *         This flag is cleared only by reading the Random number data (using
  *         TRNG_GetRandomNumber() function).
  * @retval None
  */
void TRNG_ClearFlag(uint8_t TRNG_FLAG)
{
    /* Check the parameters */
    assert_param(IS_TRNG_CLEAR_FLAG(TRNG_FLAG));
    /* Clear the selected TRNG flags */
    TRNG->SR = ~(uint32_t)(((uint32_t)TRNG_FLAG) << 4);
}

/**
  * @brief  Checks whether the specified TRNG interrupt has occurred or not.
  * @param  TRNG_IT: specifies the TRNG interrupt source to check.
  *         This parameter can be one of the following values:
  *            @arg TRNG_IT_SEI: Seed Error Interrupt.
  * @retval The new state of TRNG_IT (SET or RESET).
  */
ITStatus TRNG_GetITStatus(uint8_t TRNG_IT)
{
    ITStatus bitstatus = RESET;
    /* Check the parameters */
    assert_param(IS_TRNG_GET_IT(TRNG_IT));

    /* Check the status of the specified TRNG interrupt */
    if ((TRNG->SR & TRNG_IT) != (uint8_t)RESET)
    {
        /* TRNG_IT is set */
        bitstatus = SET;
    }
    else
    {
        /* TRNG_IT is reset */
        bitstatus = RESET;
    }

    /* Return the TRNG_IT status */
    return bitstatus;
}

/**
  * @brief  Clears the TRNG interrupt pending bit(s).
  * @param  TRNG_IT: specifies the TRNG interrupt pending bit(s) to clear.
  *         This parameter can be any combination of the following values:
  *            @arg TRNG_IT_SEI: Seed Error Interrupt.
  * @retval None
  */
void TRNG_ClearITPendingBit(uint8_t TRNG_IT)
{
    /* Check the parameters */
    assert_param(IS_TRNG_IT(TRNG_IT));
    /* Clear the selected TRNG interrupt pending bit */
    TRNG->SR = (uint8_t)~TRNG_IT;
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

/**
  * @}
  */

