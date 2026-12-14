
#include "bsp_74ls595.h"

typedef struct
{
    GPIO_TypeDef *ST_PORT;
    uint16_t       ST_PIN;
    GPIO_TypeDef *SH_PORT;
    uint16_t       SH_PIN;
    GPIO_TypeDef *SD_PORT;
    uint16_t      SD_PIN;
} LS595BUS;
static LS595BUS m_acLS595Bus[eLS595BusINVALID] =
{

    //eBus74LS595LCD
    {
        GPIOD,
        GPIO_PIN_2, //STCP
        GPIOD,
        GPIO_PIN_1,  // SHCP
        GPIOD,
        GPIO_PIN_0,  // SDATA
    },

};
static void Devicels595Bus_delay(void)
{
    u8 i = 10; //这里可以优化速度   ，经测试最低到5还能写入  
    while (i)
    {
        i--;
    }
}
#define halSetSHPin(cBusId)  (m_acLS595Bus[cBusId].SH_PORT)->BSRR =m_acLS595Bus[cBusId].SH_PIN;Devicels595Bus_delay()
#define halSetSDPin(cBusId)  (m_acLS595Bus[cBusId].SD_PORT)->BSRR =m_acLS595Bus[cBusId].SD_PIN;Devicels595Bus_delay()
#define halSetSTPin(cBusId)  (m_acLS595Bus[cBusId].ST_PORT)->BSRR =m_acLS595Bus[cBusId].ST_PIN;Devicels595Bus_delay()
#define halClearSHPin(cBusId)  (m_acLS595Bus[cBusId].SH_PORT)->BSRR =(m_acLS595Bus[cBusId].SH_PIN<<16);Devicels595Bus_delay()
#define halClearSDPin(cBusId)  (m_acLS595Bus[cBusId].SD_PORT)->BSRR =(m_acLS595Bus[cBusId].SD_PIN<<16);Devicels595Bus_delay()
#define halClearSTPin(cBusId)  (m_acLS595Bus[cBusId].ST_PORT)->BSRR =(m_acLS595Bus[cBusId].ST_PIN<<16);Devicels595Bus_delay()
void BSP_595BusInit(void)
{
    BYTE cBusId = 0;
    GPIO_InitTypeDef  GPIO_InitStructure;
    for (cBusId = 0; cBusId < eLS595BusINVALID; cBusId++)
    {
        //SHCP
        GPIO_InitStructure.Speed = GPIO_SPEED_FAST;
        GPIO_InitStructure.Mode = GPIO_MODE_OUTPUT_PP;
        GPIO_InitStructure.Pin =  m_acLS595Bus[cBusId].SH_PIN;
        HAL_GPIO_Init(m_acLS595Bus[cBusId].SH_PORT, &GPIO_InitStructure);

        //SDATA
        GPIO_InitStructure.Speed = GPIO_SPEED_FAST;
        GPIO_InitStructure.Mode = GPIO_MODE_OUTPUT_PP;
        GPIO_InitStructure.Pin =   m_acLS595Bus[cBusId].SD_PIN;
        HAL_GPIO_Init(m_acLS595Bus[cBusId].SD_PORT, &GPIO_InitStructure);

        //STCP
        GPIO_InitStructure.Speed = GPIO_SPEED_FAST;
        GPIO_InitStructure.Mode = GPIO_MODE_OUTPUT_PP;
        GPIO_InitStructure.Pin =   m_acLS595Bus[cBusId].ST_PIN;
        HAL_GPIO_Init(m_acLS595Bus[cBusId].ST_PORT, &GPIO_InitStructure);
    }
}
void dvDevicels595BusWrite(BYTE  cBus,
                           BYTE* pacBuffer,int Len,BYTE flg)
{
    unsigned char i = 0;
    halClearSDPin(cBus);                              //clean all port
    halClearSHPin(cBus);
    halClearSTPin(cBus);
    for(int index=0;index<Len;index++,pacBuffer++){
    for (i = 0; i < 8; i++)
    {
    	if(flg==FLG_595_LSB){
        if ((*pacBuffer) & 0x01)
        {
            halSetSDPin(cBus); //    higth
        }
        else
        {
            halClearSDPin(cBus);   //   low
        }
        halSetSHPin(cBus);
        halClearSHPin(cBus);
        (*pacBuffer) >>= 1;
    	}else if(flg==FLG_595_HSB){
            if ((*pacBuffer) & 0x80)
            {
                halSetSDPin(cBus); //    higth
            }
            else
            {
                halClearSDPin(cBus);   //   low
            }
            halSetSHPin(cBus);
            halClearSHPin(cBus);
            (*pacBuffer) <<= 1;
    	}
    }
    }
    halSetSTPin(cBus);
    halClearSDPin(cBus);                            //clean all port
    halClearSHPin(cBus);
    halClearSTPin(cBus);
}
u8 HC595temp[HC595_INSTANCES]={0xFF,0xFF,0xFF};


