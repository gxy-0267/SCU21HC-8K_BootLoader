#include "App.h"


#define I2C_WRITE  0x00
#define I2C_READ   0x01

typedef struct
{
    GPIO_TypeDef *SCL_PORT;
    uint16_t	   SCL_PIN;
    GPIO_TypeDef *SDA_PORT;
    uint16_t       SDA_PIN;
}I2CBUS;

static I2CBUS m_acI2CBus[eI2CBusINVALID] =
{
    {
			GPIOB,
	        GPIO_Pin_6, // SCL
	        GPIOB,
	        GPIO_Pin_7, // SDA
	},
};


static  BYTE m_cI2C_Lock[eI2CBusINVALID];
#define halSetSDAPin(cBusId)    (m_acI2CBus[cBusId].SDA_PORT)->BSRR =m_acI2CBus[cBusId].SDA_PIN
#define halSetSCLPin(cBusId)    (m_acI2CBus[cBusId].SCL_PORT)->BSRR   =m_acI2CBus[cBusId].SCL_PIN
#define halClearSDAPin(cBusId)  (m_acI2CBus[cBusId].SDA_PORT)->BSRR =((m_acI2CBus[cBusId].SDA_PIN)<<16)
#define halClearSCLPin(cBusId)  (m_acI2CBus[cBusId].SCL_PORT)->BSRR =((m_acI2CBus[cBusId].SCL_PIN)<<16)
#define halGetSDAPin(cBusId)    (m_acI2CBus[cBusId].SDA_PORT->IDR &m_acI2CBus[cBusId].SDA_PIN)
#define halGetSCLPin(cBusId)    (m_acI2CBus[cBusId].SCL_PORT->IDR &m_acI2CBus[cBusId].SCL_PIN)

void bsp_I2CBusInit(void)
{
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA, ENABLE);
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOB, ENABLE);
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOC, ENABLE);
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOD, ENABLE);
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOE, ENABLE);
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOF, ENABLE);
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOH, ENABLE);

    BYTE cBusId = 0;
    for (cBusId = 0; cBusId < eI2CBusINVALID; cBusId++)
    {
        GPIO_InitTypeDef  GPIO_InitStructure;
        /* Configure I2C1 pins: SCL and SDA */
        GPIO_InitStructure.GPIO_Pin =  m_acI2CBus[cBusId].SDA_PIN;
        GPIO_InitStructure.GPIO_Speed = GPIO_Speed_UltraHigh;
        GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;
        GPIO_InitStructure.GPIO_OType = GPIO_OType_OD;
        GPIO_Init(m_acI2CBus[cBusId].SDA_PORT, &GPIO_InitStructure);
        GPIO_InitStructure.GPIO_Pin =   m_acI2CBus[cBusId].SCL_PIN;
        GPIO_InitStructure.GPIO_Speed = GPIO_Speed_UltraHigh;
        GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;
        GPIO_InitStructure.GPIO_OType = GPIO_OType_OD;
        GPIO_Init(m_acI2CBus[cBusId].SCL_PORT, &GPIO_InitStructure);
	    m_cI2C_Lock[cBusId]= 0;
    }
}

void I2C_delay(u8 cBusId)
{
    u8  i = 100; //这里可以优化速度,经测试最低到5还能写入 // 100
#if PRODUCT_EEPROM==EEP_IIC
    if(cBusId==eI2CBus_eep){
    	i=60;
    }
#endif
//	if(cBusId==eI2CBus_9539)
//	{
//    	i=60;
//    }
    while(i--);
}

//-----------------------------------------------------------------------------------

//i2c start
void i2c_Start(u8 cBusId)
{
	//当SCL高电平时，SDA出现一个下跳沿表示I2C总线启动信号

	halSetSDAPin(cBusId);
	halSetSCLPin(cBusId);
	I2C_delay(cBusId);
	halClearSDAPin(cBusId);
	I2C_delay(cBusId);
	halClearSCLPin(cBusId);
	I2C_delay(cBusId);
}

//i2c stop
void i2c_Stop(u8 cBusId)
{
	//当SCL高电平是�?SDA出现一个上跳沿表示I2C总线停止信号
	halClearSDAPin(cBusId);
	halSetSCLPin(cBusId);
	I2C_delay(cBusId);
	halSetSDAPin(cBusId);
	I2C_delay(cBusId);
}

//i2c send byte
void i2c_SendByte(u8 cBusId, u8 _ucByte)
{
	u8 i;
	for (i = 0; i < 8; i++)
	{
      if (_ucByte & 0x80) {
    	  halSetSDAPin(cBusId);
      }else{
    	  halClearSDAPin(cBusId);
      }
        I2C_delay(cBusId);
		halSetSCLPin(cBusId);
	    I2C_delay(cBusId);
		halClearSCLPin(cBusId);

		if (i == 7)
		{
			halSetSDAPin(cBusId);
		}
		_ucByte <<= 1;
		  I2C_delay(cBusId);
	}
}

//i2c receive byte
u8 i2c_ReadByte(u8 cBusId)
{
	u8 i, value = 0;
	for (i = 0; i < 8; i++)
	{
		value <<= 1;
		halSetSCLPin(cBusId);
		I2C_delay(cBusId);
		if (halGetSDAPin(cBusId))
		{
			value++;
		}
		halClearSCLPin(cBusId);
		I2C_delay(cBusId);
	}
	return value;
}

#define halConfigSDAInput(cBusId) m_acI2CBus[cBusId].SDA_PORT->MODER &= ~(0b11 << (2 * m_acI2CBus[cBusId].SDA_PIN))
  // 示例代码：配置SDA引脚为开漏输出模式
 #define halConfigSDAOutput(cBusId) \
    do { \
      (m_acI2CBus[cBusId].SDA_PORT)->MODER &= ~(0b11 << (2 * m_acI2CBus[cBusId].SDA_PIN)); \
      (m_acI2CBus[cBusId].SDA_PORT)->MODER |= (0b01 << (2 * m_acI2CBus[cBusId].SDA_PIN)); \
      (m_acI2CBus[cBusId].SDA_PORT)->OTYPER |= (1 << m_acI2CBus[cBusId].SDA_PIN); \
    } while (0)
  
uint32_t I2C_readBytes(uint8_t cBusId, uint8_t* pBuffer, uint8_t cDeviceAddress, uint32_t wRegisterAddress, uint32_t wCount, uint8_t wFlags)
{
  uint32_t i = 0;
  i2c_Start(cBusId);
  i2c_SendByte(cBusId, cDeviceAddress|I2C_WRITE);
  if (i2c_WaitAck(cBusId) != 0){
    DBG_printf(("[R DEV %d]: I2C write device addr fail0!!!\r\n", cBusId));
    goto cmd_fail;
  }

  if(wFlags)      //设备地址16位
  {
    i2c_SendByte(cBusId, (uint8_t)(wRegisterAddress>>8));
    if (i2c_WaitAck(cBusId) != 0){
      DBG_printf(("[R DEV %d]: I2C write reg addr fail1!!!\r\n", cBusId));
      goto cmd_fail;
    }
  }

  i2c_SendByte(cBusId, (uint8_t)(wRegisterAddress&0xFF));
  if (i2c_WaitAck(cBusId) != 0){
    DBG_printf(("[R DEV %d]: I2C write reg addr fail2!!!\r\n", cBusId));
    goto cmd_fail;
  }
//  i2c_Stop(cBusId);  //
  i2c_Start(cBusId);
  i2c_SendByte(cBusId, cDeviceAddress|I2C_READ);
  if (i2c_WaitAck(cBusId) != 0){
    DBG_printf(("[R DEV %d]: I2C write device addr fail3!!!\r\n", cBusId));
    goto cmd_fail;
  }

  for (i = 0; i < wCount; i++)
  {
    pBuffer[i] = i2c_ReadByte(cBusId);
    if (i != wCount - 1)
    {
      i2c_Ack(cBusId);
    }
    else
    {
      i2c_NAck(cBusId);
    }
  }

  i2c_Stop(cBusId);
  return TRUE;
  
  cmd_fail:
    i2c_Stop(cBusId);
    return FALSE;
}

//write bytes
uint32_t I2C_writeBytes(uint8_t cBusId, uint8_t* pBuffer, uint8_t cDeviceAddress, uint32_t wRegisterAddress, uint32_t wCount, uint8_t wFlags)
{
  uint32_t  i = 0;
  i2c_Start(cBusId);
  i2c_SendByte(cBusId, cDeviceAddress|I2C_WRITE);

  if (i2c_WaitAck(cBusId) != 0){
    DBG_printf(("[W DEV %d]: I2C write device addr fail0!!!\r\n", cBusId));
    goto cmd_fail;
  }

  if(wFlags)
  {
    i2c_SendByte(cBusId, (uint8_t)( wRegisterAddress>>8));
    if (i2c_WaitAck(cBusId) != 0){
      DBG_printf(("[W DEV %d]: I2C write reg addr fail1!!!\r\n", cBusId));
      goto cmd_fail;
    }
  }

  i2c_SendByte(cBusId, (uint8_t)( wRegisterAddress&0xFF));
  if (i2c_WaitAck(cBusId) != 0){
    DBG_printf(("[W DEV %d]: I2C write reg addr fail2!!!\r\n", cBusId));
    goto cmd_fail;
  }

  for (i = 0; i < wCount; i++)
  {
    i2c_SendByte(cBusId, pBuffer[i]);
    if (i2c_WaitAck(cBusId) != 0){
      DBG_printf(("[W DEV %d]: I2C write data fail3!!!\r\n", cBusId));
      goto cmd_fail;
    }
  }

  i2c_Stop(cBusId);
  return TRUE;
  
  cmd_fail:
    i2c_Stop(cBusId);
    return FALSE;
}

uint8_t I2C_EE_WaitDeviceStandbyState(uint8_t cBusId, uint8_t cDeviceAddress)      
{
  for(uint32_t i = 0; i < 1000; i++){
    i2c_Start(cBusId);
    i2c_SendByte(cBusId, cDeviceAddress|I2C_WRITE);
    if(i2c_WaitAck(cBusId) == 0){
      i2c_Stop(cBusId);
      return TRUE;
    }
  }
  i2c_Stop(cBusId);
  //DBG_printf("[DEV %d]: I2C wait EEPROM fail!!!\r\n", cBusId);
  return FALSE;
}

//i2c wait ack
u8 i2c_WaitAck(u8 cBusId)
{
	u8 ret;

	halSetSDAPin(cBusId);
	I2C_delay(cBusId);
	halSetSCLPin(cBusId);
	I2C_delay(cBusId);
	ret = (halGetSDAPin(cBusId))?1:0;
	halClearSCLPin(cBusId);
	I2C_delay(cBusId);

	return ret;
}

//i2c ack
void i2c_Ack(u8 cBusId)
{

	halClearSDAPin(cBusId);
	I2C_delay(cBusId);
	halSetSCLPin(cBusId);
	I2C_delay(cBusId);
	halClearSCLPin(cBusId);
	I2C_delay(cBusId);
	halSetSDAPin(cBusId);

}

//i2c nack
void i2c_NAck(u8 cBusId)
{
	halSetSDAPin(cBusId);
	I2C_delay(cBusId);
	halSetSCLPin(cBusId);
	I2C_delay(cBusId);
	halClearSCLPin(cBusId);
	I2C_delay(cBusId);
}

//check device
u8  i2c_CheckDevice(u8 cBusId, u8 _Address)
{
	u8 ucAck;

	if((halGetSDAPin(cBusId))&&(halGetSCLPin(cBusId)))
	{
		i2c_Start(cBusId);
		i2c_SendByte(cBusId, _Address|I2C_WRITE);
		ucAck = i2c_WaitAck(cBusId);
		i2c_Stop(cBusId);
		return ucAck;
	}

	return 1;
}

//read bytes
eRESULT dvDeviceBusRead(u8 cBusId, BYTE  cDeviceAddress,\
		DWORD  wRegisterAddress, DWORD  wCount,BYTE* pacBuffer, DWORD  wFlags)
{
	//.osThreadSuspendAll();
	u32 i = 0;
	u8 retry_cnt=0;
	i2c_retry:
	retry_cnt++;
	i2c_Start( cBusId);
	i2c_SendByte( cBusId, (cDeviceAddress&0xFE));
	if (i2c_WaitAck( cBusId) != 0)
	{
		DBG_printf(("[R DEV %d]: I2C write device addr fail  Dev:%02x Reg:%04x\r\n", cBusId,cDeviceAddress,wRegisterAddress));
		goto i2c_fail;
	}

	if(wFlags&FLG_IIC_WADDR)
	{
		i2c_SendByte( cBusId, (u8)( wRegisterAddress>>8));
		if (i2c_WaitAck( cBusId) != 0)
		{
			DBG_printf(("[R DEV %d]: I2C write reg addr fail\r\n", cBusId));
			goto i2c_fail;
		}
	}

	i2c_SendByte( cBusId, (u8)( wRegisterAddress&0xFF));
	if (i2c_WaitAck( cBusId) != 0)
	{
		DBG_printf(("[R DEV %d]: I2C write reg addr fail\r\n", cBusId));
		goto i2c_fail;
	}

	i2c_Start( cBusId);
	i2c_SendByte( cBusId, (cDeviceAddress|0x01));
	if (i2c_WaitAck( cBusId) != 0)
	{
		DBG_printf(("[R DEV %d]: I2C write device addr fail\r\n",  cBusId));
		goto i2c_fail;
	}

	for (i = 0; i < wCount; i++)
	{
		pacBuffer[i] = i2c_ReadByte( cBusId);
		if (i != wCount - 1)
		{
			i2c_Ack( cBusId);
		}
		else
		{
			i2c_NAck( cBusId);
		}
	}

	i2c_Stop( cBusId);
	//.osThreadResumeAll();
	return rcSUCCESS;

	i2c_fail:
	i2c_Stop( cBusId);
	if(retry_cnt<3){
		goto i2c_retry;
	}
	//.osThreadResumeAll();
	return rcERROR;
}

//write bytes
eRESULT dvDeviceBusWrite(u8 cBusId, BYTE   cDeviceAddress,\
		 DWORD   wRegisterAddress, DWORD   wCount,PBYTE  pacBuffer,DWORD   wFlags)
{
	//.osThreadSuspendAll();
	u32  i = 0;
	u8 retry_cnt=0;
	i2c_retry:
	retry_cnt++;
	i2c_Start(cBusId);

	i2c_SendByte(cBusId, (cDeviceAddress&0xFF));

	if (i2c_WaitAck(cBusId) != 0)
	{
		DBG_printf(("[W DEV %d]: I2C write device addr fail  Dev:%02x Reg:%04x\r\n", cBusId,cDeviceAddress,wRegisterAddress));
		//User_printf(("uVolume_address_SUCESS"));
		goto i2c_fail;
	}

	if(wFlags&FLG_IIC_WADDR)
	{
		i2c_SendByte(cBusId, (u8)( wRegisterAddress>>8));
		if (i2c_WaitAck(cBusId) != 0)
		{
			DBG_printf(("[W DEV %d]: I2C write reg addr fail  Dev:%02x Reg:%04x\r\n", cBusId,cDeviceAddress,wRegisterAddress));
			goto i2c_fail;
		}
	}

	i2c_SendByte(cBusId, (u8)( wRegisterAddress&0xFF));
	if(i2c_WaitAck(cBusId) != 0)
	{
		DBG_printf(("[W DEV %d]: I2C write reg addr fail  Dev:%02x Reg:%04x\r\n", cBusId,cDeviceAddress,wRegisterAddress));
		goto i2c_fail;
	}

	for (i = 0; i < wCount; i++)
	{
		i2c_SendByte(cBusId,pacBuffer[i]);
		if (i2c_WaitAck(cBusId) != 0)
		{
			DBG_printf(("[W DEV %d]: I2C write data fail\r\n", cBusId));
			goto i2c_fail;
		}
	}
	i2c_Stop(cBusId);
	//.osThreadResumeAll();
	return rcSUCCESS;

	i2c_fail:
	i2c_Stop(cBusId);
	if(retry_cnt<3){//ԭ��Ϊ3
		goto i2c_retry;
	}
//2020	 User_printf(("uVolume_address_FAIL"));
	//.osThreadResumeAll();
	return rcERROR;
}

#if  PRODUCT_EEPROM ==EEP_IIC
// EEP
#define  EEP_PAGE_SIZE   256
#define  EEP_IIC_BUS_ID   eI2CBus_eep

void bsp_eeprom_readBytes( u32 _usAddress,u8 *_pReadBuf,u32 _usSize){
	u8 dev_addr = (((_usAddress&(1<<16))==(1<<16))?2:0) | 0xA0;

	u16 firstpagesize=EEP_PAGE_SIZE-(_usAddress%EEP_PAGE_SIZE);
	u16 pagenum=0;
	u16 lastpagesize=0;
	if(_usSize>firstpagesize){
		HAL_Delay(5);
     dvDeviceBusRead(EEP_IIC_BUS_ID,dev_addr,_usAddress,firstpagesize,_pReadBuf,(WORD)FLG_IIC_WADDR);
    _usAddress+=firstpagesize;
    _pReadBuf+=firstpagesize;
    _usSize-=firstpagesize;
    pagenum=(_usSize)/EEP_PAGE_SIZE;
    lastpagesize=(_usSize)%EEP_PAGE_SIZE;
	}else{
		HAL_Delay(5);
		dvDeviceBusRead(EEP_IIC_BUS_ID,dev_addr,_usAddress,_usSize,_pReadBuf,(WORD)FLG_IIC_WADDR);
		return;
	}

	u16 index=0;
	for(index=0;index<=pagenum;index++){
		if(index==pagenum){
			 HAL_Delay(5);
			 dvDeviceBusRead(EEP_IIC_BUS_ID,dev_addr,_usAddress+EEP_PAGE_SIZE*index,lastpagesize,_pReadBuf+EEP_PAGE_SIZE*index,(WORD)FLG_IIC_WADDR);
		}else{
			 HAL_Delay(5);
			 dvDeviceBusRead(EEP_IIC_BUS_ID,dev_addr,_usAddress+EEP_PAGE_SIZE*index,EEP_PAGE_SIZE,_pReadBuf+EEP_PAGE_SIZE*index,(WORD)FLG_IIC_WADDR);
		}
	}
}
void bsp_eeprom_readByte(u32 _usAddress,u8 *_pReadBuf){
	u16 _usSize=1;
	u8 dev_addr = (((_usAddress&(1<<16))==(1<<16))?2:0) | 0xA0;
	 HAL_Delay(5);
	dvDeviceBusRead(EEP_IIC_BUS_ID,dev_addr,_usAddress,_usSize,_pReadBuf,(WORD)FLG_IIC_WADDR);
}
void bsp_eeprom_writeBytes(u32 _usAddress,u8 *_pWriteBuf, u32  _usSize){
	u8 dev_addr = (((_usAddress&(1<<16))==(1<<16))<<1) | 0xA0;
	u16 firstpagesize=EEP_PAGE_SIZE-(_usAddress%EEP_PAGE_SIZE);
		u16 pagenum=0;
		u16 lastpagesize=0;
		if(_usSize>firstpagesize){
		 HAL_Delay(5);
	     dvDeviceBusWrite(EEP_IIC_BUS_ID,dev_addr,_usAddress,firstpagesize,_pWriteBuf,(WORD)FLG_IIC_WADDR);
	    _usAddress+=firstpagesize;
	    _pWriteBuf+=firstpagesize;
	    _usSize-=firstpagesize;
	    pagenum=(_usSize)/EEP_PAGE_SIZE;
	    lastpagesize=(_usSize)%EEP_PAGE_SIZE;
		}else{
			HAL_Delay(5);
			dvDeviceBusWrite(EEP_IIC_BUS_ID,dev_addr,_usAddress,_usSize,_pWriteBuf,(WORD)FLG_IIC_WADDR);
			return;
		}
		u16 index=0;
		for(index=0;index<=pagenum;index++){
			if(index==pagenum){
				HAL_Delay(5);
				 dvDeviceBusWrite(EEP_IIC_BUS_ID,dev_addr,_usAddress+EEP_PAGE_SIZE*index,lastpagesize,_pWriteBuf+EEP_PAGE_SIZE*index,(WORD)FLG_IIC_WADDR);
			}else{
				HAL_Delay(5);
				 dvDeviceBusWrite(EEP_IIC_BUS_ID,dev_addr,_usAddress+EEP_PAGE_SIZE*index,EEP_PAGE_SIZE,_pWriteBuf+EEP_PAGE_SIZE*index,(WORD)FLG_IIC_WADDR);
			}
		}
}

void bsp_eeprom_writeByte(u32 _usAddress,u8 *_pWriteBuf){
	 u16  _usSize=1;
	 u8  dev_addr = (((_usAddress&(1<<16))==(1<<16))<<1) | 0xA0;
	 HAL_Delay(5);
	 dvDeviceBusWrite(EEP_IIC_BUS_ID,dev_addr,_usAddress,_usSize,_pWriteBuf,(WORD)FLG_IIC_WADDR);
}
#endif


