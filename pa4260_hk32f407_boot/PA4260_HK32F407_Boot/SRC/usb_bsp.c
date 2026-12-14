/*******************************************************************************
* @copyright: Shenzhen Hangshun Chip Technology R&D Co., Ltd
* @filename:  usb_bsp.c
* @brief:     This file is responsible to offer board support package and is
*             configurable by user.
* @author:    AE Team
* @version:   V1.0.0/2024-07-19
*             1.Initial version
* @log:
*******************************************************************************/


/* Includes ------------------------------------------------------------------*/
#include "usb_bsp.h"

/** @addtogroup HK32_USB_OTG_DEVICE_LIBRARY
  * @{
  */

/** @defgroup USB_BSP
* @brief This file is responsible to offer board support package
* @{
*/

/** @defgroup USB_BSP_Private_TypesDefinitions
* @{
*/
/* Private typedef -----------------------------------------------------------*/
/**
* @}
*/


/** @defgroup USB_BSP_Private_Defines
* @{
*/
/* Private define ------------------------------------------------------------*/
/**
* @}
*/


/** @defgroup USB_BSP_Private_Macros
* @{
*/
/* Private macro -------------------------------------------------------------*/
/**
* @}
*/

/** @defgroup USBH_BSP_Private_Variables
* @{
*/
/* Private variables ---------------------------------------------------------*/
/**
* @}
*/

/** @defgroup USBH_BSP_Private_FunctionPrototypes
* @{
*/
/* Private function prototypes -----------------------------------------------*/
/**
* @}
*/

/** @defgroup USB_BSP_Private_Functions
* @{
*/
/* Private functions ---------------------------------------------------------*/

/**
  * @brief  USB_OTG_BSP_Init
  *         Initializes BSP configurations
  * @param  None
  * @retval None
  */
void USB_OTG_BSP_Init(USB_OTG_CORE_HANDLE * pdev)
{

    GPIO_InitTypeDef GPIO_InitStructure;

#ifdef USE_ULPI_PHY             /* ULPI */

    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA | RCC_AHB1Periph_GPIOB |
                           RCC_AHB1Periph_GPIOC | RCC_AHB1Periph_GPIOE,
                           ENABLE);


    GPIO_PinAFConfig(GPIOA, GPIO_PinSource3, GPIO_AF_10);  /* D0 */
    GPIO_PinAFConfig(GPIOA, GPIO_PinSource5, GPIO_AF_10);  /* CLK */
    GPIO_PinAFConfig(GPIOB, GPIO_PinSource0, GPIO_AF_10);  /* D1 */
    GPIO_PinAFConfig(GPIOB, GPIO_PinSource1, GPIO_AF_10);  /* D2 */
    GPIO_PinAFConfig(GPIOB, GPIO_PinSource5, GPIO_AF_10);  /* D7 */
    GPIO_PinAFConfig(GPIOB, GPIO_PinSource10, GPIO_AF_10); /* D3 */
    GPIO_PinAFConfig(GPIOB, GPIO_PinSource11, GPIO_AF_10); /* D4 */
    GPIO_PinAFConfig(GPIOB, GPIO_PinSource12, GPIO_AF_10); /* D5 */
    GPIO_PinAFConfig(GPIOB, GPIO_PinSource13, GPIO_AF_10); /* D6 */
    GPIO_PinAFConfig(GPIOC, GPIO_PinSource3, GPIO_AF_10);  /* NXT */
    GPIO_PinAFConfig(GPIOC, GPIO_PinSource2, GPIO_AF_10);  /* DIR */
    GPIO_PinAFConfig(GPIOC, GPIO_PinSource0, GPIO_AF_10);  /* STP */

    /* CLK D0 */
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_5 | GPIO_Pin_3;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_UltraHigh;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;
    GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL;
    GPIO_Init(GPIOA, &GPIO_InitStructure);



    /* D1 D2 D3 D4 D5 D6 D7 */
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_1 |
                                  GPIO_Pin_5 | GPIO_Pin_10 | GPIO_Pin_11 | GPIO_Pin_12 | GPIO_Pin_13;
    GPIO_Init(GPIOB, &GPIO_InitStructure);

    /* STP DIR NXT */
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_2 | GPIO_Pin_3;
    GPIO_Init(GPIOC, &GPIO_InitStructure);

    /* Enable OTGHS and ULPI clock */
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_OTG_HS |
                           RCC_AHB1Periph_OTG_HS_ULPI, ENABLE);

    /* reset ULPI PHY */
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_3;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;
    GPIO_Init(GPIOE, &GPIO_InitStructure);

    GPIO_ResetBits(GPIOE, GPIO_Pin_3);
    USB_OTG_BSP_mDelay(2);
    GPIO_SetBits(GPIOE, GPIO_Pin_3);

#else


    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOB, ENABLE);

    //GPIO_InitStructure.GPIO_Pin = GPIO_Pin_12 | GPIO_Pin_14 | GPIO_Pin_15;
	
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_14 | GPIO_Pin_15;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_UltraHigh;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;
    GPIO_Init(GPIOB, &GPIO_InitStructure);

//    GPIO_PinAFConfig(GPIOB, GPIO_PinSource12, GPIO_AF_12);
    GPIO_PinAFConfig(GPIOB, GPIO_PinSource14, GPIO_AF_12);
    GPIO_PinAFConfig(GPIOB, GPIO_PinSource15, GPIO_AF_12);

//    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_13;
//    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_UltraHigh;
//    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN;
//    GPIO_Init(GPIOB, &GPIO_InitStructure);

    /* USB OTG HS ULPI clock Disabled */
    RCC_AHB1PeriphClockLPModeCmd(RCC_AHB1Periph_OTG_HS_ULPI, DISABLE);

    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_OTG_HS, ENABLE);

#endif
}

void USB_Reconnect_Simulation(void)
{
    // 1. 保存当前的配置（可选），或者直接重新配置
    // 目的：让 USB_DP (PB14) 和 USB_DM (PB15) 脱离 USB 外设控制，变成普通 GPIO
    
    GPIO_InitTypeDef GPIO_InitStructure;

    // 开启 GPIOA 时钟（防止之前被关闭）
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOB, ENABLE);

    // 2. 配置为推挽输出
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_14 | GPIO_Pin_15;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;      // 关键：设为输出模式
    GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;     // 推挽输出
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_UltraHigh;
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL;   // 无上下拉
    GPIO_Init(GPIOB, &GPIO_InitStructure);

    // 3. 模拟断开：将两根线都拉低
    // 对于全速 USB 设备，D+ 平时是高电平，D- 是低电平。
    // 只要 D+ 拉低一段时间，主机就会识别为断开。
    GPIO_ResetBits(GPIOB, GPIO_Pin_14 | GPIO_Pin_15);

    // 4. 保持断开状态一段时间
    // USB 规范要求通常至少需要几毫秒到几十毫秒，这里给 50ms-100ms 确保稳定
    Delay(100); 

    // 5. 模拟插入：恢复引脚配置为 USB 复用功能
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_14 | GPIO_Pin_15;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;        // 恢复为复用功能
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_UltraHigh;
    GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL;
    GPIO_Init(GPIOB, &GPIO_InitStructure);

    // 6. 重新映射引脚到 USB
    GPIO_PinAFConfig(GPIOB, GPIO_PinSource14, GPIO_AF_12);
    GPIO_PinAFConfig(GPIOB, GPIO_PinSource15, GPIO_AF_12);

    // 7. 复位 USB 外设寄存器（可选，但建议加上，确保内部逻辑也是干净的）
    // 注意：先 Enable 再 Disable 是产生复位脉冲的标准写法
    RCC_APB1PeriphResetCmd(RCC_AHB1Periph_OTG_HS, ENABLE);
    RCC_APB1PeriphResetCmd(RCC_AHB1Periph_OTG_HS, DISABLE);

    // 8. 重新初始化 USB 协议栈
    // 必须调用你的 USB 库初始化函数，否则只有电平变了，协议栈没工作也不行
    // 例如：USB_Init(); 或者 USBD_Start(); 
    // 具体取决于你用的 USB 库（标准库、USB Device Library 等）
}

/**
  * @brief  USB_OTG_BSP_EnableInterrupt
  *         Enable USB Global interrupt
  * @param  None
  * @retval None
  */
void USB_OTG_BSP_EnableInterrupt(USB_OTG_CORE_HANDLE * pdev)
{
    NVIC_InitTypeDef NVIC_InitStructure;

    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_1);
#ifdef USE_USB_OTG_HS
    NVIC_InitStructure.NVIC_IRQChannel = OTG_HS_IRQn;
#else
    NVIC_InitStructure.NVIC_IRQChannel = OTG_FS_IRQn;
#endif
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 3;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);
#ifdef USB_OTG_HS_DEDICATED_EP1_ENABLED
    //NVIC_PriorityGroupConfig(NVIC_PriorityGroup_1);
    NVIC_InitStructure.NVIC_IRQChannel = OTG_HS_EP1_OUT_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 2;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);

    //NVIC_PriorityGroupConfig(NVIC_PriorityGroup_1);
    NVIC_InitStructure.NVIC_IRQChannel = OTG_HS_EP1_IN_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);
#endif

#ifdef USB_OTG_HS_LOW_PWR_MGMT_SUPPORT
//    EXTI_InitTypeDef EXTI_InitStructure;

//    /* enable the PWR clock */
//    RCC_APB1PeriphClockCmd(RCC_APB1Periph_PWR, ENABLE);

//    EXTI_ClearITPendingBit(EXTI_Line20);

//    EXTI_InitStructure.EXTI_Line = EXTI_Line20;
//    EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Interrupt;
//    EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Rising;
//    EXTI_InitStructure.EXTI_LineCmd = ENABLE;
//    EXTI_Init(&EXTI_InitStructure);

//    EXTI_ClearITPendingBit(EXTI_Line20);

//    NVIC_InitStructure.NVIC_IRQChannel = OTG_HS_WKUP_IRQn;
//    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;
//    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 5;
//    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
//    NVIC_Init(&NVIC_InitStructure);

//    EXTI_ClearITPendingBit(EXTI_Line20);
#endif
}


/* This value is set for SYSCLK = 168 MHZ, User can adjust this value
     * depending on used SYSCLK frequency */
#define count_us   55

/**
  * @brief  USB_OTG_BSP_uDelay
  *         This function provides delay time in micro sec
  * @param  usec : Value of delay required in micro sec
  * @retval None
  */
void USB_OTG_BSP_uDelay(const uint32_t usec)
{
    uint32_t count = count_us * usec;

    do
    {
        if (--count == 0)
        {
            return;
        }
    } while (1);
}


/**
  * @brief  USB_OTG_BSP_mDelay
  *         This function provides delay time in milli sec
  * @param  msec : Value of delay required in milli sec
  * @retval None
  */
void USB_OTG_BSP_mDelay(const uint32_t msec)
{
    USB_OTG_BSP_uDelay(msec * 1000);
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

