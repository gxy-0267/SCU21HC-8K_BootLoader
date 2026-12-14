// drv_usart3.h
#ifndef __DRV_USART3_H
#define __DRV_USART3_H

#include "hk32f4xx.h"
#include "bsp_config.h"
#include <stdio.h>
#include <stdarg.h>

#define USART3_BUFFER_SIZE     1024*5
#define USART3_BAND  115200

extern volatile uint8_t  USART3_RxBuffer[USART3_BUFFER_SIZE];
extern volatile uint16_t USART3_RxCount;
extern volatile uint8_t  USART3_TxBuffer[USART3_BUFFER_SIZE];
extern volatile uint16_t USART3_TxCount;
extern volatile uint16_t USART3_TxLength;
extern const uint32_t baudrate_table[];

void USART3_Init(void);
void USART3_SendData(uint8_t *pData, uint16_t Length);
void USART3_SendString(char *str);
void USART3_SendByte(uint8_t data);
void USART3_ProcessReceivedData(void);
void USART3_SetBaudRate(uint8_t index);
void USART3_Printf(const char *format, ...);


typedef void (*cmd_handler_t)(char **args, int arg_count);

typedef struct {
    const char *cmd_str;
    cmd_handler_t cmd_func;
} CMD_RX_UART_T;

#define  Console                        USART3

// 波特率枚举定义
typedef enum {
    BAUD_2400   = 0,  // 2400
    BAUD_4800   = 1,  // 4800
    BAUD_9600   = 2,  // 9600
    BAUD_19200  = 3,  // 19200
    BAUD_38400  = 4,  // 38400
    BAUD_57600  = 5,  // 57600
    BAUD_115200 = 6,  // 115200
    BAUD_MAX    = 7   // 预留
} USART3_BaudRate_t;


#endif /* __DRV_USART3_H */
