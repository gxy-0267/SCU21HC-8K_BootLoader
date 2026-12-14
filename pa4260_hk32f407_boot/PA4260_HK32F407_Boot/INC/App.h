/*
 * Product.h
 *
 *  Created on: 2025年7月12日
 *      Author: xuwj
 */

#ifndef _USER_APP_H_
#define _USER_APP_H_

/*************************************************************************/
/*
 * 设置产品型号
 */
/**************************************************************************************/
//设备型号
#include "bsp_config.h"


//类型定义

#ifndef TRUE
	#define TRUE  1
#endif

#ifndef FALSE
	#define FALSE 0
#endif

typedef unsigned char               u8;
typedef unsigned short              u16;
typedef unsigned int                u32;
typedef unsigned char               uint8_t;
typedef unsigned short              uint16_t;
typedef unsigned int                uint32_t;

typedef unsigned char               BYTE, *PBYTE;
typedef unsigned short              WORD, *PWORD;
typedef const                       BYTE *PCBYTE;
typedef void                        VOID, *PVOID;
#ifndef NULL
	#define NULL ((void *) 0)
#endif

#define SYS_EVENT_ERR_IDLE          0x00000000
#define SYS_EVENT_RUN_APP           0x00000001
#define SYS_EVENT_ERR_READY         0x00000100
#define SYS_EVENT_ERR_SUCCESS       0x00000200
#define SYS_EVENT_ERR_UNKOWN        0x00000400
#define SYS_EVENT_ERR_FLASH         0x00000800
#define SYS_EVENT_ERR_APP           0x00001000
#define SYS_EVENT_ERR_NOAPP         0x00002000
#define SYS_EVENT_ERR_LARGE         0x00004000
#define SYS_EVENT_ERR_ADDRERR       0x00008000
#define SYS_EVENT_ERR_NOREMOTE      0x00010000

#define  DECODE_ON  TRUE
#define  PROTECTREAD_BOOT  TRUE//TRUE
#define  PROTECTUUID_BOOT  FALSE//TRUE

#if PROTECTUUID_BOOT==TRUE
void Product_ProtectProcess1();
void Product_ProtectProcess2();
#define  PROTECTUUID1 Product_ProtectProcess1();
#define  PROTECTUUID2 Product_ProtectProcess2();
#endif

extern  u32  APP_ADDR;
extern u32 addr_write_aps;
#define GetFlashValue(addr) 	(*((volatile uint32_t*)(addr)))
typedef void (*Fun_t)(void);

extern volatile uint32_t system_info ;
extern volatile uint32_t system_status;

extern volatile uint32_t  FLASH_START_ADDR;
extern volatile uint32_t  FLASH_UART_BAUDRATE;
#define FLASH_STORE_APPRUN_ADDR				        0x08001000
#define FLASH_STORE_UART_BAUDRATE_ADDR				0x08001004
#define FLASH_SIZE              			        (100*1024*1024)  // 100M
#define FLASH_PAGE_SIZE         			        (1024*2)         // 2k Bytes per page
#define FLASH_WAIT_TIMEOUT      			        100000


#define Version "V1.0.0"

u8 Decode_Bin(u8 *data,u32 len);
void app_init(void);
void app_process(void);
void usb_reset(void);
int8_t app_STORAGE_Write_FS(uint8_t lun, uint8_t *buf, uint32_t blk_addr, uint16_t blk_len);
int8_t app_STORAGE_Read_FS(uint8_t lun, uint8_t *buf, uint32_t blk_addr, uint16_t blk_len);
int8_t app_STORAGE_GetCapacity_FS(uint8_t lun, uint32_t *block_num, uint16_t *block_size);
void uart1_init(void);
void uart6_init(void);

void App_Init(void); //初始化CurProduct
u8 u32HEXAsiToDEC(u8 *posasi, u32 *value);
#endif /* PRODUCT_H_ */
