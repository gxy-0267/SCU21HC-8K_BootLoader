/*******************************************************************************
* @copyright: Shenzhen Hangshun Chip Technology R&D Co., Ltd
* @filename:  main.c
* @brief:     This file provides the template example.
* @author:    AE Team
* @version:   V1.0.0/2024-7-10
*             1.Initial version
* @log:
*******************************************************************************/


/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "cmsis_os.h"
#include "App.h"

/** @addtogroup HK32F4xx_StdPeriph_Examples
  * @{
  */

/** @addtogroup ADC_3ADCsDMA
  * @{
  */
  
static uint32_t TimingDelay = 0;
static RCC_ClocksTypeDef RCC_Clocks;  
  /**
  * @brief  Called by SysTick_Handler() periodically.
  * @param  None
  * @retval None
  */
void TimingDelay_Decrement(void)
{
    if (TimingDelay != 0x00)
    {
        TimingDelay--;
    }
}

/**
  * @brief  Set a precise delay with systick timer.
  * @param  nTime: ms number
  * @retval None
  */
void Delay(__IO uint32_t nTime)
{
    TimingDelay = nTime;

    while (TimingDelay != 0)
	{
	}
}

/**
  * @brief  Main program.
  * @param  None
  * @retval None
  */
int main(void)
{
    /*!< At this stage the microcontroller clock setting is already configured,
       this is done through SystemInit() function which is called from startup
       files (startup_hk32f4xx.s) before to branch to
       application main.
       To reconfigure the default setting of SystemInit() function, refer to
       system_hk32f4xx.c file
     */
    SystemInit();
    /* SysTick end of count event each 10ms */
    RCC_GetClocksFreq(&RCC_Clocks);
    SysTick_Config(RCC_Clocks.HCLK_Frequency / 1000);
    App_Init();
   
//    while (1)
//    {
//       
//    }
}
