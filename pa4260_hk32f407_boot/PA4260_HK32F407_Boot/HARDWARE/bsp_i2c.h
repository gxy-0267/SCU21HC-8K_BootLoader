#ifndef _IIC_BSP_I2C_H_
#define _IIC_BSP_I2C_H_
#include "App.h"

//DSP   功能码
#define Dsp_Mic_On                      0x05
#define Dsp_Mix_Control                 0x07
#define Dsp_Background_Music_Volume     0x08

//DSP   参数
#define Dsp_Mix_All_On                  0x00
#define Dsp_Mix_Only_Music              0x01
#define Dsp_Mix_Only_Mic                0x02


typedef enum
{
    eI2CBus_EEP = 0,
    eI2CBusINVALID,
} eI2CBUS_ID;
#define  eI2CBus_eep	0
#define  EEP_DevAddr	0xA0
//#define ENABLE      (0xFF)
//#define DISABLE     (0x00)
#define FLG_IIC_NORMAL               0x00
#define FLG_IIC_SHORT                   0x01                 // Used for Ri Short Read
#define FLG_IIC_SMBUS_SkipStop             0x02    // Don't release IIC Bus
#define FLG_IIC_NOSTOP              0x02    // Don't release IIC Bus
#define FLG_IIC_CONTD                0x04    // Continued from previous operation
#define FLG_IIC_WADDR               0x08   // reg addr is word type
#define FLG_IIC_9679I2C               0x10   // 9679 MCU I2C
#define FLG_IIC_NOREGADDR       0x20  // olny slave device  and  data
#define FLG_IIC_OLNYADDR          0x40  // olny address
#define FLG_IIC_NODEVICEADDR   0x80  // no read  address
#define FLG_IIC_SMBUS_SkipStart FLG_IIC_CONTD
#define FLG_IIC_SMBUS_DirectRead FLG_IIC_NODEVICEADDR|FLG_IIC_NOREGADDR   //no write address ,direct-reading  data
#define FLG_IIC_SMBUS_DataOnly  FLG_IIC_SMBUS_SkipStop|FLG_IIC_CONTD        // 3 = SMBUS_SkipStop | SMBUS_SkipStart
typedef enum
{
    rcSUCCESS,
    rcERROR,
    rcINVALID
}
eRESULT;
void bsp_I2CBusInit(void) ;
u8 i2c_WaitAck(u8 cBusId);
void i2c_Ack(u8 cBusId);
void i2c_NAck(u8 cBusId);
uint8_t I2C_EE_WaitDeviceStandbyState(uint8_t cBusId, uint8_t cDeviceAddress);
uint32_t I2C_readBytes(uint8_t cBusId, uint8_t* pBuffer, uint8_t cDeviceAddress, uint32_t wRegisterAddress, uint32_t wCount, uint8_t wFlags);
uint32_t I2C_writeBytes(uint8_t cBusId, uint8_t* pBuffer, uint8_t cDeviceAddress, uint32_t wRegisterAddress, uint32_t wCount, uint8_t wFlags);
#if  PRODUCT_EEPROM == EEP_IIC
void bsp_eeprom_readBytes( u32 _usAddress,u8 *_pReadBuf,u32 _usSize);
void bsp_eeprom_readByte  (u32 _usAddress,u8 *_pReadBuf);
void bsp_eeprom_writeBytes( u32 _usAddress,u8 *_pWriteBuf, u32  _usSize);
void bsp_eeprom_writeByte(u32 _usAddress,u8 *_pWriteBuf);
#endif
eRESULT dvDeviceBusRead(BYTE  cBusId,
                        BYTE  cDeviceAddress,
                        DWORD  wRegisterAddress,
                        DWORD  wCount,
                        PBYTE pacBuffer,
                        DWORD  wFlags);

// ---------------------------------------------------------------------------
eRESULT dvDeviceBusWrite(BYTE   cBusId,
                         BYTE   cDeviceAddress,
                         DWORD   wRegisterAddress,
                         DWORD   wCount,
                         PBYTE pacBuffer,
                         DWORD   wFlags);

#endif

