/*******************************************************************************
* @copyright: Shenzhen Hangshun Chip Technology R&D Co., Ltd
* @filename:  hk32f4xx_syscfg.c
* @brief:     This file provides firmware functions to manage the SYSCFG
*             peripheral.
* @author:    AE Team
* @version:   V1.0.0/2024-04-15
*             1.Initial version
* @log:
*******************************************************************************/


/* Includes ------------------------------------------------------------------*/
#include "hk32f4xx_syscfg.h"
//#include "hk32f4xx_rcc.h"
/*
 @verbatim

 ===============================================================================
                     ##### How to use this driver #####
 ===============================================================================
    [..] This driver provides functions for:

       (#) Remapping the memory accessible in the code area using SYSCFG_MemoryRemapConfig()

       (#) Swapping the internal flash Bank1 and Bank2 this features is only visible for
           HK32F42xxx/43xxx devices Devices.

       (#) Manage the EXTI lines connection to the GPIOs using SYSCFG_EXTILineConfig()

       (#) Select the ETHERNET media interface (RMII/RII) using SYSCFG_ETH_MediaInterfaceConfig()

       -@- SYSCFG APB clock must be enabled to get write access to SYSCFG registers,
           using RCC_APB2PeriphClockCmd(RCC_APB2Periph_SYSCFG, ENABLE);

 @endverbatim
  */

/** @addtogroup HK32F4xx_StdPeriph_Driver
  * @{
  */

/** @defgroup SYSCFG SYSCFG
  * @brief SYSCFG driver modules
  * @{
  */

/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
/** @defgroup SYSCFG_Private_Constants SYSCFG_Private_Constants
  * @{
  */
/* ------------ RCC registers bit address in the alias region ----------- */
#define SYSCFG_OFFSET             (SYSCFG_BASE - PERIPH_BASE)
/* ---  MEMRMP Register ---*/
/* Alias word address of UFB_MODE bit */
#define MEMRMP_OFFSET             SYSCFG_OFFSET
#define UFB_MODE_BitNumber        ((uint8_t)0x8)
#define UFB_MODE_BB               (PERIPH_BB_BASE + (MEMRMP_OFFSET * 32) + (UFB_MODE_BitNumber * 4))

/* ---  PMC Register ---*/
/* Alias word address of  bit */
#define PMC_OFFSET                (SYSCFG_OFFSET + 0x04)
#define MII_RMII_SEL_BitNumber    ((uint8_t)0x17)
#define PMC_MII_RMII_SEL_BB       (PERIPH_BB_BASE + (PMC_OFFSET * 32) + (MII_RMII_SEL_BitNumber * 4))

/* ---  CFGR2 Register ---*/
/* Alias word address of CLL bit */
#define CFGR2_OFFSET              (SYSCFG_OFFSET + 0x1C)

/* Alias word address of SRAM_PEF bit */
#define SRAM_PEF_BitNumber        ((uint8_t)0x08)
#define SRAM_PEF_BB               (PERIPH_BB_BASE + (CFGR2_OFFSET * 32) + (SRAM_PEF_BitNumber * 4))

/* ---  CFGR3 Register ---*/
#define CFGR3_OFFSET                (SYSCFG_OFFSET + 0x34)

/* Alias word address of TIM5_CH4_RMP bit */
#define TIM5_CH4_RMP_NUMBER         ((uint8_t)0x0)
#define TIM5_CH4_RMP_BB             (uint32_t)(PERIPH_BB_BASE + (CFGR3_OFFSET * 32) + (TIM5_CH4_RMP_NUMBER * 4))

/* Alias word address of PLL_EXT_DIV_EN bit */
#define PLL_EXT_DIV_EN_NUMBER         ((uint8_t)0x1)
#define PLL_EXT_DIV_EN_BB             (uint32_t)(PERIPH_BB_BASE + (CFGR3_OFFSET * 32) + (PLL_EXT_DIV_EN_NUMBER * 4))

/* Alias word address of PLL_EXT_DIV_EN bit */
#define PLLCFG_EN_NUMBER         ((uint8_t)0x8)
#define PLLCFG_EN_BB             (uint32_t)(PERIPH_BB_BASE + (CFGR3_OFFSET * 32) + (PLLCFG_EN_NUMBER * 4))

/* Alias word address of AHBL1_TIMOPT_EN bit */
#define AHBL1_TIMOPT_EN_NUMBER         ((uint8_t)18)
#define AHBL1_TIMOPT_EN_BB             (uint32_t)(PERIPH_BB_BASE + (CFGR3_OFFSET * 32) + (AHBL1_TIMOPT_EN_NUMBER * 4))

/* Alias word address of AHBL3_TIMOPT_EN bit */
#define AHBL3_TIMOPT_EN_NUMBER         ((uint8_t)19)
#define AHBL3_TIMOPT_EN_BB             (uint32_t)(PERIPH_BB_BASE + (CFGR3_OFFSET * 32) + (AHBL3_TIMOPT_EN_NUMBER * 4))

/* Alias word address of SBUS_CACHE_EN bit */
#define SBUS_CACHE_EN_NUMBER         ((uint8_t)20)
#define SBUS_CACHE_EN_BB             (uint32_t)(PERIPH_BB_BASE + (CFGR3_OFFSET * 32) + (SBUS_CACHE_EN_NUMBER * 4))

/* Alias word address of DBUS_CACHE_EN bit */
#define DBUS_CACHE_EN_NUMBER         ((uint8_t)21)
#define DBUS_CACHE_EN_BB             (uint32_t)(PERIPH_BB_BASE + (CFGR3_OFFSET * 32) + (DBUS_CACHE_EN_NUMBER * 4))

#define SYSCFG_BB_FLAG_1        ((uint32_t)0x1)

/* ---  SYSOPT Register ---*/
#define SYSOPT_OFFSET                (SYSCFG_OFFSET + 0x40)

/* Alias word address of HASH_CIRC_DONE_EN bit */
#define HASH_CIRC_DONE_EN_NUMBER         ((uint8_t)18)
#define HASH_CIRC_DONE_EN_BB             (uint32_t)(PERIPH_BB_BASE + (SYSOPT_OFFSET * 32) + (HASH_CIRC_DONE_EN_NUMBER * 4))

/* Alias word address of SPI_I2S_CIRC_DONE_EN bit */
#define SPI_I2S_CIRC_DONE_EN_NUMBER         ((uint8_t)17)
#define SPI_I2S_CIRC_DONE_EN_BB             (uint32_t)(PERIPH_BB_BASE + (SYSOPT_OFFSET * 32) + (SPI_I2S_CIRC_DONE_EN_NUMBER * 4))

/* Alias word address of I2C_CIRC_DONE_EN bit */
#define I2C_CIRC_DONE_EN_NUMBER         ((uint8_t)16)
#define I2C_CIRC_DONE_EN_BB             (uint32_t)(PERIPH_BB_BASE + (SYSOPT_OFFSET * 32) + (I2C_CIRC_DONE_EN_NUMBER * 4))


/* Alias word address of ADC_STOP_OVR_SEL bit */
#define ADC_STOP_OVR_SEL_NUMBER         ((uint8_t)3)
#define ADC_STOP_OVR_SEL_BB             (uint32_t)(PERIPH_BB_BASE + (SYSOPT_OFFSET * 32) + (ADC_STOP_OVR_SEL_NUMBER * 4))

/* Alias word address of ADC_JDISCEN_DNUM_SEL bit */
#define ADC_JDISCEN_DNUM_SEL_NUMBER         ((uint8_t)2)
#define ADC_JDISCEN_DNUM_SEL_BB             (uint32_t)(PERIPH_BB_BASE + (SYSOPT_OFFSET * 32) + (ADC_JDISCEN_DNUM_SEL_NUMBER * 4))

/* Alias word address of ADC_DISCEN_EOC_SEL_N bit */
#define ADC_DISCEN_EOC_SEL_N_NUMBER         ((uint8_t)1)
#define ADC_DISCEN_EOC_SEL_N_BB             (uint32_t)(PERIPH_BB_BASE + (SYSOPT_OFFSET * 32) + (ADC_DISCEN_EOC_SEL_N_NUMBER * 4))

/**
  * @}
  */
/* Private macro -------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
/* Private function prototypes -----------------------------------------------*/
/* Private functions ---------------------------------------------------------*/

/** @defgroup SYSCFG_Private_Functions SYSCFG_Private_Functions
  * @{
  */

/**
  * @brief  Deinitializes the Alternate Functions (remap and EXTI configuration)
  *         registers to their default reset values.
  * @retval None
  */
void SYSCFG_DeInit(void)
{
    RCC_APB2PeriphResetCmd(RCC_APB2Periph_SYSCFG, ENABLE);
    RCC_APB2PeriphResetCmd(RCC_APB2Periph_SYSCFG, DISABLE);
}

/**
  * @brief  Changes the mapping of the specified pin.
  * @param  SYSCFG_MemoryRemap: selects the memory remapping.
  *         This parameter can be one of the following values:
  *            @arg SYSCFG_MemoryRemap_Flash:       Main Flash memory mapped at 0x00000000
  *            @arg SYSCFG_MemoryRemap_SystemFlash: System Flash memory mapped at 0x00000000
  *            @arg SYSCFG_MemoryRemap_FSMC:        FSMC (Bank1 (NOR/PSRAM 1 and 2) mapped at 0x00000000
  *            @arg SYSCFG_MemoryRemap_SRAM:        Embedded SRAM (112kB) mapped at 0x00000000
  * @retval None
  */
void SYSCFG_MemoryRemapConfig(uint8_t SYSCFG_MemoryRemap)
{
    /* Check the parameters */
    assert_param(IS_SYSCFG_MEMORY_REMAP_CONFING(SYSCFG_MemoryRemap));

    SYSCFG->MEMRMP = SYSCFG_MemoryRemap;
}

/**
  * @brief  Selects the ETHERNET media interface
  * @param  SYSCFG_ETH_MediaInterface: specifies the Media Interface mode.
  *         This parameter can be one of the following values:
  *            @arg SYSCFG_ETH_MediaInterface_MII: MII mode selected
  *            @arg SYSCFG_ETH_MediaInterface_RMII: RMII mode selected
  * @retval None
  */
void SYSCFG_ETHMediaInterfaceConfig(uint32_t SYSCFG_ETH_MediaInterface)
{
    assert_param(IS_SYSCFG_ETH_MEDIA_INTERFACE(SYSCFG_ETH_MediaInterface));

    /* Configure MII_RMII selection bit */
    *(__IO uint32_t *) PMC_MII_RMII_SEL_BB = SYSCFG_ETH_MediaInterface;
}

/**
  * @brief  Selects the GPIO pin used as EXTI Line.
  * @param  EXTI_PortSourceGPIOx : selects the GPIO port to be used as source for
  *         EXTI lines where x can be (A..I).
  * @param  EXTI_PinSourcex: specifies the EXTI line to be configured.
  *         This parameter can be EXTI_PinSourcex where x can be (0..15, except
  *         for EXTI_PortSourceGPIOI x can be (0..11).
  * @retval None
  */
void SYSCFG_EXTILineConfig(uint8_t EXTI_PortSourceGPIOx, uint8_t EXTI_PinSourcex)
{
    uint32_t tmp = 0x00;
    __IO uint32_t *p_Addr;

    /* Check the parameters */
    assert_param(IS_EXTI_PORT_SOURCE(EXTI_PortSourceGPIOx));
    assert_param(IS_EXTI_PIN_SOURCE(EXTI_PinSourcex));

    p_Addr = &(SYSCFG->EXTICR1);

    p_Addr += (EXTI_PinSourcex >> 0x02);
    tmp = ((uint32_t)0x0F) << (0x04 * (EXTI_PinSourcex & (uint8_t)0x03));
    *p_Addr &= ~tmp;
    *p_Addr |= (((uint32_t)EXTI_PortSourceGPIOx) << (0x04 * (EXTI_PinSourcex & (uint8_t)0x03)));
}

/**
  * @brief  Connects the selected parameter to the break input of TIM1.
  * @note   The selected configuration is locked and can be unlocked by system reset
  * @param  SYSCFG_Break: selects the configuration to be connected to break
  *         input of TIM1
  *         This parameter can be any combination of the following values:
  *            @arg SYSCFG_Break_SRAM_PARITY: Sram parity error is connected to the break input of TIM1/8.
  *            @arg SYSCFG_Break_PVD: PVD interrupt is connected to the break input of TIM1/8.
  *            @arg SYSCFG_Break_HardFault: Lockup output of CortexM4 is connected to the break input of TIM1/8.
  * @retval None
  */
void SYSCFG_BreakConfig(uint32_t SYSCFG_Break)
{
    /* Check the parameter */
    assert_param(IS_SYSCFG_LOCK_CONFIG(SYSCFG_Break));

    SYSCFG->CFGR2 |= (uint32_t) SYSCFG_Break;
}


/**
  * @brief  Checks whether the Sram parity error flag is set or not.
  * @retval The new state of PWR_FLAG (SET or RESET).
  */
FlagStatus SYSCFG_GetSRAMParityErrFlag(void)
{
    FlagStatus bitstatus = RESET;

    bitstatus = (FlagStatus)(*(__IO uint32_t *) SRAM_PEF_BB);

    /* Return the flag status */
    return bitstatus;
}

/**
  * @brief  Clears the Sram parity error flag.
  * @retval None
  */
void SYSCFG_ClearSRAMParityErrFlag(void)
{
    *(__IO uint32_t *) SRAM_PEF_BB = SYSCFG_BB_FLAG_1;
}


/**
  * @brief  Config the TIM5 channel 4 input clock source.
  * @param  ClkSource: TIM5 channel 4 input clock source.
  *         This parameter can be one of the following values:
  *            @arg SYSCFG_TIM5_CH4_IN_HSI: HSI connected to TIM5 channel 4 input.
  *            @arg SYSCFG_TIM5_CH4_IN_GPIO: GPIO connected to TIM5 channel 4 input.
  * @retval None
  */
void SYSCFG_SelectTim5Ch4In(uint32_t ClkSource)
{
    /* Check the parameters */
    assert_param(SYSCFG_TIM5_CH4_IN_RMP_CONFING(ClkSource));

    *(__IO uint32_t *) TIM5_CH4_RMP_BB = ClkSource;
}


/**
  * @brief  Enables or disables the PLL externtion Division functionality.
  * @param  NewState: new state of the PLL externtion Division functionality.
  *         This parameter can be: ENABLE or DISABLE.
  * @retval None
  */
void SYSCFG_PLLExtDivCmd(FunctionalState NewState)
{
    /* Check the parameters */
    assert_param(IS_FUNCTIONAL_STATE(NewState));

    *(__IO uint32_t *) PLL_EXT_DIV_EN_BB = (uint32_t)NewState;
}

/**
  * @brief  Enables or disables the PLL configuration functionality.
  * @param  NewState: new state of the PLL configuration functionality.
  *         This parameter can be: ENABLE or DISABLE.
  * @retval None
  */
void SYSCFG_PLLCfgCmd(FunctionalState NewState)
{
    /* Check the parameters */
    assert_param(IS_FUNCTIONAL_STATE(NewState));

    *(__IO uint32_t *) PLLCFG_EN_BB = (uint32_t)NewState;
}

/**
  * @brief  Enables or disables the AHBL1  bridge functionality.
  * @param  NewState: new state of the AHBL1  bridge functionality.
  *         This parameter can be: ENABLE or DISABLE.
  * @retval None
  */
void SYSCFG_AHBL1BridgeCmd(FunctionalState NewState)
{
    /* Check the parameters */
    assert_param(IS_FUNCTIONAL_STATE(NewState));

    *(__IO uint32_t *) AHBL1_TIMOPT_EN_BB = (uint32_t)NewState;
}

/**
  * @brief  Enables or disables the AHBL3  bridge functionality.
  * @param  NewState: new state of the AHBL3  bridge functionality.
  *         This parameter can be: ENABLE or DISABLE.
  * @retval None
  */
void SYSCFG_AHBL3BridgeCmd(FunctionalState NewState)
{
    /* Check the parameters */
    assert_param(IS_FUNCTIONAL_STATE(NewState));

    *(__IO uint32_t *) AHBL3_TIMOPT_EN_BB = (uint32_t)NewState;
}

/**
  * @brief  Enables or disables the SBus cache functionality.
  * @param  NewState: new state of the SBus cache functionality.
  *         This parameter can be: ENABLE or DISABLE.
  * @retval None
  */
void SYSCFG_SbusCacheCmd(FunctionalState NewState)
{
    /* Check the parameters */
    assert_param(IS_FUNCTIONAL_STATE(NewState));

    *(__IO uint32_t *) SBUS_CACHE_EN_BB = (uint32_t)NewState;
}

/**
  * @brief  Enables or disables the DBus cache functionality.
  * @param  NewState: new state of the DBus cache functionality.
  *         This parameter can be: ENABLE or DISABLE.
  * @retval None
  */
void SYSCFG_DbusCacheCmd(FunctionalState NewState)
{
    /* Check the parameters */
    assert_param(IS_FUNCTIONAL_STATE(NewState));

    *(__IO uint32_t *) DBUS_CACHE_EN_BB = (uint32_t)NewState;
}

/**
  * @brief  set the trace clock.
  * @param  TraceClk: track clock feature.
  *         This parameter can be one of the following values:
  *            @arg SYSCFG_TRACE_CLK_90_DG_0_NS: 90 degree shift to sysclk.
  *            @arg SYSCFG_TRACE_CLK_0_DG_0_NS: same to sysclk.
  *            @arg SYSCFG_TRACE_CLK_90_DG_1P6_NS: 90 degree shift and 1.6 ns delay to sysclk.
  *            @arg SYSCFG_TRACE_CLK_90_DG_4_NS: 90 degree shift and 4 ns delay to sysclk.
  * @retval None
  */
void SYSCFG_SetTraceClk(uint32_t TraceClk)
{
    uint32_t temp;

    /* Check the parameters */
    assert_param(SYSCFG_TRACE_CLK_CONFING(TraceClk));

    temp = SYSCFG->CFGR3;

    temp &= (~SYSCFG_CFGR3_TRACECLK_OUTSEL_Mask);

    temp |=  TraceClk;

    SYSCFG->CFGR3 = temp;
}

/**
  * @brief  Enables or disables the HASH_CIRC_DONE functionality.
  * @param  NewState: new state of the HASH_CIRC_DONE functionality.
  *         This parameter can be: ENABLE or DISABLE.
  * @retval None
  */
void SYSCFG_HashCircDoneCmd(FunctionalState NewState)
{
    /* Check the parameters */
    assert_param(IS_FUNCTIONAL_STATE(NewState));

    *(__IO uint32_t *) HASH_CIRC_DONE_EN_BB = (uint32_t)NewState;
}

/**
  * @brief  Enables or disables the SPI_I2S_CIRC_DONE functionality.
  * @param  NewState: new state of the SPI_I2S_CIRC_DONE functionality.
  *         This parameter can be: ENABLE or DISABLE.
  * @retval None
  */
void SYSCFG_SpiI2sCircDoneCmd(FunctionalState NewState)
{
    /* Check the parameters */
    assert_param(IS_FUNCTIONAL_STATE(NewState));

    *(__IO uint32_t *) SPI_I2S_CIRC_DONE_EN_BB = (uint32_t)NewState;
}


/**
  * @brief  Enables or disables the I2C_CIRC_DONE functionality.
  * @param  NewState: new state of the I2C_CIRC_DONE functionality.
  *         This parameter can be: ENABLE or DISABLE.
  * @retval None
  */
void SYSCFG_I2cCircDoneCmd(FunctionalState NewState)
{
    /* Check the parameters */
    assert_param(IS_FUNCTIONAL_STATE(NewState));

    *(__IO uint32_t *) I2C_CIRC_DONE_EN_BB = (uint32_t)NewState;
}


/**
  * @brief  Enables or disables the ADC_STOP_OVR_SEL functionality.
  * @param  NewState: new state of the ADC_STOP_OVR_SEL functionality.
  *         This parameter can be: ENABLE or DISABLE.
  * @retval None
  */
void SYSCFG_ADCStopOverSelCmd(FunctionalState NewState)
{
    /* Check the parameters */
    assert_param(IS_FUNCTIONAL_STATE(NewState));

    *(__IO uint32_t *) ADC_STOP_OVR_SEL_BB = (uint32_t)NewState;
}

/**
  * @brief  Enables or disables the ADC_JDISCEN_DNUM_SEL functionality.
  * @param  NewState: new state of the ADC_JDISCEN_DNUM_SEL functionality.
  *         This parameter can be: ENABLE or DISABLE.
  * @retval None
  */
void SYSCFG_ADCJdiscenDnumSelCmd(FunctionalState NewState)
{
    /* Check the parameters */
    assert_param(IS_FUNCTIONAL_STATE(NewState));

    *(__IO uint32_t *) ADC_JDISCEN_DNUM_SEL_BB = (uint32_t)NewState;
}

/**
  * @brief  Enables or disables the ADC_DISCEN_EOC_SEL_N functionality.
  * @param  NewState: new state of the ADC_DISCEN_EOC_SEL_N functionality.
  *         This parameter can be: ENABLE or DISABLE.
  * @retval None
  */
void SYSCFG_ADCDiscenEocSelNCmd(FunctionalState NewState)
{
    /* Check the parameters */
    assert_param(IS_FUNCTIONAL_STATE(NewState));

    *(__IO uint32_t *) ADC_DISCEN_EOC_SEL_N_BB = (uint32_t)NewState;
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

