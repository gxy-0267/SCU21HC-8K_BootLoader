#ifndef __DRV_USART_H
#define __DRV_USART_H

#include "hk32f4xx.h"
#include "bsp_config.h"

#define USART_BUFFER_SIZE     1024
#define USART_BAND  115200

#define DEBUG_PRINTF printf
#define CMD_PRINTF printf

extern volatile uint8_t  USART_RxBuffer[USART_BUFFER_SIZE];
extern volatile uint16_t USART_RxCount;
extern volatile uint8_t  USART_TxBuffer[USART_BUFFER_SIZE];
extern volatile uint16_t USART_TxCount;
extern volatile uint16_t USART_TxLength;


void USART1_Init(void);
void USART1_SendData(uint8_t *pData, uint16_t Length);
void USART1_SendString(char *str);
void USART1_Printf(const char *format, ...);

#define DBG_printf(x)   do{printf x; printf("\r\n");}while(0)
#define dbg_printf

// int LOG_Printf(const char * __restrict format, ...);
int CMD_Printf(const char * __restrict format, ...);
int printf_null(const char * __restrict format, ...);

// #define ENABLE_QUEUE_PRINTF
#ifdef ENABLE_QUEUE_PRINTF
    #define QUEUE_PRINTF(...)    printf(__VA_ARGS__)
#else
    #define QUEUE_PRINTF(...)    ((void)0)   // 完全空操作，参数不求值
#endif


extern int (*DBG_PRINTF)(const char * __restrict format, ...);
// extern int (*LOG_PRINTF)(const char * __restrict format, ...);
// extern int (*CMD_PRINTF)(const char * __restrict format, ...);

#endif /* __DRV_USART_H */

