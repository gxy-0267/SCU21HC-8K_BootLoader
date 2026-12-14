/*
 * PA1140.h
 *
 *  Created on: 2025 7 2
 *      Author: xuwj
 */
#ifndef  BSP_CONFIG_H
#define  BSP_CONFIG_H

#define  APPADDRESS         0x10000   //ƫ�Ƶ�ַ,���Ǿ��Ե�ַ
#define  READLOCK           0

#define USE_HAL_DRIVER
#define STM32F207xx

#include "main.h"
#include "hk32f4xx.h"
#include "cmsis_os.h"
#include <stdio.h>
#include <string.h>

enum 
{
	CMD_FEEDBACK_OK = 0x00,
	CMD_FEEDBACK_FAIL,
	CMD_FEEDBACK_NO_ACTION,
	CMD_FEEDBACK_OUT_RANGE,
	CMD_FEEDBACK_OUT_RANGE_EDID,
	CMD_FEEDBACK_MAX
};

typedef unsigned char                   u8;
typedef unsigned short                  u16;
typedef unsigned int                    u32;
typedef uint64_t                        u64;
typedef unsigned char                   BYTE, *PBYTE;
typedef unsigned short                  WORD, *PWORD;
typedef const                           BYTE *PCBYTE;
typedef short                           INT, *PINT, **PPINT;        // 16BIT
typedef unsigned int                    DWORD;                      // 32BIT

#define     TRUE                        1
#define     FALSE                       0
#define     GPIO_PIN_RESET              0
#define     GPIO_PIN_SET                1

#define 	EEP_IIC                     eI2CBus_EEPROM
#define 	EEP_INTNAL_FLASH            0x08008000//0x08008000
#define 	EEP_BACKUP_INTNAL_FLASH     0x0800E000


//����洢����
#define   PRODUCT_EEPROM                EEP_INTNAL_FLASH

#define DB_VER                          0x1818//�洢��ǰ�����ֽںͺ������ֽ�
#define SOFTWARE_VER                    "V1.0.0a"
#define PRODUCT_NAME                    "PA1140"
#define PRODUCT_TYPE                    "       "
#define DEFAULT_GUI_IP                  "192.168.000.200"
#define DEFAULT_GUI_GW                  "255.255.255.000"
#define DEFAULT_GUI_SM                  "192.168.000.001"

#define  NAME_LEN_MAX                   33
#define  TYPE_LEN_MAX                   40
#define  SOFT_VER_LEN_MAX               10
#define  GUI_IP_LEN_MAX                 (15+1)*4+18//���IP����

#define DEFAULT_UART1_BAUD              57600	//RS232
//Using printf
// #define  Console                        USART1

/*
 **********************************************************************************************************
�������
 **********************************************************************************************************
 */
//�������
#include "hk32f4xx.h"
#include "bsp_Gpio.h"
#include "bsp_uart.h"
#include "bsp_i2c.h"
#include "bsp_flash_eeprom.h"
#include "stmflash.h"
#include "main.h"
#include "bsp_MX25V1606F.h"

#include "usb_bsp.h"
#include "usbd_msc_core.h"
#include "usbd_usr.h"
#include "usbd_desc.h"
typedef u8 (*pFuncCallback)(u8 *pData, u16 pLen);
typedef struct cmd_uart_rx 
{
	u8 *cmdStr;
	pFuncCallback func;
} CmdUartRx_t;

/*
 **********************************************************************************************************
����
 **********************************************************************************************************
 */
void CmdParseProcess(void);
void bsp_message_process(u8 *pData, u16 pLen);
//unsigned int StrTrimSpaceEnterAndUpper(unsigned char *str_from,u32 from_len,unsigned char *str_to);
CmdUartRx_t* cmdMessageRx_find(u8 *cmdStr);
CmdUartRx_t* cmdMessageRx_findmodbus(uint8_t *cmdStr);
unsigned char* StrCmp(unsigned char *str1, unsigned char *str2, unsigned char *EndPoint); //USART1_rxprocesspoint ��βָ��


#endif
