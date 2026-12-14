 #include "bsp_Gpio.h"

const BSP_GPIO_ConfigTypeDef BSP_GPIO_CONFIG[] =
{
    //GPIOF
    //egpioLed,									//PF6
    {
        GPIOF,
        RCC_AHB1Periph_GPIOF,
        GPIO_Pin_6,
        GPIO_Mode_OUT,
        GPIO_OType_PP,
        FALSE,
    },

    //LED1 (PD2,PC15)
    {RUN_LED_PORT, RCC_AHB1Periph_GPIOD, RUN_LED_PIN, GPIO_Mode_OUT, GPIO_PuPd_UP, FALSE}, //RUN_LED
    {POWER_LED_PORT, RCC_AHB1Periph_GPIOC, POWER_LED_PIN, GPIO_Mode_OUT, GPIO_PuPd_UP, TRUE}, //POWER_LED
};

void GPIO_TogglePin(GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin)
{
    /* Check the parameters */
    assert_param(IS_GPIO_ALL_PERIPH(GPIOx));
    assert_param(IS_GET_GPIO_PIN(GPIO_Pin));

    if ((GPIOx->IDR & GPIO_Pin) != (uint32_t)Bit_RESET)
    {
        GPIOx->BSRR = GPIO_Pin;
    }
    else
    {
        GPIOx->BRR = GPIO_Pin;
    }
}

void BSP_Gpio_Init(void)
{
    int i;
    GPIO_InitTypeDef	GPIO_InitStructure;
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA, ENABLE);
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOB, ENABLE);
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOC, ENABLE);
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOD, ENABLE);
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOE, ENABLE);
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOF, ENABLE);
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOH, ENABLE);

    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_UltraHigh;
    for (i = 0; i < sgpINVALID; i++)
    {
        GPIO_InitStructure.GPIO_Mode = BSP_GPIO_CONFIG[i].GPIO_MODE;
        GPIO_InitStructure.GPIO_PuPd= BSP_GPIO_CONFIG[i].GPIO_PULL_MODE;
        RCC->AHB1ENR |= BSP_GPIO_CONFIG[i].GPIO_CLK;
        GPIO_InitStructure.GPIO_Pin = BSP_GPIO_CONFIG[i].GPIO_PIN;

        GPIO_Init(BSP_GPIO_CONFIG[i].GPIO_PORT, &GPIO_InitStructure);

	 if(BSP_GPIO_CONFIG[i].InitValue)
	 {
        GPIO_WriteBit(BSP_GPIO_CONFIG[i].GPIO_PORT, BSP_GPIO_CONFIG[i].GPIO_PIN,BSP_GPIO_CONFIG[i].InitValue);
	 }
	 else
	 {
	    GPIO_WriteBit(BSP_GPIO_CONFIG[i].GPIO_PORT, BSP_GPIO_CONFIG[i].GPIO_PIN,BSP_GPIO_CONFIG[i].InitValue);
	 }
    }
}

// OUT PUT PIN IS LOW
void BSP_Gpio_Low(u8 id)
{
    int i;
    if (sgpINVALID == id)
    {
        for (i = 0; i < sgpINVALID; i++)
        {
            if (BSP_GPIO_CONFIG[i].GPIO_MODE == GPIO_OType_OD ||
                BSP_GPIO_CONFIG[i].GPIO_MODE == GPIO_OType_PP)
            	GPIO_WriteBit(BSP_GPIO_CONFIG[i].GPIO_PORT, BSP_GPIO_CONFIG[i].GPIO_PIN,GPIO_PIN_RESET);
        }
    }
    else
    {
        if (BSP_GPIO_CONFIG[id].GPIO_MODE == GPIO_OType_OD ||
            BSP_GPIO_CONFIG[id].GPIO_MODE == GPIO_OType_PP)
        	GPIO_WriteBit(BSP_GPIO_CONFIG[id].GPIO_PORT, BSP_GPIO_CONFIG[id].GPIO_PIN,GPIO_PIN_RESET);
    }
}

// OUPUT PIN IS HIG
void BSP_Gpio_High(u8 id)
{
    int i;
    if (sgpINVALID == id)
    {
        for (i = 0; i < sgpINVALID; i++)
        {
            if (BSP_GPIO_CONFIG[i].GPIO_MODE == GPIO_OType_OD ||
                BSP_GPIO_CONFIG[i].GPIO_MODE == GPIO_OType_PP)
            	GPIO_WriteBit(BSP_GPIO_CONFIG[i].GPIO_PORT, BSP_GPIO_CONFIG[i].GPIO_PIN,GPIO_PIN_SET);
        }
    }
   else
    {
        if (BSP_GPIO_CONFIG[id].GPIO_MODE == GPIO_OType_OD ||
            BSP_GPIO_CONFIG[id].GPIO_MODE == GPIO_OType_PP)
        	GPIO_WriteBit(BSP_GPIO_CONFIG[id].GPIO_PORT, BSP_GPIO_CONFIG[id].GPIO_PIN,GPIO_PIN_SET);
    }
}

void BSP_Gpio_Toggle(u8 id)
{
    if (BSP_GPIO_CONFIG[id].GPIO_MODE == GPIO_OType_OD ||
        BSP_GPIO_CONFIG[id].GPIO_MODE == GPIO_OType_PP)
    {
		GPIO_TogglePin(BSP_GPIO_CONFIG[id].GPIO_PORT, BSP_GPIO_CONFIG[id].GPIO_PIN);
	}
}

// gpio HIG will volume
u8 BSP_Gpio_GetBitValue(u8 id)
{
    if (id < sgpINVALID)
        return ((BSP_GPIO_CONFIG[id].GPIO_PORT->IDR & BSP_GPIO_CONFIG[id].GPIO_PIN) ? TRUE : FALSE);
    else
        return FALSE;
}

uint16_t Get_JTAG_ID(void)
{
    if(*(uint8_t *)(0xE00FFFE8)&0x08)
    {
        return ((*(uint8_t *)(0xE00FFFD0)&0x0F)<<8)|
            ((*(uint8_t *)(0xE00FFFE4)&0xFF)>>3)|
            ((*(uint8_t *)(0xE00FFFE8)&0x07)<<5)+1;
    }
    return 0;
}


u8 power_led_turn_flag = 0;
void power_led_red_turn(void)
{
    BSP_Gpio_High(RUN_LED);
    // BSP_Gpio_Low(RUN_LED); // power green On
    BSP_Gpio_High(POWER_LED); // power red Off
    if(power_led_turn_flag == 0)
    {
        power_led_turn_flag = 1;
        BSP_Gpio_Low(POWER_LED); // power red On
    }
    else
    {
        power_led_turn_flag = 0;
        BSP_Gpio_High(POWER_LED); // power red Off
    }
}


