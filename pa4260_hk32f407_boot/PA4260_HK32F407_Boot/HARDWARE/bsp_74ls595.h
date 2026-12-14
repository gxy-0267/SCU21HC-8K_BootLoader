#ifndef _BSP_595_H_
#define _BSP_595_H_
#include "Product.h"

#define HC595_INSTANCES    3
typedef enum
{
    eBus74LS595LCD=0,
    eLS595BusINVALID,
} eLS595BUS_ID;

#define FLG_595_LSB            0x01//从低位开始写
#define FLG_595_HSB           0x02//从高位开始写


void BSP_595BusInit(void);
void dvDevicels595BusWrite(BYTE  cBus,BYTE* pacBuffer,int Len,BYTE flg);


#endif
