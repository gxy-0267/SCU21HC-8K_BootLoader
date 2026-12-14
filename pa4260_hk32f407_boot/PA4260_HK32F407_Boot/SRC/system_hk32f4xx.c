/********************************************************************************
  * @Copyright: Shenzhen Hangshun Chip Technology R&D Co., Ltd
  * @Filename: system_hk32f4xx.h
  * @brief: CMSIS Cortex-M4 Device System Source File for HK32F4xx devices
  *         This file contains the system clock configuration
  * @Author: AE Team
  * @Version: V1.0.0/2024-04-18
  *******************************************************************************/


/* Includes ------------------------------------------------------------------*/
#include "hk32f4xx.h"

/** @addtogroup HK32F4xx_system
  * @{
  */

/** @addtogroup CMSIS CMSIS
  * @{
  */

/*******************************************************************************
*  Clock Definitions
*******************************************************************************/
#if( SYSCLK_SOURCE == SYSCLK_SRC_HSE |SYSCLK_SOURCE == SYSCLK_SRC_HSE_BYPASS)
    uint32_t SystemCoreClock         = SYSCLK_FREQ_HSE;                         /*!< System Clock Frequency (Core Clock) */
    static void SetSysClockToHSE(void);
    #elif( SYSCLK_SOURCE == SYSCLK_SRC_PLL)

    #if defined SYSCLK_HSE_PLL_FREQ_48MHz
        uint32_t SystemCoreClock         = SYSCLK_HSE_PLL_FREQ_48MHz;                /*!< System Clock Frequency (Core Clock) */
        static void SetSysClockTo48_HSE_PLL(void);
    #elif defined SYSCLK_HSE_PLL_FREQ_72MHz
        uint32_t SystemCoreClock         = SYSCLK_HSE_PLL_FREQ_72MHz;                /*!< System Clock Frequency (Core Clock) */
        static void SetSysClockTo72_HSE_PLL(void);
    #elif defined SYSCLK_HSE_PLL_FREQ_96MHz
        uint32_t SystemCoreClock         = SYSCLK_HSE_PLL_FREQ_96MHz;            /*!< System Clock Frequency (Core Clock) */
        static void SetSysClockTo96_HSE_PLL(void);
    #elif defined SYSCLK_HSE_PLL_FREQ_120MHz
        uint32_t SystemCoreClock         = SYSCLK_HSE_PLL_FREQ_120MHz;           /*!< System Clock Frequency (Core Clock) */
        static void SetSysClockTo120_HSE_PLL(void);
    #elif defined SYSCLK_HSE_PLL_FREQ_144MHz
        uint32_t SystemCoreClock         = SYSCLK_HSE_PLL_FREQ_144MHz;           /*!< System Clock Frequency (Core Clock) */
        static void SetSysClockTo144_HSE_PLL(void);
    #elif defined SYSCLK_HSE_PLL_FREQ_168MHz
        uint32_t SystemCoreClock         = SYSCLK_HSE_PLL_FREQ_168MHz;           /*!< System Clock Frequency (Core Clock) */
        static void SetSysClockTo168_HSE_PLL(void);
    #elif defined SYSCLK_HSE_PLL_FREQ_200MHz
        uint32_t SystemCoreClock         = SYSCLK_HSE_PLL_FREQ_200MHz;           /*!< System Clock Frequency (Core Clock) */
        static void SetSysClockTo200_HSE_PLL(void);
    #elif defined SYSCLK_HSI_PLL_FREQ_48MHz
        uint32_t SystemCoreClock           = SYSCLK_HSI_PLL_FREQ_48MHz;             /*!< System Clock Frequency (Core Clock) */
        static void SetSysClockTo48_HSI_PLL(void);
    #elif defined SYSCLK_HSI_PLL_FREQ_72MHz
        uint32_t SystemCoreClock           = SYSCLK_HSI_PLL_FREQ_72MHz;             /*!< System Clock Frequency (Core Clock) */
        static void SetSysClockTo72_HSI_PLL(void);
    #elif defined SYSCLK_HSI_PLL_FREQ_96MHz
        uint32_t SystemCoreClock             = SYSCLK_HSI_PLL_FREQ_96MHz;           /*!< System Clock Frequency (Core Clock) */
        static void SetSysClockTo96_HSI_PLL(void);
    #elif defined SYSCLK_HSI_PLL_FREQ_120MHz
        uint32_t SystemCoreClock             = SYSCLK_HSI_PLL_FREQ_120MHz;          /*!< System Clock Frequency (Core Clock) */
        static void SetSysClockTo120_HSI_PLL(void);
    #elif defined SYSCLK_HSI_PLL_FREQ_144MHz
        uint32_t SystemCoreClock             = SYSCLK_HSI_PLL_FREQ_144MHz;          /*!< System Clock Frequency (Core Clock) */
        static void SetSysClockTo144_HSI_PLL(void);
    #elif defined SYSCLK_HSI_PLL_FREQ_168MHz
        uint32_t SystemCoreClock             = SYSCLK_HSI_PLL_FREQ_168MHz;          /*!< System Clock Frequency (Core Clock) */
        static void SetSysClockTo168_HSI_PLL(void);
    #endif
    #elif( SYSCLK_SOURCE == SYSCLK_SRC_HSI16M)
    uint32_t SystemCoreClock         = SYSCLK_FREQ_HSI_16M;                         /*!< System Clock Frequency (Core Clock) */
    static void SetSysClockToHSI_16M(void);
    #elif( SYSCLK_SOURCE == SYSCLK_SRC_HSI64M)
    uint32_t SystemCoreClock         = SYSCLK_FREQ_HSI_64M;                     /*!< System Clock Frequency (Core Clock) */
    static void SetSysClockToHSI_64M(void);
    #elif( SYSCLK_SOURCE == SYSCLK_SRC_EXTCLK_IO)
    uint32_t SystemCoreClock         = SYSCLK_FREQ_EXTCLK;                      /*!< System Clock Frequency (Core Clock) */
    static void SetSysClockToEXTCLK(void);
    #elif( SYSCLK_SOURCE == SYSCLK_SRC_LSI)
    uint32_t SystemCoreClock         = SYSCLK_FREQ_LSI;                     /*!< System Clock Frequency (Core Clock) */
    static void SetSysClockToLSI(void);
    #elif( SYSCLK_SOURCE == SYSCLK_SRC_LSE)
    uint32_t SystemCoreClock         = SYSCLK_FREQ_LSE;                     /*!< System Clock Frequency (Core Clock) */
    static void SetSysClockToLSE(void);
#endif

/******************************************************************************/

/**
  * @}
  */

/** @addtogroup HK32F4xx_System_Private_Variables HK32F4xx_System_Private_Variables
  * @{
  */

__I uint8_t AHBPrescTable[16] = {0, 0, 0, 0, 0, 0, 0, 0, 1, 2, 3, 4, 6, 7, 8, 9};

/**
  * @}
  */

/** @addtogroup HK32F4xx_System_Private_FunctionPrototypes HK32F4xx_System_Private_FunctionPrototypes
  * @{
  */

static void SetSysClock(void);

#if defined(DATA_IN_ExtSRAM)
    static void SystemInit_ExtMemCtl(void);
#endif /* DATA_IN_ExtSRAM */

/**
  * @}
  */

/** @addtogroup HK32F4xx_System_Private_Functions HK32F4xx_System_Private_Functions
  * @{
  */

/**
  * @brief  Setup the microcontroller system
  *         Initialize the Embedded Flash Interface, the PLL and update the
  *         SystemFrequency variable.
  * @retval None
  */
void SystemInit(void)
{
    /* FPU settings ------------------------------------------------------------*/
#if (__FPU_PRESENT == 1) && (__FPU_USED == 1)
    SCB->CPACR |= ((3UL << 10 * 2) | (3UL << 11 * 2)); /* set CP10 and CP11 Full Access */
#endif
    /* Reset the RCC clock configuration to the default reset state ------------*/
    /* Set HSION bit */
    RCC->CR |= (uint32_t)0x00000001;

    /* Reset CFGR register */
    RCC->CFGR = 0x00000000;
	
//	RCC->CFGR3 &= ~(0x03 << 0);  // 清除 USBSW 位
//	RCC->CFGR3 |= (0x01 << 0);   // 设置 USBSW 为 PLL

//	RCC->CFGR3 &= ~(0x03 << 16); // 清除 USBPRE 位
//	RCC->CFGR3 |= (0x00 << 16);  // 设置 USBPRE 为不分频

    /* Reset HSEON, CSSON and PLLON bits */
    RCC->CR &= (uint32_t)0xFEF6FFFF;

    /* Reset PLLCFGR register */
    RCC->PLLCFGR = 0x24003010;

    /* Reset HSEBYP bit */
    RCC->CR &= (uint32_t)0xFFFBFFFF;

    /* Disable all interrupts */
    RCC->CIR = 0x00000000;
    
//    /* HSE wait time for stabilization setting 0xfff , RCC->HSECTL:0x400238AC;*/
//    uint32_t HSEWT = *(uint32_t *)0x400238AC;
//    HSEWT &=~((uint32_t)0x00000FFF);
//    HSEWT |= 0xfff;
//    *(uint32_t *)0x400238AC = HSEWT;

#if defined(DATA_IN_ExtSRAM)
    SystemInit_ExtMemCtl();
#endif /* DATA_IN_ExtSRAM */

    /* Configure the System clock source, PLL Multiplier and Divider factors,
       AHB/APBx prescalers and Flash settings ----------------------------------*/
    SetSysClock();

    /* Configure the Vector Table location add offset address ------------------*/
#ifdef VECT_TAB_SRAM
    SCB->VTOR = SRAM1_BASE | VECT_TAB_OFFSET; /* Vector Table Relocation in Internal SRAM */
#else
    SCB->VTOR = FLASH_BASE | VECT_TAB_OFFSET; /* Vector Table Relocation in Internal FLASH */
#endif
}

/**
  * @brief  Configures the System clock frequency, HCLK, PCLK2 and PCLK1 prescalers.
  * @retval None
  */
static void SetSysClock(void)
{
#if defined SYSCLK_FREQ_HSE
    SetSysClockToHSE();
#elif defined SYSCLK_HSE_PLL_FREQ_48MHz
    SetSysClockTo48_HSE_PLL();
#elif defined SYSCLK_HSE_PLL_FREQ_72MHz
    SetSysClockTo72_HSE_PLL();
#elif defined SYSCLK_HSE_PLL_FREQ_96MHz
    SetSysClockTo96_HSE_PLL();
#elif defined SYSCLK_HSE_PLL_FREQ_120MHz
    SetSysClockTo120_HSE_PLL();
#elif defined SYSCLK_HSE_PLL_FREQ_144MHz
    SetSysClockTo144_HSE_PLL();
#elif defined SYSCLK_HSE_PLL_FREQ_168MHz
    SetSysClockTo168_HSE_PLL();
#elif defined SYSCLK_HSE_PLL_FREQ_200MHz
    SetSysClockTo200_HSE_PLL();
#elif defined SYSCLK_HSI_PLL_FREQ_48MHz
    SetSysClockTo48_HSI_PLL();
#elif defined SYSCLK_HSI_PLL_FREQ_72MHz
    SetSysClockTo72_HSI_PLL();
#elif defined SYSCLK_HSI_PLL_FREQ_96MHz
    SetSysClockTo96_HSI_PLL();
#elif defined SYSCLK_HSI_PLL_FREQ_120MHz
    SetSysClockTo120_HSI_PLL();
#elif defined SYSCLK_HSI_PLL_FREQ_144MHz
    SetSysClockTo144_HSI_PLL();
#elif defined SYSCLK_HSI_PLL_FREQ_168MHz
    SetSysClockTo168_HSI_PLL();
#elif defined SYSCLK_FREQ_HSI_16M
    SetSysClockToHSI_16M();
#elif defined SYSCLK_FREQ_HSI_64M
    SetSysClockToHSI_64M();
#elif defined SYSCLK_FREQ_EXTCLK
    SetSysClockToEXTCLK();
#elif defined SYSCLK_FREQ_LSI
    SetSysClockToLSI();
#elif defined SYSCLK_FREQ_LSE
    SetSysClockToLSE();
#endif

    /* If none of the define above is enabled, the HSI is used as System clock
       source (default after reset) */
}



/**
   * @brief  Update SystemCoreClock variable according to Clock Register Values.
  *         The SystemCoreClock variable contains the core clock (HCLK), it can
  *         be used by the user application to setup the SysTick timer or configure
  *         other parameters.
  *
  * @note   Each time the core clock (HCLK) changes, this function must be called
  *         to update SystemCoreClock variable value. Otherwise, any configuration
  *         based on this variable will be incorrect.
  *
  * @retval None
  */
void SystemCoreClockUpdate(void)
{
    uint32_t tmp = 0, pllvco = 0, pllp = 2, pllsource = 0, pllm = 2;
    
    /* Get SYSCLK source */        
    if(RCC->CFGR3 & RCC_CFGR3_ESSS)
    {
        tmp = RCC->CFGR3 & RCC_CFGR3_ESW;        
        
        switch (tmp)
        {
            case 0x00:  /* LSE used as system clock source */
                SystemCoreClock = LSE_VALUE;
                break;

            case 0x01:  /* LSI used as system clock source */
                SystemCoreClock = LSI_VALUE;
                break;

            case 0x02:  /* HSI64 used as system clock source */
                SystemCoreClock = HSI_VALUE;
                break;

            case 0x03:  /* HSI16 used as system clock source */
                SystemCoreClock = HSI16M_VALUE;
                break;
            
            case 0x04:  /* EXTCLK used as system clock source */
                SystemCoreClock = EXTCLK_VALUE;
                break;
            
            default:
                SystemCoreClock = HSI_VALUE;
                break;
        }
    }    
    else
    {   
        tmp = RCC->CFGR & RCC_CFGR_SWS;
        
        switch (tmp)
        {
            case 0x00:  /* HSI used as system clock source */
                SystemCoreClock = HSI16M_VALUE;
                break;

            case 0x04:  /* HSE used as system clock source */
                SystemCoreClock = HSE_VALUE;
                break;

            case 0x08:  /* PLL P used as system clock source */
                /* PLL_VCO = (HSE_VALUE or HSI_VALUE / PLL_M) * PLL_N
                  SYSCLK = PLL_VCO / PLL_P
                  */
                pllsource = (RCC->PLLCFGR & RCC_PLLCFGR_PLLSRC) >> 22;
                pllm = RCC->PLLCFGR & RCC_PLLCFGR_PLLM;

                if (pllsource != 0)
                {
                    /* HSE used as PLL clock source */
                    pllvco = (HSE_VALUE / pllm) * ((RCC->PLLCFGR & RCC_PLLCFGR_PLLN) >> 6);
                }
                else
                {
                    /* HSI used as PLL clock source */
                    pllvco = (HSI16M_VALUE / pllm) * ((RCC->PLLCFGR & RCC_PLLCFGR_PLLN) >> 6);
                }

                pllp = (((RCC->PLLCFGR & RCC_PLLCFGR_PLLP) >> 16) + 1 ) * 2;
                SystemCoreClock = pllvco / pllp;
                break;

            default:
                SystemCoreClock = HSI_VALUE;
                break;
        }
    }
    /* Compute HCLK frequency --------------------------------------------------*/
    /* Get HCLK prescaler */
    tmp = AHBPrescTable[((RCC->CFGR & RCC_CFGR_HPRE) >> 4)];
    /* HCLK frequency */
    SystemCoreClock >>= tmp;

}

#if defined (DATA_IN_ExtSRAM)
/**
  * @brief  Setup the external memory controller.
  *         This SRAM will be used as program data memory (including heap and stack).
  * @retval None
  */
void SystemInit_ExtMemCtl(void)
{
    /*-- GPIOs Configuration -----------------------------------------------------*/
    /*
     +-------------------+--------------------+------------------+--------------+
     +                       SRAM pins assignment                               +
     +-------------------+--------------------+------------------+--------------+
     | PD0  <-> FSMC_D2  | PE0  <-> FSMC_NBL0 | PF0  <-> FSMC_A0 | PG0 <-> FSMC_A10 |
     | PD1  <-> FSMC_D3  | PE1  <-> FSMC_NBL1 | PF1  <-> FSMC_A1 | PG1 <-> FSMC_A11 |
     | PD4  <-> FSMC_NOE | PE3  <-> FSMC_A19  | PF2  <-> FSMC_A2 | PG2 <-> FSMC_A12 |
     | PD5  <-> FSMC_NWE | PE4  <-> FSMC_A20  | PF3  <-> FSMC_A3 | PG3 <-> FSMC_A13 |
     | PD8  <-> FSMC_D13 | PE7  <-> FSMC_D4   | PF4  <-> FSMC_A4 | PG4 <-> FSMC_A14 |
     | PD9  <-> FSMC_D14 | PE8  <-> FSMC_D5   | PF5  <-> FSMC_A5 | PG5 <-> FSMC_A15 |
     | PD10 <-> FSMC_D15 | PE9  <-> FSMC_D6   | PF12 <-> FSMC_A6 | PG12 <-> FSMC_NE4 |
     | PD11 <-> FSMC_A16 | PE10 <-> FSMC_D7   | PF13 <-> FSMC_A7 |-----------------+
     | PD12 <-> FSMC_A17 | PE11 <-> FSMC_D8   | PF14 <-> FSMC_A8 |
     | PD13 <-> FSMC_A18 | PE12 <-> FSMC_D9   | PF15 <-> FSMC_A9 |
     | PD14 <-> FSMC_D0  | PE13 <-> FSMC_D10  |-----------------+
     | PD15 <-> FSMC_D1  | PE14 <-> FSMC_D11  |
     |                   | PE15 <-> FSMC_D12  |
     +------------------+------------------+
    */
    /* Enable GPIOD, GPIOE, GPIOF and GPIOG interface clock */
    RCC->AHB1ENR   |= 0x00000078;

    /* Connect PDx pins to FMC Alternate function */
    GPIOD->AFRL  = 0x00cc00cc;
    GPIOD->AFRH  = 0xcccccccc;
    /* Configure PDx pins in Alternate function mode */
    GPIOD->MODER   = 0xaaaa0a0a;
    /* Configure PDx pins speed to 100 MHz */
    GPIOD->OSPEEDR = 0xffff0f0f;
    /* Configure PDx pins Output type to push-pull */
    GPIOD->OTYPER  = 0x00000000;
    /* No pull-up, pull-down for PDx pins */
    GPIOD->PUPDR   = 0x00000000;

    /* Connect PEx pins to FMC Alternate function */
    GPIOE->AFRL  = 0xcccccccc;
    GPIOE->AFRH  = 0xcccccccc;
    /* Configure PEx pins in Alternate function mode */
    GPIOE->MODER   = 0xaaaaaaaa;
    /* Configure PEx pins speed to 100 MHz */
    GPIOE->OSPEEDR = 0xffffffff;
    /* Configure PEx pins Output type to push-pull */
    GPIOE->OTYPER  = 0x00000000;
    /* No pull-up, pull-down for PEx pins */
    GPIOE->PUPDR   = 0x00000000;

    /* Connect PFx pins to FMC Alternate function */
    GPIOF->AFRL  = 0x00cccccc;
    GPIOF->AFRH  = 0xcccc0000;
    /* Configure PFx pins in Alternate function mode */
    GPIOF->MODER   = 0xaa000aaa;
    /* Configure PFx pins speed to 100 MHz */
    GPIOF->OSPEEDR = 0xff000fff;
    /* Configure PFx pins Output type to push-pull */
    GPIOF->OTYPER  = 0x00000000;
    /* No pull-up, pull-down for PFx pins */
    GPIOF->PUPDR   = 0x00000000;

    /* Connect PGx pins to FMC Alternate function */
    GPIOG->AFRL  = 0x00cccccc;
    GPIOG->AFRH  = 0x000C0000;
    /* Configure PGx pins in Alternate function mode */
    GPIOG->MODER   = 0x02000AAA;
    /* Configure PGx pins speed to 50 MHz */
    GPIOG->OSPEEDR = 0x02000AAA;
    /* Configure PGx pins Output type to push-pull */
    GPIOG->OTYPER  = 0x00000000;
    /* No pull-up, pull-down for PGx pins */
    GPIOG->PUPDR   = 0x00000000;

    /*-- FMC Configuration ------------------------------------------------------*/
    /* Enable the FMC/FSMC interface clock */
    RCC->AHB3ENR         |= 0x00000001;

    /* Configure and enable Bank1_SRAM4 */
    FSMC_Bank1->BTCR[6]  = 0x00001090;
    FSMC_Bank1->BTCR[7]  = 0x00000800;
    FSMC_Bank1E->BWTR[4] = 0x0fffffff;

    /*!< Enable FMC Bank1_SRAM2 Bank */
    FSMC_Bank1->BTCR[6] |= 1;
    /*
      Bank1_SRAM4 is configured as follow:
      In case of FSMC configuration
      NORSRAMTimingStructure.FSMC_AddressSetupTime = 0;
      NORSRAMTimingStructure.FSMC_AddressHoldTime = 0;
      NORSRAMTimingStructure.FSMC_DataSetupTime = 8;
      NORSRAMTimingStructure.FSMC_BusTurnAroundDuration = 0;
      NORSRAMTimingStructure.FSMC_CLKDivision = 0;
      NORSRAMTimingStructure.FSMC_DataLatency = 0;
      NORSRAMTimingStructure.FSMC_AccessMode = FMC_AccessMode_A;

      FSMC_NORSRAMInitStructure.FSMC_Bank = FSMC_Bank1_NORSRAM4;
      FSMC_NORSRAMInitStructure.FSMC_DataAddressMux = FSMC_DataAddressMux_Disable;
      FSMC_NORSRAMInitStructure.FSMC_MemoryType = FSMC_MemoryType_SRAM;
      FSMC_NORSRAMInitStructure.FSMC_MemoryDataWidth = FSMC_MemoryDataWidth_16b;
      FSMC_NORSRAMInitStructure.FSMC_BurstAccessMode = FSMC_BurstAccessMode_Disable;
      FSMC_NORSRAMInitStructure.FSMC_AsynchronousWait = FSMC_AsynchronousWait_Disable;
      FSMC_NORSRAMInitStructure.FSMC_WaitSignalPolarity = FSMC_WaitSignalPolarity_Low;
      FSMC_NORSRAMInitStructure.FSMC_WrapMode = FSMC_WrapMode_Disable;
      FSMC_NORSRAMInitStructure.FSMC_WaitSignalActive = FSMC_WaitSignalActive_BeforeWaitState;
      FSMC_NORSRAMInitStructure.FSMC_WriteOperation = FSMC_WriteOperation_Enable;
      FSMC_NORSRAMInitStructure.FSMC_WaitSignal = FSMC_WaitSignal_Disable;
      FSMC_NORSRAMInitStructure.FSMC_ExtendedMode = FSMC_ExtendedMode_Disable;
      FSMC_NORSRAMInitStructure.FSMC_WriteBurst = FSMC_WriteBurst_Disable;
      FSMC_NORSRAMInitStructure.FSMC_ReadWriteTimingStruct = &NORSRAMTimingStructure;
      FSMC_NORSRAMInitStructure.FSMC_WriteTimingStruct = &NORSRAMTimingStructure;
    */

}
#endif /*DATA_IN_ExtSRAM */


#if( SYSCLK_SOURCE == SYSCLK_SRC_HSE|SYSCLK_SOURCE ==SYSCLK_SRC_HSE_BYPASS)
/**
  * @brief  Selects HSE as System clock source and configure HCLK, PCLK2
  *         and PCLK1 prescalers.
  * @note   This function should be used only after reset.
  * @param  None
  * @retval None
  */
static void SetSysClockToHSE(void)
{
    __IO uint32_t StartUpCounter = 0, HSEStatus = 0, CFGRegister = 0;

    /* SYSCLK, HCLK, PCLK2 and PCLK1 configuration */
    /* Enable HSE */
#if  (SYSCLK_SOURCE ==SYSCLK_SRC_HSE_BYPASS)
    RCC->CR |= ((uint32_t)RCC_CR_HSEON | RCC_CR_HSEBYP);
#else
    RCC->CR |= ((uint32_t)RCC_CR_HSEON);
#endif

    /* Wait till HSE is ready and if Time out is reached exit */
    do
    {
        HSEStatus = RCC->CR & RCC_CR_HSERDY;
        StartUpCounter++;
    } while ((HSEStatus == 0) && (StartUpCounter != HSE_STARTUP_TIMEOUT));

    if ((RCC->CR & RCC_CR_HSERDY) != RESET)
    {
        HSEStatus = (uint32_t)0x01;
    }
    else
    {
        HSEStatus = (uint32_t)0x00;
    }

    if (HSEStatus == (uint32_t)0x01)
    {
        /* Configure Flash prefetch, Instruction cache, Data cache */
        FLASH->ACR = FLASH_ACR_PRFTEN | FLASH_ACR_ICEN | FLASH_ACR_DCEN;

        /* Flash 0 wait state */
        FLASH->ACR &= (uint32_t)((uint32_t)~FLASH_ACR_LATENCY);

        if (HSE_VALUE <= 24000000)
        {
            FLASH->ACR |= FLASH_ACR_LATENCY_0WS;
        }
        else
        {
            FLASH->ACR |= FLASH_ACR_LATENCY_1WS;
        }

        /* HCLK = SYSCLK */
        RCC->CFGR |= RCC_CFGR_HPRE_DIV1;

        /* PCLK2 = HCLK */
        RCC->CFGR |= RCC_CFGR_PPRE2_DIV1;

        /* PCLK1 = HCLK */
        RCC->CFGR |= RCC_CFGR_PPRE1_DIV1;

        /* Select HSE as system clock source */
        RCC->CFGR3 &= ~RCC_CFGR3_ESSS;

        /* Select HSE as system clock source */
        CFGRegister = RCC->CFGR;
        CFGRegister &= (uint32_t)((uint32_t)~(RCC_CFGR_SW));
        CFGRegister |= (uint32_t)0x1 << RCC_CFGR_SW_Pos;
        RCC->CFGR = CFGRegister;

        /* Wait till HSE is used as system clock source */
        while ((RCC->CFGR & (uint32_t)RCC_CFGR_SWS) != ((uint32_t)0x1 << RCC_CFGR_SWS_Pos))
        {
        }
    }
    else
    {
        /* If HSE fails to start-up, the application will have wrong clock configuration. User can add here some code to deal with this error */
    }
}
#elif defined SYSCLK_HSE_PLL_FREQ_48MHz
/**
  * @brief  Sets System clock frequency to 72MHz and configure HCLK, PCLK2
  *         and PCLK1 prescalers.
  * @note   This function should be used only after reset.
  * @retval None
  */
static void SetSysClockTo48_HSE_PLL(void)
{
    __IO uint32_t StartUpCounter = 0, HSEStatus = 0, CFGRegister = 0;
    /* SYSCLK, HCLK, PCLK2 and PCLK1 configuration*/
    /* Enable HSE */
    RCC->CR |= ((uint32_t)RCC_CR_HSEON);

    /* Wait till HSE is ready and if Time out is reached exit */
    do
    {
        HSEStatus = RCC->CR & RCC_CR_HSERDY;
        StartUpCounter++;
    } while ((HSEStatus == 0) && (StartUpCounter != HSE_STARTUP_TIMEOUT));

    if ((RCC->CR & RCC_CR_HSERDY) != RESET)
    {
        HSEStatus = (uint32_t)0x01;
    }
    else
    {
        HSEStatus = (uint32_t)0x00;
    }

    if (HSEStatus == (uint32_t)0x01)
    {

        /* Configure Flash prefetch, Instruction cache, Data cache and wait state */
        FLASH->ACR = FLASH_ACR_PRFTEN | FLASH_ACR_ICEN | FLASH_ACR_DCEN | FLASH_ACR_LATENCY_1WS;

        /* HCLK = SYSCLK */
        RCC->CFGR |= RCC_CFGR_HPRE_DIV1;

        /* PCLK2 = HCLK */
        RCC->CFGR |= RCC_CFGR_PPRE2_DIV1;

        /* PCLK1 = HCLK */
        RCC->CFGR |= RCC_CFGR_PPRE1_DIV1;

        /* Clear */
        RCC->PLLCFGR &= ~(uint32_t)(((uint32_t)0x3F << RCC_PLLCFGR_PLLM_Pos) | ((uint32_t)0x1FF << RCC_PLLCFGR_PLLN_Pos) | ((uint32_t)0x03 << RCC_PLLCFGR_PLLP_Pos) \
                                    | ((uint32_t)0x01 << RCC_PLLCFGR_PLLSRC_Pos) | ((uint32_t)0x1F << RCC_PLLCFGR_PLLQ_Pos));

        if (HSE_VALUE == 25000000)
        {
            /*  PLL configuration: PLLCLK = HSE/25*96/2 = 48MHz */
            /* Configure the main PLL */
            RCC->PLLCFGR |= (uint32_t)(((uint32_t)25 << RCC_PLLCFGR_PLLM_Pos) | ((uint32_t)96 << RCC_PLLCFGR_PLLN_Pos) | ((uint32_t)0 << RCC_PLLCFGR_PLLP_Pos) \
                                       | ((uint32_t)1 << RCC_PLLCFGR_PLLSRC_Pos) | ((uint32_t)7 << RCC_PLLCFGR_PLLQ_Pos));

        }

        if (HSE_VALUE == 8000000)
        {
            /*  PLL configuration: PLLCLK = HSE/8*96/2 = 48MHz */
            /* Configure the main PLL */
            RCC->PLLCFGR |= (uint32_t)(((uint32_t)8 << RCC_PLLCFGR_PLLM_Pos) | ((uint32_t)96 << RCC_PLLCFGR_PLLN_Pos) | ((uint32_t)0 << RCC_PLLCFGR_PLLP_Pos) \
                                       | ((uint32_t)1 << RCC_PLLCFGR_PLLSRC_Pos) | ((uint32_t)7 << RCC_PLLCFGR_PLLQ_Pos));
        }

        /* Enable PLL */
        RCC->CR |= RCC_CR_PLLON;

        /* Wait till PLL is ready */
        while ((RCC->CR & RCC_CR_PLLRDY) == 0)
        {
        }

        /* Clear PLLI2SCFGR */
        RCC->PLLI2SCFGR &= ~(uint32_t)(((uint32_t)0x01 << RCC_PLLI2SCFGR_PLLI2SR_EXT_Pos) | ((uint32_t)0x07 << RCC_PLLI2SCFGR_PLLI2SR_Pos) | ((uint32_t)0x01FF << RCC_PLLI2SCFGR_PLLI2SN_Pos));
        /* Configure the I2S clock = 96/2 = 48MHz */
        RCC->PLLI2SCFGR |= (((uint32_t)2 << RCC_PLLI2SCFGR_PLLI2SR_Pos) | ((uint32_t)96 << RCC_PLLI2SCFGR_PLLI2SN_Pos));

        /* Enable PLLI2S */
        RCC->CR |= RCC_CR_PLLI2SON;

        /* Wait till PLLI2S is ready */
        while ((RCC->CR & RCC_CR_PLLI2SRDY) == 0)
        {
        }

        /* Select PLL as system clock source */
        CFGRegister = RCC->CFGR;
        CFGRegister &= ~(RCC_CFGR_SW);
        CFGRegister |= (uint32_t)0x2 << RCC_CFGR_SW_Pos;
        RCC->CFGR = CFGRegister;

        /* Wait till PLL is used as system clock source */
        while ((RCC->CFGR & (uint32_t)RCC_CFGR_SWS) != ((uint32_t)0x2 << RCC_CFGR_SWS_Pos))
        {
        }
    }
    else
    {
        /* If HSE fails to start-up, the application will have wrong clock
             configuration. User can add here some code to deal with this error */
    }
}
#elif defined SYSCLK_HSE_PLL_FREQ_72MHz
/**
  * @brief  Sets System clock frequency to 72MHz and configure HCLK, PCLK2
  *         and PCLK1 prescalers.
  * @note   This function should be used only after reset.
  * @retval None
  */
static void SetSysClockTo72_HSE_PLL(void)
{
    __IO uint32_t StartUpCounter = 0, HSEStatus = 0, CFGRegister = 0;
    /* SYSCLK, HCLK, PCLK2 and PCLK1 configuration*/
    /* Enable HSE */
    RCC->CR |= ((uint32_t)RCC_CR_HSEON);

    /* Wait till HSE is ready and if Time out is reached exit */
    do
    {
        HSEStatus = RCC->CR & RCC_CR_HSERDY;
        StartUpCounter++;
    } while ((HSEStatus == 0) && (StartUpCounter != HSE_STARTUP_TIMEOUT));

    if ((RCC->CR & RCC_CR_HSERDY) != RESET)
    {
        HSEStatus = (uint32_t)0x01;
    }
    else
    {
        HSEStatus = (uint32_t)0x00;
    }

    if (HSEStatus == (uint32_t)0x01)
    {

        /* Configure Flash prefetch, Instruction cache, Data cache and wait state */
        FLASH->ACR = FLASH_ACR_PRFTEN | FLASH_ACR_ICEN | FLASH_ACR_DCEN | FLASH_ACR_LATENCY_2WS;

        /* HCLK = SYSCLK */
        RCC->CFGR |= RCC_CFGR_HPRE_DIV1;

        /* PCLK2 = HCLK */
        RCC->CFGR |= RCC_CFGR_PPRE2_DIV1;

        /* PCLK1 = HCLK */
        RCC->CFGR |= RCC_CFGR_PPRE1_DIV1;

        /* Clear */
        RCC->PLLCFGR &= ~(uint32_t)(((uint32_t)0x3F << RCC_PLLCFGR_PLLM_Pos) | ((uint32_t)0x1FF << RCC_PLLCFGR_PLLN_Pos) | ((uint32_t)0x03 << RCC_PLLCFGR_PLLP_Pos) \
                                    | ((uint32_t)0x01 << RCC_PLLCFGR_PLLSRC_Pos) | ((uint32_t)0x1F << RCC_PLLCFGR_PLLQ_Pos));

        if (HSE_VALUE == 25000000)
        {
            /*  PLL configuration: PLLCLK = HSE/25*144/2 = 72MHz */
            /* Configure the main PLL */
            RCC->PLLCFGR |= (uint32_t)(((uint32_t)25 << RCC_PLLCFGR_PLLM_Pos) | ((uint32_t)144 << RCC_PLLCFGR_PLLN_Pos) | ((uint32_t)0 << RCC_PLLCFGR_PLLP_Pos) \
                                       | ((uint32_t)1 << RCC_PLLCFGR_PLLSRC_Pos) | ((uint32_t)7 << RCC_PLLCFGR_PLLQ_Pos));

        }

        if (HSE_VALUE == 8000000)
        {
            /*  PLL configuration: PLLCLK = HSE/8*144/2 = 72MHz */
            /* Configure the main PLL */
            RCC->PLLCFGR |= (uint32_t)(((uint32_t)8 << RCC_PLLCFGR_PLLM_Pos) | ((uint32_t)144 << RCC_PLLCFGR_PLLN_Pos) | ((uint32_t)0 << RCC_PLLCFGR_PLLP_Pos) \
                                       | ((uint32_t)1 << RCC_PLLCFGR_PLLSRC_Pos) | ((uint32_t)7 << RCC_PLLCFGR_PLLQ_Pos));
        }

        /* Enable PLL */
        RCC->CR |= RCC_CR_PLLON;

        /* Wait till PLL is ready */
        while ((RCC->CR & RCC_CR_PLLRDY) == 0)
        {
        }

        /* Clear PLLI2SCFGR */
        RCC->PLLI2SCFGR &= ~(uint32_t)(((uint32_t)0x01 << RCC_PLLI2SCFGR_PLLI2SR_EXT_Pos) | ((uint32_t)0x07 << RCC_PLLI2SCFGR_PLLI2SR_Pos) | ((uint32_t)0x01FF << RCC_PLLI2SCFGR_PLLI2SN_Pos));
        /* Configure the I2S clock = 144/2 = 72MHz */
        RCC->PLLI2SCFGR |= (((uint32_t)2 << RCC_PLLI2SCFGR_PLLI2SR_Pos) | ((uint32_t)144 << RCC_PLLI2SCFGR_PLLI2SN_Pos));

        /* Enable PLLI2S */
        RCC->CR |= RCC_CR_PLLI2SON;

        /* Wait till PLLI2S is ready */
        while ((RCC->CR & RCC_CR_PLLI2SRDY) == 0)
        {
        }

        /* Select PLL as system clock source */
        CFGRegister = RCC->CFGR;
        CFGRegister &= ~(RCC_CFGR_SW);
        CFGRegister |= (uint32_t)0x2 << RCC_CFGR_SW_Pos;
        RCC->CFGR = CFGRegister;

        /* Wait till PLL is used as system clock source */
        while ((RCC->CFGR & (uint32_t)RCC_CFGR_SWS) != ((uint32_t)0x2 << RCC_CFGR_SWS_Pos))
        {
        }
    }
    else
    {
        /* If HSE fails to start-up, the application will have wrong clock
             configuration. User can add here some code to deal with this error */
    }
}

#elif defined SYSCLK_HSE_PLL_FREQ_96MHz
/**
  * @brief  Sets System clock frequency to 96MHz and configure HCLK, PCLK2
  *         and PCLK1 prescalers.
  * @note   This function should be used only after reset.
  * @param  None
  * @retval None
  */
static void SetSysClockTo96_HSE_PLL(void)
{
    __IO uint32_t StartUpCounter = 0, HSEStatus = 0, CFGRegister = 0;
    /* SYSCLK, HCLK, PCLK2 and PCLK1 configuration*/
    /* Enable HSE */
    RCC->CR |= ((uint32_t)RCC_CR_HSEON);

    /* Wait till HSE is ready and if Time out is reached exit */
    do
    {
        HSEStatus = RCC->CR & RCC_CR_HSERDY;
        StartUpCounter++;
    } while ((HSEStatus == 0) && (StartUpCounter != HSE_STARTUP_TIMEOUT));

    if ((RCC->CR & RCC_CR_HSERDY) != RESET)
    {
        HSEStatus = (uint32_t)0x01;
    }
    else
    {
        HSEStatus = (uint32_t)0x00;
    }

    if (HSEStatus == (uint32_t)0x01)
    {
        /* Configure Flash prefetch, Instruction cache, Data cache and wait state */
        FLASH->ACR = FLASH_ACR_PRFTEN | FLASH_ACR_ICEN | FLASH_ACR_DCEN | FLASH_ACR_LATENCY_4WS;

        /* HCLK = SYSCLK */
        RCC->CFGR |= RCC_CFGR_HPRE_DIV1;

        /* PCLK2 = HCLK */
        RCC->CFGR |= RCC_CFGR_PPRE2_DIV1;

        /* PCLK1 = HCLK */
        RCC->CFGR |= RCC_CFGR_PPRE1_DIV2;

        /* Clear */
        RCC->PLLCFGR &= ~(uint32_t)(((uint32_t)0x3F << RCC_PLLCFGR_PLLM_Pos) | ((uint32_t)0x1FF << RCC_PLLCFGR_PLLN_Pos) | ((uint32_t)0x03 << RCC_PLLCFGR_PLLP_Pos) \
                                    | ((uint32_t)0x01 << RCC_PLLCFGR_PLLSRC_Pos) | ((uint32_t)0x1F << RCC_PLLCFGR_PLLQ_Pos));

        if (HSE_VALUE == 25000000)
        {
            /*  PLL configuration: PLLCLK = HSE/25*192/2 = 96MHz */
            /* Configure the main PLL */
            RCC->PLLCFGR |= (uint32_t)(((uint32_t)25 << RCC_PLLCFGR_PLLM_Pos) | ((uint32_t)192 << RCC_PLLCFGR_PLLN_Pos) | ((uint32_t)0 << RCC_PLLCFGR_PLLP_Pos) \
                                       | ((uint32_t)1 << RCC_PLLCFGR_PLLSRC_Pos) | ((uint32_t)7 << RCC_PLLCFGR_PLLQ_Pos));

        }

        if (HSE_VALUE == 8000000)
        {
            /*  PLL configuration: PLLCLK = HSE/8*192/2 = 96MHz */
            /* Configure the main PLL */
            RCC->PLLCFGR |= (uint32_t)(((uint32_t)8 << RCC_PLLCFGR_PLLM_Pos) | ((uint32_t)192 << RCC_PLLCFGR_PLLN_Pos) | ((uint32_t)0 << RCC_PLLCFGR_PLLP_Pos) \
                                       | ((uint32_t)1 << RCC_PLLCFGR_PLLSRC_Pos) | ((uint32_t)7 << RCC_PLLCFGR_PLLQ_Pos));
        }

        /* Enable PLL */
        RCC->CR |= RCC_CR_PLLON;

        /* Wait till PLL is ready */
        while ((RCC->CR & RCC_CR_PLLRDY) == 0)
        {
        }

        /* Clear PLLI2SCFGR */
        RCC->PLLI2SCFGR &= ~(uint32_t)(((uint32_t)0x01 << RCC_PLLI2SCFGR_PLLI2SR_EXT_Pos) | ((uint32_t)0x07 << RCC_PLLI2SCFGR_PLLI2SR_Pos) | ((uint32_t)0x01FF << RCC_PLLI2SCFGR_PLLI2SN_Pos));
        /* Configure the I2S clock = 192/2 = 96MHz */
        RCC->PLLI2SCFGR |= (((uint32_t)2 << RCC_PLLI2SCFGR_PLLI2SR_Pos) | ((uint32_t)192 << RCC_PLLI2SCFGR_PLLI2SN_Pos));

        /* Enable PLLI2S */
        RCC->CR |= RCC_CR_PLLI2SON;

        /* Wait till PLLI2S is ready */
        while ((RCC->CR & RCC_CR_PLLI2SRDY) == 0)
        {
        }

        /* Select PLL as system clock source */
        CFGRegister = RCC->CFGR;
        CFGRegister &= ~(RCC_CFGR_SW);
        CFGRegister |= (uint32_t)0x2 << RCC_CFGR_SW_Pos;
        RCC->CFGR = CFGRegister;

        /* Wait till PLL is used as system clock source */
        while ((RCC->CFGR & (uint32_t)RCC_CFGR_SWS) != ((uint32_t)0x2 << RCC_CFGR_SWS_Pos))
        {
        }
    }
    else
    {
        /* If HSE fails to start-up, the application will have wrong clock
             configuration. User can add here some code to deal with this error */
    }
}
#elif defined SYSCLK_HSE_PLL_FREQ_120MHz
/**
  * @brief  Sets System clock frequency to 120MHz and configure HCLK, PCLK2
  *         and PCLK1 prescalers.
  * @note   This function should be used only after reset.
  * @param  None
  * @retval None
  */
static void SetSysClockTo120_HSE_PLL(void)
{
    __IO uint32_t StartUpCounter = 0, HSEStatus = 0, CFGRegister = 0;
    /* SYSCLK, HCLK, PCLK2 and PCLK1 configuration*/
    /* Enable HSE */
    RCC->CR |= ((uint32_t)RCC_CR_HSEON);

    /* Wait till HSE is ready and if Time out is reached exit */
    do
    {
        HSEStatus = RCC->CR & RCC_CR_HSERDY;
        StartUpCounter++;
    } while ((HSEStatus == 0) && (StartUpCounter != HSE_STARTUP_TIMEOUT));

    if ((RCC->CR & RCC_CR_HSERDY) != RESET)
    {
        HSEStatus = (uint32_t)0x01;
    }
    else
    {
        HSEStatus = (uint32_t)0x00;
    }

    if (HSEStatus == (uint32_t)0x01)
    {
        /* Configure Flash prefetch, Instruction cache, Data cache and wait state */
        FLASH->ACR = FLASH_ACR_PRFTEN | FLASH_ACR_ICEN | FLASH_ACR_DCEN | FLASH_ACR_LATENCY_4WS;

        /* HCLK = SYSCLK */
        RCC->CFGR |= RCC_CFGR_HPRE_DIV1;

        /* PCLK2 = HCLK */
        RCC->CFGR |= RCC_CFGR_PPRE2_DIV1;

        /* PCLK1 = HCLK */
        RCC->CFGR |= RCC_CFGR_PPRE1_DIV2;

        /* Clear */
        RCC->PLLCFGR &= ~(uint32_t)(((uint32_t)0x3F << RCC_PLLCFGR_PLLM_Pos) | ((uint32_t)0x1FF << RCC_PLLCFGR_PLLN_Pos) | ((uint32_t)0x03 << RCC_PLLCFGR_PLLP_Pos) \
                                    | ((uint32_t)0x01 << RCC_PLLCFGR_PLLSRC_Pos) | ((uint32_t)0x1F << RCC_PLLCFGR_PLLQ_Pos));

        if (HSE_VALUE == 25000000)
        {
            /*  PLL configuration: PLLCLK = HSE/25*240/2 = 120MHz */
            /* Configure the main PLL */
            RCC->PLLCFGR |= (uint32_t)(((uint32_t)25 << RCC_PLLCFGR_PLLM_Pos) | ((uint32_t)240 << RCC_PLLCFGR_PLLN_Pos) | ((uint32_t)0 << RCC_PLLCFGR_PLLP_Pos) \
                                       | ((uint32_t)1 << RCC_PLLCFGR_PLLSRC_Pos) | ((uint32_t)7 << RCC_PLLCFGR_PLLQ_Pos));

        }

        if (HSE_VALUE == 8000000)
        {
            /*  PLL configuration: PLLCLK = HSE/8*240/2 = 96MHz */
            /* Configure the main PLL */
            RCC->PLLCFGR |= (uint32_t)(((uint32_t)8 << RCC_PLLCFGR_PLLM_Pos) | ((uint32_t)240 << RCC_PLLCFGR_PLLN_Pos) | ((uint32_t)0 << RCC_PLLCFGR_PLLP_Pos) \
                                       | ((uint32_t)1 << RCC_PLLCFGR_PLLSRC_Pos) | ((uint32_t)7 << RCC_PLLCFGR_PLLQ_Pos));
        }

        /* Enable PLL */
        RCC->CR |= RCC_CR_PLLON;

        /* Wait till PLL is ready */
        while ((RCC->CR & RCC_CR_PLLRDY) == 0)
        {
        }

        /* Clear PLLI2SCFGR */
        RCC->PLLI2SCFGR &= ~(uint32_t)(((uint32_t)0x01 << RCC_PLLI2SCFGR_PLLI2SR_EXT_Pos) | ((uint32_t)0x07 << RCC_PLLI2SCFGR_PLLI2SR_Pos) | ((uint32_t)0x01FF << RCC_PLLI2SCFGR_PLLI2SN_Pos));
        /* Configure the I2S clock = 240/2 = 48MHz */
        RCC->PLLI2SCFGR |= (((uint32_t)2 << RCC_PLLI2SCFGR_PLLI2SR_Pos) | ((uint32_t)240 << RCC_PLLI2SCFGR_PLLI2SN_Pos));

        /* Enable PLLI2S */
        RCC->CR |= RCC_CR_PLLI2SON;

        /* Wait till PLLI2S is ready */
        while ((RCC->CR & RCC_CR_PLLI2SRDY) == 0)
        {
        }

        /* Select PLL as system clock source */
        CFGRegister = RCC->CFGR;
        CFGRegister &= ~(RCC_CFGR_SW);
        CFGRegister |= (uint32_t)0x2 << RCC_CFGR_SW_Pos;
        RCC->CFGR = CFGRegister;

        /* Wait till PLL is used as system clock source */
        while ((RCC->CFGR & (uint32_t)RCC_CFGR_SWS) != ((uint32_t)0x2 << RCC_CFGR_SWS_Pos))
        {
        }
    }
    else
    {
        /* If HSE fails to start-up, the application will have wrong clock
             configuration. User can add here some code to deal with this error */
    }
}
#elif defined SYSCLK_HSE_PLL_FREQ_144MHz
/**
  * @brief  Sets System clock frequency to 168MHz and configure HCLK, PCLK2
  *         and PCLK1 prescalers.
  * @note   This function should be used only after reset.
  * @param  None
  * @retval None
  */
static void SetSysClockTo144_HSE_PLL(void)
{
    __IO uint32_t StartUpCounter = 0, HSEStatus = 0, CFGRegister = 0;
    /* SYSCLK, HCLK, PCLK2 and PCLK1 configuration*/
    /* Enable HSE */
    RCC->CR |= ((uint32_t)RCC_CR_HSEON);

    /* Wait till HSE is ready and if Time out is reached exit */
    do
    {
        HSEStatus = RCC->CR & RCC_CR_HSERDY;
        StartUpCounter++;
    } while ((HSEStatus == 0) && (StartUpCounter != HSE_STARTUP_TIMEOUT));

    if ((RCC->CR & RCC_CR_HSERDY) != RESET)
    {
        HSEStatus = (uint32_t)0x01;
    }
    else
    {
        HSEStatus = (uint32_t)0x00;
    }

    if (HSEStatus == (uint32_t)0x01)
    {
        /* Configure Flash prefetch, Instruction cache, Data cache and wait state */
        FLASH->ACR = FLASH_ACR_PRFTEN | FLASH_ACR_ICEN | FLASH_ACR_DCEN | FLASH_ACR_LATENCY_5WS;

        /* HCLK = SYSCLK */
        RCC->CFGR |= RCC_CFGR_HPRE_DIV1;

        /* PCLK2 = HCLK */
        RCC->CFGR |= RCC_CFGR_PPRE2_DIV1;

        /* PCLK1 = HCLK */
        RCC->CFGR |= RCC_CFGR_PPRE1_DIV2;

        /* Clear */
        RCC->PLLCFGR &= ~(uint32_t)(((uint32_t)0x3F << RCC_PLLCFGR_PLLM_Pos) | ((uint32_t)0x1FF << RCC_PLLCFGR_PLLN_Pos) | ((uint32_t)0x03 << RCC_PLLCFGR_PLLP_Pos) \
                                    | ((uint32_t)0x01 << RCC_PLLCFGR_PLLSRC_Pos) | ((uint32_t)0x1F << RCC_PLLCFGR_PLLQ_Pos));

        if (HSE_VALUE == 25000000)
        {
            /*  PLL configuration: PLLCLK = HSE/25*288/2 = 144MHz */
            /* Configure the main PLL */
            RCC->PLLCFGR |= (uint32_t)(((uint32_t)25 << RCC_PLLCFGR_PLLM_Pos) | ((uint32_t)288 << RCC_PLLCFGR_PLLN_Pos) | ((uint32_t)0 << RCC_PLLCFGR_PLLP_Pos) \
                                       | ((uint32_t)1 << RCC_PLLCFGR_PLLSRC_Pos) | ((uint32_t)7 << RCC_PLLCFGR_PLLQ_Pos));

        }

        if (HSE_VALUE == 8000000)
        {
            /*  PLL configuration: PLLCLK = HSE/8*288/2 = 144MHz */
            /* Configure the main PLL */
            RCC->PLLCFGR |= (uint32_t)(((uint32_t)8 << RCC_PLLCFGR_PLLM_Pos) | ((uint32_t)288 << RCC_PLLCFGR_PLLN_Pos) | ((uint32_t)0 << RCC_PLLCFGR_PLLP_Pos) \
                                       | ((uint32_t)1 << RCC_PLLCFGR_PLLSRC_Pos) | ((uint32_t)7 << RCC_PLLCFGR_PLLQ_Pos));
        }

        /* Enable PLL */
        RCC->CR |= RCC_CR_PLLON;

        /* Wait till PLL is ready */
        while ((RCC->CR & RCC_CR_PLLRDY) == 0)
        {
        }

        /* Clear PLLI2SCFGR */
        RCC->PLLI2SCFGR &= ~(uint32_t)(((uint32_t)0x01 << RCC_PLLI2SCFGR_PLLI2SR_EXT_Pos) | ((uint32_t)0x07 << RCC_PLLI2SCFGR_PLLI2SR_Pos) | ((uint32_t)0x01FF << RCC_PLLI2SCFGR_PLLI2SN_Pos));
        /* Configure the I2S clock = 288/2 = 144MHz */
        RCC->PLLI2SCFGR |= (((uint32_t)2 << RCC_PLLI2SCFGR_PLLI2SR_Pos) | ((uint32_t)288 << RCC_PLLI2SCFGR_PLLI2SN_Pos));

        /* Enable PLLI2S */
        RCC->CR |= RCC_CR_PLLI2SON;

        /* Wait till PLLI2S is ready */
        while ((RCC->CR & RCC_CR_PLLI2SRDY) == 0)
        {
        }

        /* Select PLL as system clock source */
        CFGRegister = RCC->CFGR;
        CFGRegister &= ~(RCC_CFGR_SW);
        CFGRegister |= (uint32_t)0x2 << RCC_CFGR_SW_Pos;
        RCC->CFGR = CFGRegister;

        /* Wait till PLL is used as system clock source */
        while ((RCC->CFGR & (uint32_t)RCC_CFGR_SWS) != ((uint32_t)0x2 << RCC_CFGR_SWS_Pos))
        {
        }
    }
    else
    {
        /* If HSE fails to start-up, the application will have wrong clock
             configuration. User can add here some code to deal with this error */
    }
}
#elif defined SYSCLK_HSE_PLL_FREQ_168MHz
/**
  * @brief  Sets System clock frequency to 168MHz and configure HCLK, PCLK2
  *         and PCLK1 prescalers.
  * @note   This function should be used only after reset.
  * @param  None
  * @retval None
  */
static void SetSysClockTo168_HSE_PLL(void)
{
    __IO uint32_t StartUpCounter = 0, HSEStatus = 0, CFGRegister = 0;
    /* SYSCLK, HCLK, PCLK2 and PCLK1 configuration*/
    /* Enable HSE */
    RCC->CR |= ((uint32_t)RCC_CR_HSEON);

    /* Wait till HSE is ready and if Time out is reached exit */
    do
    {
        HSEStatus = RCC->CR & RCC_CR_HSERDY;
        StartUpCounter++;
    } while ((HSEStatus == 0) && (StartUpCounter != HSE_STARTUP_TIMEOUT));

    if ((RCC->CR & RCC_CR_HSERDY) != RESET)
    {
        HSEStatus = (uint32_t)0x01;
    }
    else
    {
        HSEStatus = (uint32_t)0x00;
    }

    if (HSEStatus == (uint32_t)0x01)
    {
        /* Configure Flash prefetch, Instruction cache, Data cache and wait state */
        FLASH->ACR = FLASH_ACR_PRFTEN | FLASH_ACR_ICEN | FLASH_ACR_DCEN | FLASH_ACR_LATENCY_6WS;

        /* HCLK = SYSCLK */
        RCC->CFGR |= RCC_CFGR_HPRE_DIV1;

        /* PCLK2 = HCLK */
        RCC->CFGR |= RCC_CFGR_PPRE2_DIV1;

        /* PCLK1 = HCLK */
        RCC->CFGR |= RCC_CFGR_PPRE1_DIV2;

        /* Clear */
        RCC->PLLCFGR &= ~(uint32_t)(((uint32_t)0x3F << RCC_PLLCFGR_PLLM_Pos) | ((uint32_t)0x1FF << RCC_PLLCFGR_PLLN_Pos) | ((uint32_t)0x03 << RCC_PLLCFGR_PLLP_Pos) \
                                    | ((uint32_t)0x01 << RCC_PLLCFGR_PLLSRC_Pos) | ((uint32_t)0x1F << RCC_PLLCFGR_PLLQ_Pos));

        if (HSE_VALUE == 25000000)
        {
            /*  PLL configuration: PLLCLK = HSE/25*336/2 = 168MHz */
            /* Configure the main PLL */
            RCC->PLLCFGR |= (uint32_t)(((uint32_t)25 << RCC_PLLCFGR_PLLM_Pos) | ((uint32_t)336 << RCC_PLLCFGR_PLLN_Pos) | ((uint32_t)0 << RCC_PLLCFGR_PLLP_Pos) \
                                       | ((uint32_t)1 << RCC_PLLCFGR_PLLSRC_Pos) | ((uint32_t)7 << RCC_PLLCFGR_PLLQ_Pos));

        }

        if (HSE_VALUE == 8000000)
        {
            /*  PLL configuration: PLLCLK = HSE/8*336/2 = 168MHz */
            /* Configure the main PLL */
            RCC->PLLCFGR |= (uint32_t)(((uint32_t)8 << RCC_PLLCFGR_PLLM_Pos) | ((uint32_t)336 << RCC_PLLCFGR_PLLN_Pos) | ((uint32_t)0 << RCC_PLLCFGR_PLLP_Pos) \
                                       | ((uint32_t)1 << RCC_PLLCFGR_PLLSRC_Pos) | ((uint32_t)7 << RCC_PLLCFGR_PLLQ_Pos));
        }

        /* Enable PLL */
        RCC->CR |= RCC_CR_PLLON;

        /* Wait till PLL is ready */
        while ((RCC->CR & RCC_CR_PLLRDY) == 0)
        {
        }

        /* Clear PLLI2SCFGR */
        RCC->PLLI2SCFGR &= ~(uint32_t)(((uint32_t)0x01 << RCC_PLLI2SCFGR_PLLI2SR_EXT_Pos) | ((uint32_t)0x07 << RCC_PLLI2SCFGR_PLLI2SR_Pos) | ((uint32_t)0x01FF << RCC_PLLI2SCFGR_PLLI2SN_Pos));
        /* Configure the I2S clock = 336/2 = 168MHz */
        RCC->PLLI2SCFGR |= (((uint32_t)2 << RCC_PLLI2SCFGR_PLLI2SR_Pos) | ((uint32_t)336 << RCC_PLLI2SCFGR_PLLI2SN_Pos));

        /* Enable PLLI2S */
        RCC->CR |= RCC_CR_PLLI2SON;

        /* Wait till PLLI2S is ready */
        while ((RCC->CR & RCC_CR_PLLI2SRDY) == 0)
        {
        }

        /* Select PLL as system clock source */
        CFGRegister = RCC->CFGR;
        CFGRegister &= ~(RCC_CFGR_SW);
        CFGRegister |= (uint32_t)0x2 << RCC_CFGR_SW_Pos;
        RCC->CFGR = CFGRegister;

        /* Wait till PLL is used as system clock source */
        while ((RCC->CFGR & (uint32_t)RCC_CFGR_SWS) != ((uint32_t)0x2 << RCC_CFGR_SWS_Pos))
        {
        }
    }
    else
    {
        /* If HSE fails to start-up, the application will have wrong clock
             configuration. User can add here some code to deal with this error */
    }
}

#elif defined SYSCLK_HSE_PLL_FREQ_200MHz
/**
  * @brief  Sets System clock frequency to 168MHz and configure HCLK, PCLK2
  *         and PCLK1 prescalers.
  * @note   This function should be used only after reset.
  * @param  None
  * @retval None
  */
static void SetSysClockTo200_HSE_PLL(void)
{
    __IO uint32_t StartUpCounter = 0, HSEStatus = 0, CFGRegister = 0;
    /* SYSCLK, HCLK, PCLK2 and PCLK1 configuration*/
    /* Enable HSE */
    RCC->CR |= ((uint32_t)RCC_CR_HSEON);

    /* Wait till HSE is ready and if Time out is reached exit */
    do
    {
        HSEStatus = RCC->CR & RCC_CR_HSERDY;
        StartUpCounter++;
    } while ((HSEStatus == 0) && (StartUpCounter != HSE_STARTUP_TIMEOUT));

    if ((RCC->CR & RCC_CR_HSERDY) != RESET)
    {
        HSEStatus = (uint32_t)0x01;
    }
    else
    {
        HSEStatus = (uint32_t)0x00;
    }

    if (HSEStatus == (uint32_t)0x01)
    {
        /* Configure Flash prefetch, Instruction cache, Data cache and wait state */
        FLASH->ACR = FLASH_ACR_PRFTEN | FLASH_ACR_ICEN | FLASH_ACR_DCEN | FLASH_ACR_LATENCY_6WS;

        /* HCLK = SYSCLK */
        RCC->CFGR |= RCC_CFGR_HPRE_DIV1;

        /* PCLK2 = HCLK */
        RCC->CFGR |= RCC_CFGR_PPRE2_DIV1;

        /* PCLK1 = HCLK */
        RCC->CFGR |= RCC_CFGR_PPRE1_DIV4;

        /* Clear */
        RCC->PLLCFGR &= ~(uint32_t)(((uint32_t)0x3F << RCC_PLLCFGR_PLLM_Pos) | ((uint32_t)0x1FF << RCC_PLLCFGR_PLLN_Pos) | ((uint32_t)0x03 << RCC_PLLCFGR_PLLP_Pos) \
                                    | ((uint32_t)0x01 << RCC_PLLCFGR_PLLSRC_Pos) | ((uint32_t)0x1F << RCC_PLLCFGR_PLLQ_Pos));

        if (HSE_VALUE == 25000000)
        {
            /*  PLL configuration: PLLCLK = HSE/25*400/2 = 200MHz */
            /* Configure the main PLL */
            RCC->PLLCFGR |= (uint32_t)(((uint32_t)25 << RCC_PLLCFGR_PLLM_Pos) | ((uint32_t)400 << RCC_PLLCFGR_PLLN_Pos) | ((uint32_t)0 << RCC_PLLCFGR_PLLP_Pos) \
                                       | ((uint32_t)1 << RCC_PLLCFGR_PLLSRC_Pos) | ((uint32_t)7 << RCC_PLLCFGR_PLLQ_Pos));

        }

        if (HSE_VALUE == 8000000)
        {
            /*  PLL configuration: PLLCLK = HSE/8*400/2 = 200MHz */
            /* Configure the main PLL */
            RCC->PLLCFGR |= (uint32_t)(((uint32_t)8 << RCC_PLLCFGR_PLLM_Pos) | ((uint32_t)400 << RCC_PLLCFGR_PLLN_Pos) | ((uint32_t)0 << RCC_PLLCFGR_PLLP_Pos) \
                                       | ((uint32_t)1 << RCC_PLLCFGR_PLLSRC_Pos) | ((uint32_t)7 << RCC_PLLCFGR_PLLQ_Pos));
        }

        /* Enable PLL */
        RCC->CR |= RCC_CR_PLLON;

        /* Wait till PLL is ready */
        while ((RCC->CR & RCC_CR_PLLRDY) == 0)
        {
        }

        /* Clear PLLI2SCFGR */
        RCC->PLLI2SCFGR &= ~(uint32_t)(((uint32_t)0x01 << RCC_PLLI2SCFGR_PLLI2SR_EXT_Pos) | ((uint32_t)0x07 << RCC_PLLI2SCFGR_PLLI2SR_Pos) | ((uint32_t)0x01FF << RCC_PLLI2SCFGR_PLLI2SN_Pos));
        /* Configure the I2S clock = 400/2 = 200MHz */
        RCC->PLLI2SCFGR |= (((uint32_t)2 << RCC_PLLI2SCFGR_PLLI2SR_Pos) | ((uint32_t)400 << RCC_PLLI2SCFGR_PLLI2SN_Pos));

        /* Enable PLLI2S */
        RCC->CR |= RCC_CR_PLLI2SON;

        /* Wait till PLLI2S is ready */
        while ((RCC->CR & RCC_CR_PLLI2SRDY) == 0)
        {
        }

        /* Select PLL as system clock source */
        CFGRegister = RCC->CFGR;
        CFGRegister &= ~(RCC_CFGR_SW);
        CFGRegister |= (uint32_t)0x2 << RCC_CFGR_SW_Pos;
        RCC->CFGR = CFGRegister;

        /* Wait till PLL is used as system clock source */
        while ((RCC->CFGR & (uint32_t)RCC_CFGR_SWS) != ((uint32_t)0x2 << RCC_CFGR_SWS_Pos))
        {
        }
    }
    else
    {
        /* If HSE fails to start-up, the application will have wrong clock
             configuration. User can add here some code to deal with this error */
    }
}
#elif defined SYSCLK_HSI_PLL_FREQ_48MHz
/**
  * @brief  Sets System clock frequency and configure HCLK, PCLK2
  *         and PCLK1 prescalers.
  * @note   This function should be used only after reset.
  * @param  None
  * @retval None
  */
static void SetSysClockTo48_HSI_PLL(void)
{
    __IO uint32_t StartUpCounter = 0, HSIStatus = 0, CFGRegister = 0;
    /* SYSCLK, HCLK, PCLK2 and PCLK1 configuration*/
    /* Enable HSI */
    RCC->CR |= ((uint32_t)RCC_CR_HSION);

    /* Wait till HSI is ready and if Time out is reached exit */
    do
    {
        HSIStatus = RCC->CR & RCC_CR_HSIRDY;
        StartUpCounter++;
    } while ((HSIStatus == 0) && (StartUpCounter != HSI_STARTUP_TIMEOUT));

    if ((RCC->CR & RCC_CR_HSIRDY) != RESET)
    {
        HSIStatus = (uint32_t)0x01;
    }
    else
    {
        HSIStatus = (uint32_t)0x00;
    }

    if (HSIStatus == (uint32_t)0x01)
    {
        /* Configure Flash prefetch, Instruction cache, Data cache and wait state */
        FLASH->ACR = FLASH_ACR_PRFTEN | FLASH_ACR_ICEN | FLASH_ACR_DCEN | FLASH_ACR_LATENCY_1WS;

        /* HCLK = SYSCLK */
        RCC->CFGR |= RCC_CFGR_HPRE_DIV1;

        /* PCLK2 = HCLK */
        RCC->CFGR |= RCC_CFGR_PPRE2_DIV1;

        /* PCLK1 = HCLK */
        RCC->CFGR |= RCC_CFGR_PPRE1_DIV1;

        /*  PLL configuration: PLLCLK = HSI/16*96/2 = 48MHz */
        /* Clear */
        RCC->PLLCFGR &= ~(uint32_t)(((uint32_t)0x3F << RCC_PLLCFGR_PLLM_Pos) | ((uint32_t)0x1FF << RCC_PLLCFGR_PLLN_Pos) | ((uint32_t)0x03 << RCC_PLLCFGR_PLLP_Pos) \
                                    | ((uint32_t)0x01 << RCC_PLLCFGR_PLLSRC_Pos) | ((uint32_t)0x1F << RCC_PLLCFGR_PLLQ_Pos));
        /* Configure the main PLL */
        RCC->PLLCFGR |= (uint32_t)(((uint32_t)16 << RCC_PLLCFGR_PLLM_Pos) | ((uint32_t)96 << RCC_PLLCFGR_PLLN_Pos) | ((uint32_t)0 << RCC_PLLCFGR_PLLP_Pos) \
                                   | ((uint32_t)0 << RCC_PLLCFGR_PLLSRC_Pos) | ((uint32_t)7 << RCC_PLLCFGR_PLLQ_Pos));

        /* Enable PLL */
        RCC->CR |= RCC_CR_PLLON;

        /* Wait till PLL is ready */
        while ((RCC->CR & RCC_CR_PLLRDY) == 0)
        {
        }

        /* Clear PLLI2SCFGR */
        RCC->PLLI2SCFGR &= ~(uint32_t)(((uint32_t)0x01 << RCC_PLLI2SCFGR_PLLI2SR_EXT_Pos) | ((uint32_t)0x07 << RCC_PLLI2SCFGR_PLLI2SR_Pos) | ((uint32_t)0x01FF << RCC_PLLI2SCFGR_PLLI2SN_Pos));
        /* Configure the I2S clock = 96/2 = 48MHz */
        RCC->PLLI2SCFGR |= (((uint32_t)2 << RCC_PLLI2SCFGR_PLLI2SR_Pos) | ((uint32_t)96 << RCC_PLLI2SCFGR_PLLI2SN_Pos));

        /* Enable PLLI2S */
        RCC->CR |= RCC_CR_PLLI2SON;

        /* Wait till PLLI2S is ready */
        while ((RCC->CR & RCC_CR_PLLI2SRDY) == 0)
        {
        }

        /* Select PLL as system clock source */
        CFGRegister = RCC->CFGR;
        CFGRegister &= ~(RCC_CFGR_SW);
        CFGRegister |= (uint32_t)0x2 << RCC_CFGR_SW_Pos;
        RCC->CFGR = CFGRegister;

        /* Wait till PLL is used as system clock source */
        while ((RCC->CFGR & (uint32_t)RCC_CFGR_SWS) != ((uint32_t)0x2 << RCC_CFGR_SWS_Pos))
        {
        }
    }
    else
    {
        /* If HSI fails to start-up, the application will have wrong clock
             configuration. User can add here some code to deal with this error */
    }
}
#elif defined SYSCLK_HSI_PLL_FREQ_72MHz
/**
  * @brief  Sets System clock frequency and configure HCLK, PCLK2
  *         and PCLK1 prescalers.
  * @note   This function should be used only after reset.
  * @param  None
  * @retval None
  */
static void SetSysClockTo72_HSI_PLL(void)
{
    __IO uint32_t StartUpCounter = 0, HSIStatus = 0, CFGRegister = 0;
    /* SYSCLK, HCLK, PCLK2 and PCLK1 configuration*/
    /* Enable HSI */
    RCC->CR |= ((uint32_t)RCC_CR_HSION);

    /* Wait till HSI is ready and if Time out is reached exit */
    do
    {
        HSIStatus = RCC->CR & RCC_CR_HSIRDY;
        StartUpCounter++;
    } while ((HSIStatus == 0) && (StartUpCounter != HSI_STARTUP_TIMEOUT));

    if ((RCC->CR & RCC_CR_HSIRDY) != RESET)
    {
        HSIStatus = (uint32_t)0x01;
    }
    else
    {
        HSIStatus = (uint32_t)0x00;
    }

    if (HSIStatus == (uint32_t)0x01)
    {
        /* Configure Flash prefetch, Instruction cache, Data cache and wait state */
        FLASH->ACR = FLASH_ACR_PRFTEN | FLASH_ACR_ICEN | FLASH_ACR_DCEN | FLASH_ACR_LATENCY_2WS;

        /* HCLK = SYSCLK */
        RCC->CFGR |= RCC_CFGR_HPRE_DIV1;

        /* PCLK2 = HCLK */
        RCC->CFGR |= RCC_CFGR_PPRE2_DIV1;

        /* PCLK1 = HCLK */
        RCC->CFGR |= RCC_CFGR_PPRE1_DIV1;

        /*  PLL configuration: PLLCLK = HSI/16*144/2 = 72MHz */
        /* Clear */
        RCC->PLLCFGR &= ~(uint32_t)(((uint32_t)0x3F << RCC_PLLCFGR_PLLM_Pos) | ((uint32_t)0x1FF << RCC_PLLCFGR_PLLN_Pos) | ((uint32_t)0x03 << RCC_PLLCFGR_PLLP_Pos) \
                                    | ((uint32_t)0x01 << RCC_PLLCFGR_PLLSRC_Pos) | ((uint32_t)0x1F << RCC_PLLCFGR_PLLQ_Pos));
        /* Configure the main PLL */
        RCC->PLLCFGR |= (uint32_t)(((uint32_t)16 << RCC_PLLCFGR_PLLM_Pos) | ((uint32_t)144 << RCC_PLLCFGR_PLLN_Pos) | ((uint32_t)0 << RCC_PLLCFGR_PLLP_Pos) \
                                   | ((uint32_t)0 << RCC_PLLCFGR_PLLSRC_Pos) | ((uint32_t)7 << RCC_PLLCFGR_PLLQ_Pos));

        /* Enable PLL */
        RCC->CR |= RCC_CR_PLLON;

        /* Wait till PLL is ready */
        while ((RCC->CR & RCC_CR_PLLRDY) == 0)
        {
        }

        /* Clear PLLI2SCFGR */
        RCC->PLLI2SCFGR &= ~(uint32_t)(((uint32_t)0x01 << RCC_PLLI2SCFGR_PLLI2SR_EXT_Pos) | ((uint32_t)0x07 << RCC_PLLI2SCFGR_PLLI2SR_Pos) | ((uint32_t)0x01FF << RCC_PLLI2SCFGR_PLLI2SN_Pos));
        /* Configure the I2S clock = 144/2 = 72MHz */
        RCC->PLLI2SCFGR |= (((uint32_t)2 << RCC_PLLI2SCFGR_PLLI2SR_Pos) | ((uint32_t)144 << RCC_PLLI2SCFGR_PLLI2SN_Pos));

        /* Enable PLLI2S */
        RCC->CR |= RCC_CR_PLLI2SON;

        /* Wait till PLLI2S is ready */
        while ((RCC->CR & RCC_CR_PLLI2SRDY) == 0)
        {
        }

        /* Select PLL as system clock source */
        CFGRegister = RCC->CFGR;
        CFGRegister &= ~(RCC_CFGR_SW);
        CFGRegister |= (uint32_t)0x2 << RCC_CFGR_SW_Pos;
        RCC->CFGR = CFGRegister;

        /* Wait till PLL is used as system clock source */
        while ((RCC->CFGR & (uint32_t)RCC_CFGR_SWS) != ((uint32_t)0x2 << RCC_CFGR_SWS_Pos))
        {
        }
    }
    else
    {
        /* If HSI fails to start-up, the application will have wrong clock
             configuration. User can add here some code to deal with this error */
    }
}
#elif defined SYSCLK_HSI_PLL_FREQ_96MHz
/**
  * @brief  Sets System clock frequency and configure HCLK, PCLK2
  *         and PCLK1 prescalers.
  * @note   This function should be used only after reset.
  * @param  None
  * @retval None
  */
static void SetSysClockTo96_HSI_PLL(void)
{
    __IO uint32_t StartUpCounter = 0, HSIStatus = 0, CFGRegister = 0;
    /* SYSCLK, HCLK, PCLK2 and PCLK1 configuration*/
    /* Enable HSI */
    RCC->CR |= ((uint32_t)RCC_CR_HSION);

    /* Wait till HSI is ready and if Time out is reached exit */
    do
    {
        HSIStatus = RCC->CR & RCC_CR_HSIRDY;
        StartUpCounter++;
    } while ((HSIStatus == 0) && (StartUpCounter != HSI_STARTUP_TIMEOUT));

    if ((RCC->CR & RCC_CR_HSIRDY) != RESET)
    {
        HSIStatus = (uint32_t)0x01;
    }
    else
    {
        HSIStatus = (uint32_t)0x00;
    }

    if (HSIStatus == (uint32_t)0x01)
    {
        /* Configure Flash prefetch, Instruction cache, Data cache and wait state */
        FLASH->ACR = FLASH_ACR_PRFTEN | FLASH_ACR_ICEN | FLASH_ACR_DCEN | FLASH_ACR_LATENCY_4WS;

        /* HCLK = SYSCLK */
        RCC->CFGR |= RCC_CFGR_HPRE_DIV1;

        /* PCLK2 = HCLK */
        RCC->CFGR |= RCC_CFGR_PPRE2_DIV1;

        /* PCLK1 = HCLK */
        RCC->CFGR |= RCC_CFGR_PPRE1_DIV2;

        /*  PLL configuration: PLLCLK = HSI/16*192/2 = 96MHz */
        /* Clear */
        RCC->PLLCFGR &= ~(uint32_t)(((uint32_t)0x3F << RCC_PLLCFGR_PLLM_Pos) | ((uint32_t)0x1FF << RCC_PLLCFGR_PLLN_Pos) | ((uint32_t)0x03 << RCC_PLLCFGR_PLLP_Pos) \
                                    | ((uint32_t)0x01 << RCC_PLLCFGR_PLLSRC_Pos) | ((uint32_t)0x1F << RCC_PLLCFGR_PLLQ_Pos));
        /* Configure the main PLL */
        RCC->PLLCFGR |= (uint32_t)(((uint32_t)16 << RCC_PLLCFGR_PLLM_Pos) | ((uint32_t)192 << RCC_PLLCFGR_PLLN_Pos) | ((uint32_t)0 << RCC_PLLCFGR_PLLP_Pos) \
                                   | ((uint32_t)0 << RCC_PLLCFGR_PLLSRC_Pos) | ((uint32_t)7 << RCC_PLLCFGR_PLLQ_Pos));

        /* Enable PLL */
        RCC->CR |= RCC_CR_PLLON;

        /* Wait till PLL is ready */
        while ((RCC->CR & RCC_CR_PLLRDY) == 0)
        {
        }

        /* Clear PLLI2SCFGR */
        RCC->PLLI2SCFGR &= ~(uint32_t)(((uint32_t)0x01 << RCC_PLLI2SCFGR_PLLI2SR_EXT_Pos) | ((uint32_t)0x07 << RCC_PLLI2SCFGR_PLLI2SR_Pos) | ((uint32_t)0x01FF << RCC_PLLI2SCFGR_PLLI2SN_Pos));
        /* Configure the I2S clock = 192/2 = 96MHz */
        RCC->PLLI2SCFGR |= (((uint32_t)2 << RCC_PLLI2SCFGR_PLLI2SR_Pos) | ((uint32_t)192 << RCC_PLLI2SCFGR_PLLI2SN_Pos));

        /* Enable PLLI2S */
        RCC->CR |= RCC_CR_PLLI2SON;

        /* Wait till PLLI2S is ready */
        while ((RCC->CR & RCC_CR_PLLI2SRDY) == 0)
        {
        }

        /* Select PLL as system clock source */
        CFGRegister = RCC->CFGR;
        CFGRegister &= ~(RCC_CFGR_SW);
        CFGRegister |= (uint32_t)0x2 << RCC_CFGR_SW_Pos;
        RCC->CFGR = CFGRegister;

        /* Wait till PLL is used as system clock source */
        while ((RCC->CFGR & (uint32_t)RCC_CFGR_SWS) != ((uint32_t)0x2 << RCC_CFGR_SWS_Pos))
        {
        }
    }
    else
    {
        /* If HSI fails to start-up, the application will have wrong clock
             configuration. User can add here some code to deal with this error */
    }
}
#elif defined SYSCLK_HSI_PLL_FREQ_120MHz
/**
  * @brief  Sets System clock frequency and configure HCLK, PCLK2
  *         and PCLK1 prescalers.
  * @note   This function should be used only after reset.
  * @param  None
  * @retval None
  */
static void SetSysClockTo120_HSI_PLL(void)
{
    __IO uint32_t StartUpCounter = 0, HSIStatus = 0, CFGRegister = 0;
    /* SYSCLK, HCLK, PCLK2 and PCLK1 configuration*/
    /* Enable HSI */
    RCC->CR |= ((uint32_t)RCC_CR_HSION);

    /* Wait till HSI is ready and if Time out is reached exit */
    do
    {
        HSIStatus = RCC->CR & RCC_CR_HSIRDY;
        StartUpCounter++;
    } while ((HSIStatus == 0) && (StartUpCounter != HSI_STARTUP_TIMEOUT));

    if ((RCC->CR & RCC_CR_HSIRDY) != RESET)
    {
        HSIStatus = (uint32_t)0x01;
    }
    else
    {
        HSIStatus = (uint32_t)0x00;
    }

    if (HSIStatus == (uint32_t)0x01)
    {
        /* Configure Flash prefetch, Instruction cache, Data cache and wait state */
        FLASH->ACR = FLASH_ACR_PRFTEN | FLASH_ACR_ICEN | FLASH_ACR_DCEN | FLASH_ACR_LATENCY_4WS;

        /* HCLK = SYSCLK */
        RCC->CFGR |= RCC_CFGR_HPRE_DIV1;

        /* PCLK2 = HCLK */
        RCC->CFGR |= RCC_CFGR_PPRE2_DIV1;

        /* PCLK1 = HCLK */
        RCC->CFGR |= RCC_CFGR_PPRE1_DIV2;

        /*  PLL configuration: PLLCLK = HSI/16*240/2 = 120MHz */
        /* Clear */
        RCC->PLLCFGR &= ~(uint32_t)(((uint32_t)0x3F << RCC_PLLCFGR_PLLM_Pos) | ((uint32_t)0x1FF << RCC_PLLCFGR_PLLN_Pos) | ((uint32_t)0x03 << RCC_PLLCFGR_PLLP_Pos) \
                                    | ((uint32_t)0x01 << RCC_PLLCFGR_PLLSRC_Pos) | ((uint32_t)0x1F << RCC_PLLCFGR_PLLQ_Pos));
        /* Configure the main PLL */
        RCC->PLLCFGR |= (uint32_t)(((uint32_t)16 << RCC_PLLCFGR_PLLM_Pos) | ((uint32_t)240 << RCC_PLLCFGR_PLLN_Pos) | ((uint32_t)0 << RCC_PLLCFGR_PLLP_Pos) \
                                   | ((uint32_t)0 << RCC_PLLCFGR_PLLSRC_Pos) | ((uint32_t)7 << RCC_PLLCFGR_PLLQ_Pos));

        /* Configure the I2S clock = HSI/16*240/2 = 120MHz */
        RCC->PLLI2SCFGR |= ((uint32_t)2 << RCC_PLLI2SCFGR_PLLI2SR_Pos);
        /* Enable PLL */
        RCC->CR |= RCC_CR_PLLON;

        /* Wait till PLL is ready */
        while ((RCC->CR & RCC_CR_PLLRDY) == 0)
        {
        }

        /* Clear PLLI2SCFGR */
        RCC->PLLI2SCFGR &= ~(uint32_t)(((uint32_t)0x01 << RCC_PLLI2SCFGR_PLLI2SR_EXT_Pos) | ((uint32_t)0x07 << RCC_PLLI2SCFGR_PLLI2SR_Pos) | ((uint32_t)0x01FF << RCC_PLLI2SCFGR_PLLI2SN_Pos));
        /* Configure the I2S clock = 240/2 = 120MHz */
        RCC->PLLI2SCFGR |= (((uint32_t)2 << RCC_PLLI2SCFGR_PLLI2SR_Pos) | ((uint32_t)240 << RCC_PLLI2SCFGR_PLLI2SN_Pos));

        /* Enable PLLI2S */
        RCC->CR |= RCC_CR_PLLI2SON;

        /* Wait till PLLI2S is ready */
        while ((RCC->CR & RCC_CR_PLLI2SRDY) == 0)
        {
        }

        /* Select PLL as system clock source */
        CFGRegister = RCC->CFGR;
        CFGRegister &= ~(RCC_CFGR_SW);
        CFGRegister |= (uint32_t)0x2 << RCC_CFGR_SW_Pos;
        RCC->CFGR = CFGRegister;

        /* Wait till PLL is used as system clock source */
        while ((RCC->CFGR & (uint32_t)RCC_CFGR_SWS) != ((uint32_t)0x2 << RCC_CFGR_SWS_Pos))
        {
        }
    }
    else
    {
        /* If HSI fails to start-up, the application will have wrong clock
             configuration. User can add here some code to deal with this error */
    }
}
#elif defined SYSCLK_HSI_PLL_FREQ_144MHz
/**
  * @brief  Sets System clock frequency and configure HCLK, PCLK2
  *         and PCLK1 prescalers.
  * @note   This function should be used only after reset.
  * @param  None
  * @retval None
  */
static void SetSysClockTo144_HSI_PLL(void)
{
    __IO uint32_t StartUpCounter = 0, HSIStatus = 0, CFGRegister = 0;
    /* SYSCLK, HCLK, PCLK2 and PCLK1 configuration*/
    /* Enable HSI */
    RCC->CR |= ((uint32_t)RCC_CR_HSION);

    /* Wait till HSI is ready and if Time out is reached exit */
    do
    {
        HSIStatus = RCC->CR & RCC_CR_HSIRDY;
        StartUpCounter++;
    } while ((HSIStatus == 0) && (StartUpCounter != HSI_STARTUP_TIMEOUT));

    if ((RCC->CR & RCC_CR_HSIRDY) != RESET)
    {
        HSIStatus = (uint32_t)0x01;
    }
    else
    {
        HSIStatus = (uint32_t)0x00;
    }

    if (HSIStatus == (uint32_t)0x01)
    {
        /* Configure Flash prefetch, Instruction cache, Data cache and wait state */
        FLASH->ACR = FLASH_ACR_PRFTEN | FLASH_ACR_ICEN | FLASH_ACR_DCEN | FLASH_ACR_LATENCY_5WS;

        /* HCLK = SYSCLK */
        RCC->CFGR |= RCC_CFGR_HPRE_DIV1;

        /* PCLK2 = HCLK */
        RCC->CFGR |= RCC_CFGR_PPRE2_DIV1;

        /* PCLK1 = HCLK */
        RCC->CFGR |= RCC_CFGR_PPRE1_DIV2;

        /*  PLL configuration: PLLCLK = HSI/16*288/2 = 144MHz */
        /* Clear */
        RCC->PLLCFGR &= ~(uint32_t)(((uint32_t)0x3F << RCC_PLLCFGR_PLLM_Pos) | ((uint32_t)0x1FF << RCC_PLLCFGR_PLLN_Pos) | ((uint32_t)0x03 << RCC_PLLCFGR_PLLP_Pos) \
                                    | ((uint32_t)0x01 << RCC_PLLCFGR_PLLSRC_Pos) | ((uint32_t)0x1F << RCC_PLLCFGR_PLLQ_Pos));
        /* Configure the main PLL */
        RCC->PLLCFGR |= (uint32_t)(((uint32_t)16 << RCC_PLLCFGR_PLLM_Pos) | ((uint32_t)288 << RCC_PLLCFGR_PLLN_Pos) | ((uint32_t)0 << RCC_PLLCFGR_PLLP_Pos) \
                                   | ((uint32_t)0 << RCC_PLLCFGR_PLLSRC_Pos) | ((uint32_t)7 << RCC_PLLCFGR_PLLQ_Pos));

        /* Enable PLL */
        RCC->CR |= RCC_CR_PLLON;

        /* Wait till PLL is ready */
        while ((RCC->CR & RCC_CR_PLLRDY) == 0)
        {
        }

        /* Clear PLLI2SCFGR */
        RCC->PLLI2SCFGR &= ~(uint32_t)(((uint32_t)0x01 << RCC_PLLI2SCFGR_PLLI2SR_EXT_Pos) | ((uint32_t)0x07 << RCC_PLLI2SCFGR_PLLI2SR_Pos) | ((uint32_t)0x01FF << RCC_PLLI2SCFGR_PLLI2SN_Pos));
        /* Configure the I2S clock = 288/2 = 144MHz */
        RCC->PLLI2SCFGR |= (((uint32_t)2 << RCC_PLLI2SCFGR_PLLI2SR_Pos) | ((uint32_t)288 << RCC_PLLI2SCFGR_PLLI2SN_Pos));

        /* Enable PLLI2S */
        RCC->CR |= RCC_CR_PLLI2SON;

        /* Wait till PLLI2S is ready */
        while ((RCC->CR & RCC_CR_PLLI2SRDY) == 0)
        {
        }

        /* Select PLL as system clock source */
        CFGRegister = RCC->CFGR;
        CFGRegister &= ~(RCC_CFGR_SW);
        CFGRegister |= (uint32_t)0x2 << RCC_CFGR_SW_Pos;
        RCC->CFGR = CFGRegister;

        /* Wait till PLL is used as system clock source */
        while ((RCC->CFGR & (uint32_t)RCC_CFGR_SWS) != ((uint32_t)0x2 << RCC_CFGR_SWS_Pos))
        {
        }
    }
    else
    {
        /* If HSI fails to start-up, the application will have wrong clock
             configuration. User can add here some code to deal with this error */
    }
}
#elif defined SYSCLK_HSI_PLL_FREQ_168MHz
/**
  * @brief  Sets System clock frequency and configure HCLK, PCLK2
  *         and PCLK1 prescalers.
  * @note   This function should be used only after reset.
  * @param  None
  * @retval None
  */
static void SetSysClockTo168_HSI_PLL(void)
{
    __IO uint32_t StartUpCounter = 0, HSIStatus = 0, CFGRegister = 0;
    /* SYSCLK, HCLK, PCLK2 and PCLK1 configuration*/
    /* Enable HSI */
    RCC->CR |= ((uint32_t)RCC_CR_HSION);

    /* Wait till HSI is ready and if Time out is reached exit */
    do
    {
        HSIStatus = RCC->CR & RCC_CR_HSIRDY;
        StartUpCounter++;
    } while ((HSIStatus == 0) && (StartUpCounter != HSI_STARTUP_TIMEOUT));

    if ((RCC->CR & RCC_CR_HSIRDY) != RESET)
    {
        HSIStatus = (uint32_t)0x01;
    }
    else
    {
        HSIStatus = (uint32_t)0x00;
    }

    if (HSIStatus == (uint32_t)0x01)
    {
        /* Configure Flash prefetch, Instruction cache, Data cache and wait state */
        FLASH->ACR = FLASH_ACR_PRFTEN | FLASH_ACR_ICEN | FLASH_ACR_DCEN | FLASH_ACR_LATENCY_6WS;

        /* HCLK = SYSCLK */
        RCC->CFGR |= RCC_CFGR_HPRE_DIV1;

        /* PCLK2 = HCLK */
        RCC->CFGR |= RCC_CFGR_PPRE2_DIV1;

        /* PCLK1 = HCLK */
        RCC->CFGR |= RCC_CFGR_PPRE1_DIV2;

        /*  PLL configuration: PLLCLK = HSI/16*336/2 = 168MHz */
        /* Clear */
        RCC->PLLCFGR &= ~(uint32_t)(((uint32_t)0x3F << RCC_PLLCFGR_PLLM_Pos) | ((uint32_t)0x1FF << RCC_PLLCFGR_PLLN_Pos) | ((uint32_t)0x03 << RCC_PLLCFGR_PLLP_Pos) \
                                    | ((uint32_t)0x01 << RCC_PLLCFGR_PLLSRC_Pos) | ((uint32_t)0x1F << RCC_PLLCFGR_PLLQ_Pos));
        /* Configure the main PLL */
        RCC->PLLCFGR |= (uint32_t)(((uint32_t)16 << RCC_PLLCFGR_PLLM_Pos) | ((uint32_t)336 << RCC_PLLCFGR_PLLN_Pos) | ((uint32_t)0 << RCC_PLLCFGR_PLLP_Pos) \
                                   | ((uint32_t)0 << RCC_PLLCFGR_PLLSRC_Pos) | ((uint32_t)7 << RCC_PLLCFGR_PLLQ_Pos));

        /* Enable PLL */
        RCC->CR |= RCC_CR_PLLON;

        /* Wait till PLL is ready */
        while ((RCC->CR & RCC_CR_PLLRDY) == 0)
        {
        }

        /* Clear PLLI2SCFGR */
        RCC->PLLI2SCFGR &= ~(uint32_t)(((uint32_t)0x01 << RCC_PLLI2SCFGR_PLLI2SR_EXT_Pos) | ((uint32_t)0x07 << RCC_PLLI2SCFGR_PLLI2SR_Pos) | ((uint32_t)0x01FF << RCC_PLLI2SCFGR_PLLI2SN_Pos));
        /* Configure the I2S clock = 336/2 = 168MHz */
        RCC->PLLI2SCFGR |= (((uint32_t)2 << RCC_PLLI2SCFGR_PLLI2SR_Pos) | ((uint32_t)336 << RCC_PLLI2SCFGR_PLLI2SN_Pos));

        /* Enable PLLI2S */
        RCC->CR |= RCC_CR_PLLI2SON;

        /* Wait till PLLI2S is ready */
        while ((RCC->CR & RCC_CR_PLLI2SRDY) == 0)
        {
        }

        /* Select PLL as system clock source */
        CFGRegister = RCC->CFGR;
        CFGRegister &= ~(RCC_CFGR_SW);
        CFGRegister |= (uint32_t)0x2 << RCC_CFGR_SW_Pos;
        RCC->CFGR = CFGRegister;

        /* Wait till PLL is used as system clock source */
        while ((RCC->CFGR & (uint32_t)RCC_CFGR_SWS) != ((uint32_t)0x2 << RCC_CFGR_SWS_Pos))
        {
        }
    }
    else
    {
        /* If HSI fails to start-up, the application will have wrong clock
             configuration. User can add here some code to deal with this error */
    }
}

#elif defined SYSCLK_FREQ_HSI_16M
/**
  * @brief  Selects HSI as System clock source and configure HCLK, PCLK2
  *         and PCLK1 prescalers.
  * @note   This function should be used only after reset.
  * @param  None
  * @retval None
  */
static void SetSysClockToHSI_16M(void)
{
    __IO uint32_t StartUpCounter = 0, HSIStatus = 0, CFGRegister = 0;

    /* SYSCLK, HCLK, PCLK2 and PCLK1 configuration */
    /* Enable HSI */
    RCC->CR |= ((uint32_t)RCC_CR_HSION);

    /* Wait till HSI is ready and if Time out is reached exit */
    do
    {
        HSIStatus = RCC->CR & RCC_CR_HSIRDY;
        StartUpCounter++;
    } while ((HSIStatus == 0) && (StartUpCounter != HSI_STARTUP_TIMEOUT));

    if ((RCC->CR & RCC_CR_HSIRDY) != RESET)
    {
        HSIStatus = (uint32_t)0x01;
    }
    else
    {
        HSIStatus = (uint32_t)0x00;
    }

    if (HSIStatus == (uint32_t)0x01)
    {
        /* Configure Flash prefetch, Instruction cache, Data cache and wait state */
        FLASH->ACR = FLASH_ACR_PRFTEN | FLASH_ACR_ICEN | FLASH_ACR_DCEN | FLASH_ACR_LATENCY_0WS;

        /* HCLK = SYSCLK */
        RCC->CFGR |= RCC_CFGR_HPRE_DIV1;

        /* PCLK2 = HCLK */
        RCC->CFGR |= RCC_CFGR_PPRE2_DIV1;

        /* PCLK1 = HCLK */
        RCC->CFGR |= RCC_CFGR_PPRE1_DIV1;

        /* Select HSI as system clock source */
        CFGRegister = RCC->CFGR;
        CFGRegister &= ~(RCC_CFGR_SW);
        CFGRegister |= (uint32_t)0x0 << RCC_CFGR_SW_Pos;
        RCC->CFGR = CFGRegister;

        /* Wait till HSI is used as system clock source */
        while ((RCC->CFGR & (uint32_t)RCC_CFGR_SWS) != ((uint32_t)0x0 << RCC_CFGR_SWS_Pos))
        {
        }
    }
    else
    {
        /* If HSI fails to start-up, the application will have wrong clock configuration. User can add here some code to deal with this error */
    }
}

#elif defined SYSCLK_FREQ_HSI_64M
/**
  * @brief  Selects HSI as System clock source and configure HCLK, PCLK2
  *         and PCLK1 prescalers.
  * @note   This function should be used only after reset.
  * @param  None
  * @retval None
  */
static void SetSysClockToHSI_64M(void)
{
    __IO uint32_t StartUpCounter = 0, HSIStatus = 0, CFGRegister = 0;

    /* SYSCLK, HCLK, PCLK2 and PCLK1 configuration */
    /* Enable HSI64M */
    RCC->CR2 |= ((uint32_t)RCC_CR2_HSI64ON);

    /* Wait till HSI is ready and if Time out is reached exit */
    do
    {
        HSIStatus = RCC->CR2 & RCC_CR2_HSI64RDY;
        StartUpCounter++;
    } while ((HSIStatus == 0) && (StartUpCounter != HSI_STARTUP_TIMEOUT));

    if ((RCC->CR & RCC_CR_HSIRDY) != RESET)
    {
        HSIStatus = (uint32_t)0x01;
    }
    else
    {
        HSIStatus = (uint32_t)0x00;
    }

    if (HSIStatus == (uint32_t)0x01)
    {
        /* Configure Flash prefetch, Instruction cache, Data cache and wait state */
        FLASH->ACR = FLASH_ACR_PRFTEN | FLASH_ACR_ICEN | FLASH_ACR_DCEN | FLASH_ACR_LATENCY_2WS;

        /* HCLK = SYSCLK */
        RCC->CFGR |= RCC_CFGR_HPRE_DIV1;

        /* PCLK2 = HCLK */
        RCC->CFGR |= RCC_CFGR_PPRE2_DIV1;

        /* PCLK1 = HCLK */
        RCC->CFGR |= RCC_CFGR_PPRE1_DIV1;

        /* Select system clock source */
        RCC->CFGR3 |= RCC_CFGR3_ESSS;

        /* Select HSI64 as system clock source */
        CFGRegister = RCC->CFGR3;
        CFGRegister &= (uint32_t)((uint32_t)~(RCC_CFGR3_ESW));
        CFGRegister |= (uint32_t)0x2 << RCC_CFGR3_ESW_Pos;
        RCC->CFGR3 = CFGRegister;

        /* Wait till HSI64 is used as system clock source */
        while ((RCC->CFGR3 & (uint32_t)RCC_CFGR3_ESWS) != ((uint32_t)0x2 << RCC_CFGR3_ESWS_Pos))
        {
        }
    }
    else
    {
        /* If HSI fails to start-up, the application will have wrong clock configuration. User can add here some code to deal with this error */
    }
}

#elif defined SYSCLK_FREQ_LSI
/**
  * @brief  Selects LSI as System clock source and configure HCLK, PCLK2
  *         and PCLK1 prescalers.
  * @note   This function should be used only after reset.
  * @param  None
  * @retval None
  */
static void SetSysClockToLSI(void)
{
    __IO uint32_t StartUpCounter = 0, LSIStatus = 0, CFGRegister = 0;

    /* SYSCLK, HCLK, PCLK2 and PCLK1 configuration */
    /* Enable LSI */
    RCC->CSR |= RCC_CSR_LSION;

    /* Wait till LSI is ready and if Time out is reached exit */
    do
    {
        LSIStatus = RCC->CSR & RCC_CSR_LSIRDY;
        StartUpCounter++;
    } while ((LSIStatus == 0) && (StartUpCounter != 0xFFFF));

    if ((RCC->CSR & RCC_CSR_LSIRDY) != RESET)
    {
        LSIStatus = (uint32_t)0x01;
    }
    else
    {
        LSIStatus = (uint32_t)0x00;
    }

    if (LSIStatus == (uint32_t)0x01)
    {
        /* Configure Flash prefetch, Instruction cache, Data cache and wait state */
        FLASH->ACR = FLASH_ACR_PRFTEN | FLASH_ACR_ICEN | FLASH_ACR_DCEN | FLASH_ACR_LATENCY_0WS;

        /* HCLK = SYSCLK */
        RCC->CFGR |= RCC_CFGR_HPRE_DIV1;

        /* PCLK2 = HCLK */
        RCC->CFGR |= RCC_CFGR_PPRE2_DIV1;

        /* PCLK1 = HCLK */
        RCC->CFGR |= RCC_CFGR_PPRE1_DIV1;

        /* Select system clock source */
        RCC->CFGR3 |= RCC_CFGR3_ESSS;

        /* Select LSI as system clock source */
        CFGRegister = RCC->CFGR3;
        CFGRegister &= (uint32_t)((uint32_t)~(RCC_CFGR3_ESW));
        CFGRegister |= (uint32_t)0x1 << RCC_CFGR3_ESW_Pos;
        RCC->CFGR3 = CFGRegister;

        /* Wait till LSI is used as system clock source */
        while ((RCC->CFGR3 & (uint32_t)RCC_CFGR3_ESWS) != ((uint32_t)0x1 << RCC_CFGR3_ESWS_Pos))
        {
        }
    }
    else
    {
        /* If LSI fails to start-up, the application will have wrong clock configuration. User can add here some code to deal with this error */
    }
}

#elif defined SYSCLK_FREQ_LSE
/**
  * @brief  Selects LSE as System clock source and configure HCLK, PCLK2
  *         and PCLK1 prescalers.
  * @note   This function should be used only after reset.
  * @param  None
  * @retval None
  */
static void SetSysClockToLSE(void)
{
    __IO uint32_t StartUpCounter = 0, LSEStatus = 0, CFGRegister = 0;

    /* SYSCLK, HCLK, PCLK2 and PCLK1 configuration */
    /* Enable LSE */
    RCC_APB1PeriphClockCmd( RCC_APB1Periph_PWR, ENABLE );
    PWR->CR |= PWR_CR_DBP;

    //RCC->BDCR |= RCC_LSE_Bypass | RCC_LSE_ON;
    RCC->BDCR |= RCC_LSE_ON;

    /* Wait till LSE is ready and if Time out is reached exit */
    do
    {
        LSEStatus = RCC->BDCR & RCC_BDCR_LSERDY;
        StartUpCounter++;
    } while ((LSEStatus == 0) && (StartUpCounter != 0xFFFFF));

    if ((RCC->BDCR & RCC_BDCR_LSERDY) != RESET)
    {
        LSEStatus = (uint32_t)0x01;
    }
    else
    {
        LSEStatus = (uint32_t)0x00;
    }

    if (LSEStatus == (uint32_t)0x01)
    {
        /* Configure Flash prefetch, Instruction cache, Data cache and wait state */
        FLASH->ACR = FLASH_ACR_PRFTEN | FLASH_ACR_ICEN | FLASH_ACR_DCEN | FLASH_ACR_LATENCY_0WS;

        /* HCLK = SYSCLK */
        RCC->CFGR |= RCC_CFGR_HPRE_DIV1;

        /* PCLK2 = HCLK */
        RCC->CFGR |= RCC_CFGR_PPRE2_DIV1;

        /* PCLK1 = HCLK */
        RCC->CFGR |= RCC_CFGR_PPRE1_DIV1;

        /* Select system clock source */
        RCC->CFGR3 |= RCC_CFGR3_ESSS;

        /* Select LSE as system clock source */
        CFGRegister = RCC->CFGR3;
        CFGRegister &= (uint32_t)((uint32_t)~(RCC_CFGR3_ESW));
        CFGRegister |= (uint32_t)0x0 << RCC_CFGR3_ESW_Pos;
        RCC->CFGR3 = CFGRegister;

        /* Wait till LSE is used as system clock source */
        while ((RCC->CFGR3 & (uint32_t)RCC_CFGR3_ESWS) != ((uint32_t)0x0 << RCC_CFGR3_ESWS_Pos))
        {
        }
    }
    else
    {
        /* If LSE fails to start-up, the application will have wrong clock configuration. User can add here some code to deal with this error */
    }
}

#elif defined SYSCLK_FREQ_EXTCLK

static void SetSysClockToEXTCLK(void)
{
    __IO uint32_t StartUpCounter = 0, HSIStatus = 0, CFGRegister = 0;

    GPIO_InitTypeDef GPIO_InitStructure;
    /* SYSCLK, HCLK, PCLK2 and PCLK1 configuration */
    /* Enable EXTCLK */
    /*Enable RCC_EXTCLK AF IO PA1/PB1/PB7/PC7*/

    /* Configure PA1  as clock input */
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA, ENABLE);

    GPIO_StructInit(&GPIO_InitStructure);
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_1;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    GPIO_PinAFConfig(GPIOA, GPIO_PinSource1, GPIO_AF_0);

    /* Configure Flash prefetch, Instruction cache, Data cache */
    FLASH->ACR = FLASH_ACR_PRFTEN | FLASH_ACR_ICEN | FLASH_ACR_DCEN;

    /* Flash wait state */
    FLASH->ACR &= (uint32_t)((uint32_t)~FLASH_ACR_LATENCY);

    if (HSE_VALUE <= 24000000)
    {
        FLASH->ACR |= (uint32_t)FLASH_ACR_LATENCY_0WS;
    }
    else if (HSE_VALUE <= 48000000)
    {
        FLASH->ACR |= (uint32_t)FLASH_ACR_LATENCY_1WS;
    }
    else if (HSE_VALUE <= 72000000)
    {
        FLASH->ACR |= (uint32_t)FLASH_ACR_LATENCY_2WS;
    }
    else if (HSE_VALUE <= 120000000)
    {
        FLASH->ACR |= (uint32_t)FLASH_ACR_LATENCY_4WS;
    }
    else if (HSE_VALUE <= 144000000)
    {
        FLASH->ACR |= (uint32_t)FLASH_ACR_LATENCY_5WS;
    }
    else if (HSE_VALUE <= 168000000)
    {
        FLASH->ACR |= (uint32_t)FLASH_ACR_LATENCY_6WS;
    }
    else
    {
        FLASH->ACR |= (uint32_t)FLASH_ACR_LATENCY_7WS;
    }

    /* HCLK = SYSCLK */
    RCC->CFGR |= RCC_CFGR_HPRE_DIV1;

    /* PCLK2 = HCLK */
    RCC->CFGR |= RCC_CFGR_PPRE2_DIV1;

    /* PCLK1 = HCLK */
    RCC->CFGR |= RCC_CFGR_PPRE1_DIV1;

    /* Select system clock source */
    RCC->CFGR3 |= RCC_CFGR3_ESSS;

    /* Select EXTCLK as system clock source */
    CFGRegister = RCC->CFGR3;
    CFGRegister &= (uint32_t)((uint32_t)~(RCC_CFGR3_ESW));
    CFGRegister |= (uint32_t)0x04 << RCC_CFGR3_ESW_Pos;
    RCC->CFGR3 = CFGRegister;

    /* Wait till EXTCLK is used as system clock source */
    while ((RCC->CFGR3 & (uint32_t)RCC_CFGR3_ESWS) != ((uint32_t)0x04 << RCC_CFGR3_ESWS_Pos))
    {
    }
}
#endif

/**
  * @}
  */

/**
  * @}
  */



