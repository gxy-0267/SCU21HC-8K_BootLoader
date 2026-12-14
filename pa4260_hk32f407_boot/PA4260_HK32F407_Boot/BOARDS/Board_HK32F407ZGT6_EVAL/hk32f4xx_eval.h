/*******************************************************************************
* @copyright: Shenzhen Hangshun Chip Technology R&D Co., Ltd
* @filename:  hk32f4xx_eval.h
* @brief:     This file contains definitions for HK32F4xx_EVAL's Leds, push-buttons
*             and COM ports hardware resources.
* @author:    AE Team
*******************************************************************************/


/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __HK32F4XX_EVAL_H
#define __HK32F4XX_EVAL_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "hk32f4xx.h"

/** @addtogroup HK32_EVAL
  * @{
  */

/** @addtogroup HK32F4xx_EVAL
  * @{
  */

/** @addtogroup HK32F4xx_EVAL_LOW_LEVEL
  * @{
  */
  
/* Exported types ------------------------------------------------------------*/

/** @defgroup HK32F4xx_EVAL_LOW_LEVEL_Exported_Types
  * @{
  */
typedef enum
{
    LED_R = 0,
    LED_G = 1,
    LED_B = 2,
    LED1 = 3
} Led_TypeDef;

typedef enum
{
    KEY1_WAKEUP = 0,
    KEY2_TAMPER = 1
} Button_TypeDef;

typedef enum
{
    BUTTON_MODE_GPIO = 0,
    BUTTON_MODE_EXTI = 1
} ButtonMode_TypeDef;

typedef enum
{
    JOY_NONE = 0,
    JOY_SEL = 1,
    JOY_DOWN = 2,
    JOY_LEFT = 3,
    JOY_RIGHT = 4,
    JOY_UP = 5
} JOYState_TypeDef
;

typedef enum
{
    COM1 = 0
} COM_TypeDef;
/**
  * @}
  */

/* Exported constants --------------------------------------------------------*/

/** @defgroup HK32F4xx_EVAL_LOW_LEVEL_Exported_Constants
  * @{
  */

/**
  * @brief  Define for HK32F4xx_EVAL board
  */
#if !defined (USE_HK32F4xx_EVAL)
#define USE_HK32F4xx_EVAL
#endif

/** @addtogroup HK32F4xx_EVAL_LOW_LEVEL_LED
  * @{
  */
#define LEDn                             4

#define LED_R_PIN                        GPIO_Pin_6
#define LED_R_GPIO_PORT                  GPIOF
#define LED_R_GPIO_CLK                   RCC_AHB1Periph_GPIOF

#define LED_G_PIN                        GPIO_Pin_7
#define LED_G_GPIO_PORT                  GPIOF
#define LED_G_GPIO_CLK                   RCC_AHB1Periph_GPIOF

#define LED_B_PIN                        GPIO_Pin_8
#define LED_B_GPIO_PORT                  GPIOF
#define LED_B_GPIO_CLK                   RCC_AHB1Periph_GPIOF

#define LED1_PIN                         GPIO_Pin_3
#define LED1_GPIO_PORT                   GPIOC
#define LED1_GPIO_CLK                    RCC_AHB1Periph_GPIOC

/**
  * @}
  */

/** @addtogroup HK32F4xx_EVAL_LOW_LEVEL_BUTTON
  * @{
  */
#define BUTTONn                          2 /*!< Joystick pins are connected to 
                                                an IO Expander (accessible through 
                                                I2C1 interface) */

/**
 * @brief Wakeup push-button key1
 */
#define WAKEUP_KEY1_PIN                GPIO_Pin_0
#define WAKEUP_KEY1_GPIO_PORT          GPIOA
#define WAKEUP_KEY1_GPIO_CLK           RCC_AHB1Periph_GPIOA
#define WAKEUP_KEY1_EXTI_LINE          EXTI_Line0
#define WAKEUP_KEY1_EXTI_PORT_SOURCE   EXTI_PortSourceGPIOA
#define WAKEUP_KEY1_EXTI_PIN_SOURCE    EXTI_PinSource0
#define WAKEUP_KEY1_EXTI_IRQn          EXTI0_IRQn
#define WAKEUP_KEY1_EXTI_IRQHandler    EXTI0_IRQHandler

/**
 * @brief Tamper push-button key2
 */
#define TAMPER_KEY2_PIN                GPIO_Pin_13
#define TAMPER_KEY2_GPIO_PORT          GPIOC
#define TAMPER_KEY2_GPIO_CLK           RCC_AHB1Periph_GPIOC
#define TAMPER_KEY2_EXTI_LINE          EXTI_Line13
#define TAMPER_KEY2_EXTI_PORT_SOURCE   EXTI_PortSourceGPIOC
#define TAMPER_KEY2_EXTI_PIN_SOURCE    EXTI_PinSource13
#define TAMPER_KEY2_EXTI_IRQn          EXTI15_10_IRQn
#define TAMPER_KEY2_EXTI_IRQHandler    EXTI15_10_IRQHandler


/**
  * @}
  */

/** @addtogroup HK32F4xx_EVAL_LOW_LEVEL_COM
  * @{
  */
#define COMn                             1

/**
 * @brief Definition for COM port1, connected to USART1
 */
#define EVAL_COM1                        USART1
#define EVAL_COM1_CLK                    RCC_APB2Periph_USART1
#define EVAL_COM1_TX_PIN                 GPIO_Pin_9
#define EVAL_COM1_TX_GPIO_PORT           GPIOA
#define EVAL_COM1_TX_GPIO_CLK            RCC_AHB1Periph_GPIOA
#define EVAL_COM1_TX_SOURCE              GPIO_PinSource9
#define EVAL_COM1_TX_AF                  GPIO_AF_7
#define EVAL_COM1_RX_PIN                 GPIO_Pin_10
#define EVAL_COM1_RX_GPIO_PORT           GPIOA
#define EVAL_COM1_RX_GPIO_CLK            RCC_AHB1Periph_GPIOA
#define EVAL_COM1_RX_SOURCE              GPIO_PinSource10
#define EVAL_COM1_RX_AF                  GPIO_AF_7
#define EVAL_COM1_IRQn                   USART1_IRQn

/**
  * @}
  */

/** @addtogroup HK32F4xx_EVAL_LOW_LEVEL_SD_FLASH
  * @{
  */
/**
  * @brief  SD FLASH SDIO Interface
  */
#define SD_DETECT_PIN                    GPIO_Pin_13                 /* PH.13 */
#define SD_DETECT_GPIO_PORT              GPIOH                       /* GPIOH */
#define SD_DETECT_GPIO_CLK               RCC_AHB1Periph_GPIOH

#define SDIO_FIFO_ADDRESS                ((uint32_t)0x40012C80)
/**
  * @brief  SDIO Intialization Frequency (400KHz max)
  */
#define SDIO_INIT_CLK_DIV                ((uint8_t)0x76)
/**
  * @brief  SDIO Data Transfer Frequency (25MHz max)
  */
#define SDIO_TRANSFER_CLK_DIV            ((uint8_t)0x0)

#define SD_SDIO_DMA                   DMA2
#define SD_SDIO_DMA_CLK               RCC_AHB1Periph_DMA2

#define SD_SDIO_DMA_STREAM3           3
//#define SD_SDIO_DMA_STREAM6           6

#ifdef SD_SDIO_DMA_STREAM3
#define SD_SDIO_DMA_STREAM            DMA2_Stream3
#define SD_SDIO_DMA_CHANNEL           DMA_Channel_4
#define SD_SDIO_DMA_FLAG_FEIF         DMA_FLAG_FEIF3
#define SD_SDIO_DMA_FLAG_DMEIF        DMA_FLAG_DMEIF3
#define SD_SDIO_DMA_FLAG_TEIF         DMA_FLAG_TEIF3
#define SD_SDIO_DMA_FLAG_HTIF         DMA_FLAG_HTIF3
#define SD_SDIO_DMA_FLAG_TCIF         DMA_FLAG_TCIF3
#define SD_SDIO_DMA_IRQn              DMA2_STREAM3_IRQn
#define SD_SDIO_DMA_IRQHANDLER        DMA2_Stream3_IRQHandler
#elif defined SD_SDIO_DMA_STREAM6
#define SD_SDIO_DMA_STREAM            DMA2_Stream6
#define SD_SDIO_DMA_CHANNEL           DMA_Channel_4
#define SD_SDIO_DMA_FLAG_FEIF         DMA_FLAG_FEIF6
#define SD_SDIO_DMA_FLAG_DMEIF        DMA_FLAG_DMEIF6
#define SD_SDIO_DMA_FLAG_TEIF         DMA_FLAG_TEIF6
#define SD_SDIO_DMA_FLAG_HTIF         DMA_FLAG_HTIF6
#define SD_SDIO_DMA_FLAG_TCIF         DMA_FLAG_TCIF6
#define SD_SDIO_DMA_IRQn              DMA2_STREAM6_IRQn
#define SD_SDIO_DMA_IRQHANDLER        DMA2_Stream6_IRQHandler
#endif /* SD_SDIO_DMA_STREAM3 */

/**
  * @}
  */

/** @addtogroup HK32F4xx_EVAL_LOW_LEVEL_I2C_EE
  * @{
  */
/**
  * @brief  I2C EEPROM Interface pins
  */
#define sEE_I2C                          I2C1
#define sEE_I2C_CLK                      RCC_APB1Periph_I2C1
#define sEE_I2C_SCL_PIN                  GPIO_Pin_8                  /* PB.08 */
#define sEE_I2C_SCL_GPIO_PORT            GPIOB                       /* GPIOB */
#define sEE_I2C_SCL_GPIO_CLK             RCC_AHB1Periph_GPIOB
#define sEE_I2C_SCL_SOURCE               GPIO_PinSource8
#define sEE_I2C_SCL_AF                   GPIO_AF_4
#define sEE_I2C_SDA_PIN                  GPIO_Pin_9                  /* PB.09 */
#define sEE_I2C_SDA_GPIO_PORT            GPIOB                       /* GPIOB */
#define sEE_I2C_SDA_GPIO_CLK             RCC_AHB1Periph_GPIOB
#define sEE_I2C_SDA_SOURCE               GPIO_PinSource9
#define sEE_I2C_SDA_AF                   GPIO_AF_4
#define sEE_M24C64_32

#define sEE_I2C_DMA                      DMA1
#define sEE_I2C_DMA_CHANNEL              DMA_Channel_1
#define sEE_I2C_DMA_STREAM_TX            DMA1_Stream6
#define sEE_I2C_DMA_STREAM_RX            DMA1_Stream0
#define sEE_I2C_DMA_CLK                  RCC_AHB1Periph_DMA1
#define sEE_I2C_DR_Address               ((uint32_t)0x40005410)
#define sEE_USE_DMA

#define sEE_I2C_DMA_TX_IRQn              DMA1_STREAM6_IRQn
#define sEE_I2C_DMA_RX_IRQn              DMA1_STREAM0_IRQn
#define sEE_I2C_DMA_TX_IRQHandler        DMA1_Stream6_IRQHandler
#define sEE_I2C_DMA_RX_IRQHandler        DMA1_Stream0_IRQHandler
#define sEE_I2C_DMA_PREPRIO              0
#define sEE_I2C_DMA_SUBPRIO              0

#define sEE_TX_DMA_FLAG_FEIF             DMA_FLAG_FEIF6
#define sEE_TX_DMA_FLAG_DMEIF            DMA_FLAG_DMEIF6
#define sEE_TX_DMA_FLAG_TEIF             DMA_FLAG_TEIF6
#define sEE_TX_DMA_FLAG_HTIF             DMA_FLAG_HTIF6
#define sEE_TX_DMA_FLAG_TCIF             DMA_FLAG_TCIF6
#define sEE_RX_DMA_FLAG_FEIF             DMA_FLAG_FEIF0
#define sEE_RX_DMA_FLAG_DMEIF            DMA_FLAG_DMEIF0
#define sEE_RX_DMA_FLAG_TEIF             DMA_FLAG_TEIF0
#define sEE_RX_DMA_FLAG_HTIF             DMA_FLAG_HTIF0
#define sEE_RX_DMA_FLAG_TCIF             DMA_FLAG_TCIF0

#define sEE_DIRECTION_TX                 0
#define sEE_DIRECTION_RX                 1

/* Time constant for the delay caclulation allowing to have a millisecond
   incrementing counter. This value should be equal to (System Clock / 1000).
   ie. if system clock = 168MHz then sEE_TIME_CONST should be 168. */
#define sEE_TIME_CONST                   168
/**
  * @}
  */
/**
  * @}
  */

/* Exported macro ------------------------------------------------------------*/
/** @defgroup HK32F4xx_EVAL_LOW_LEVEL_Exported_Macros
  * @{
  */
/**
  * @}
  */

/* Exported functions ------------------------------------------------------- */
/** @defgroup HK32F4xx_EVAL_LOW_LEVEL_Exported_Functions
  * @{
  */
void HK_EVAL_LEDInit(Led_TypeDef Led);
void HK_EVAL_LEDOn(Led_TypeDef Led);
void HK_EVAL_LEDOff(Led_TypeDef Led);
void HK_EVAL_LEDToggle(Led_TypeDef Led);
void HK_EVAL_PBInit(Button_TypeDef Button, ButtonMode_TypeDef Button_Mode);
uint32_t HK_EVAL_PBGetState(Button_TypeDef Button);
void HK_EVAL_COMInit(COM_TypeDef COM, USART_InitTypeDef* USART_InitStruct);
void SD_LowLevel_DeInit(void);
void SD_LowLevel_Init(void);
void SD_LowLevel_DMA_TxConfig(uint32_t *BufferSRC, uint32_t BufferSize);
void SD_LowLevel_DMA_RxConfig(uint32_t *BufferDST, uint32_t BufferSize);
void sEE_LowLevel_DeInit(void);
void sEE_LowLevel_Init(void);
void sEE_LowLevel_DMAConfig(uint32_t pBuffer, uint32_t BufferSize, uint32_t Direction);
/**
  * @}
  */

#ifdef __cplusplus
}
#endif

#endif /*__HK32F4XX_EVAL_H */
/**
  * @}
  */

/**
  * @}
  */

/**
  * @}
  */

