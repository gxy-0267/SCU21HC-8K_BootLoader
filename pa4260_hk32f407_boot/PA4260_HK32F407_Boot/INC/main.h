/*******************************************************************************
* @copyright: Shenzhen Hangshun Chip Technology R&D Co., Ltd
* @filename:  main.h
* @brief:     This file contains all the functions prototypes for the main.c file.
* @author:    AE Team
*******************************************************************************/


/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "hk32f4xx_conf.h"
#include "hk32f4xx_eval.h"

/* Exported types ------------------------------------------------------------*/
/* Exported constants --------------------------------------------------------*/
/* Exported macro ------------------------------------------------------------*/
#define ADC_CHANNEL              ADC_Channel_12
#define ADC_CHANNEL_GPIO_CLK     RCC_AHB1Periph_GPIOC
#define ADC_PIN                  GPIO_Pin_2
#define ADC_PORT                 GPIOC
#define ADC_CDR_ADDRESS          ((uint32_t)0x40012308)
/* Exported functions ------------------------------------------------------- */
void TimingDelay_Decrement(void);
void Delay(__IO uint32_t nTime);

#ifdef __cplusplus
}
#endif

#endif /*__MAIN_H */

