//FILE: bsp_Gpio.h

#ifndef __BSP_GPIO_H__
#define __BSP_GPIO_H__
#include "App.h"

typedef struct
{
	GPIO_TypeDef	    *GPIO_PORT;
	uint32_t		     GPIO_CLK;
	uint32_t		     GPIO_PIN;
	uint32_t             GPIO_MODE;
	uint32_t             GPIO_PULL_MODE;
	u8                   InitValue;
}BSP_GPIO_ConfigTypeDef;


#define RUN_LED_PIN        GPIO_Pin_2
#define RUN_LED_PORT       GPIOD

#define POWER_LED_PIN        GPIO_Pin_15
#define POWER_LED_PORT       GPIOC


typedef enum
{
/*
	* CONFIGURATION: Add user input events here */
	egpioLed,									//PF6

	RUN_LED,										//PD2
	POWER_LED,										//PC15
	
	sgpINVALID,						       			//used for enumerated type range
													// checking (DO NOT REMOVE)
} eSTM32_GPIO;

void BSP_Gpio_Init(void);
void BSP_Gpio_Low(u8 id);
void BSP_Gpio_High(u8 id);
u8 BSP_Gpio_GetBitValue(u8 id);
void BSP_Gpio_Low_CEC(u8 id);
void BSP_Gpio_High_CEC(u8 id);
u8 BSP_DIP_GetValue(void);
u8 BSP_Gpio_GetBitValue_CEC(u8 id);
void BSP_Gpio_Toggle(u8 id);

void BSP_RST_GSV2006(u8 id);
void BSP_RST_GSV2008(u8 id);



void BSP_Gpio_Switch_RxIICBUS(u8 id);
void BSP_Gpio_Switch_TxIICBUS(u8 id);
void BSP_Gpio_Switch_SCDCIICBUS(u8 id);
void  bsp_Gpio_Send_To_610SRX(u8 id,u8 *buff,u32 len);

#endif

