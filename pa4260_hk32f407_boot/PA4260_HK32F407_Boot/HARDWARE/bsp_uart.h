#ifndef _BSP_UART_H_
#define _BSP_UART_H_
#include "App.h"

typedef struct MessageBox{
	unsigned char*  Start;
	unsigned short  Len;
	unsigned char*  Last;
	unsigned char*  First;
}MessageBox;

//.#define USING_DEBUG

/* define Baud rate */
#define BAUD_RATE_2400                  2400
#define BAUD_RATE_4800                  4800
#define BAUD_RATE_9600                  9600
#define BAUD_RATE_19200                 19200
#define BAUD_RATE_38400                 38400
#define BAUD_RATE_57600                 57600
#define BAUD_RATE_115200                115200
#define BAUD_RATE_115200                115200
#define BAUD_RATE_128000                128000
#define BAUD_RATE_230400                230400
#define BAUD_RATE_256000                256000
#define BAUD_RATE_460800                460800
#define BAUD_RATE_921600                921600
#define BAUD_RATE_1382400               1382400


#define UART1_RX_BUFF_LEN  		(1024)*5 	//定义最大接收字节数
#define UART2_RX_BUFF_LEN  		1921 	//定义最大接收字节数
#define UART3_RX_BUFF_LEN  		1921 	//定义最大接收字节数
#define UART4_RX_BUFF_LEN  		1921 	//定义最大接收字节数
#define UART5_RX_BUFF_LEN  		1921 	//定义最大接收字节数
#define UART6_RX_BUFF_LEN  		1921 	//定义最大接收字节数


#define MessageBuffLen              UART1_RX_BUFF_LEN
#define MESSBOXLEN                  20
extern  MessageBox myMessageBox[MESSBOXLEN];//指令集和,用于接收
extern  u8 Uart1_Rx[UART1_RX_BUFF_LEN];
extern  u16 g_uart1_rx_count;

//#define  huart1  DMA2_Stream2;

/* USART1 */
#ifdef USING_UART1
extern u8 Uart1_Rx[UART1_RX_BUFF_LEN];
extern UART_HandleTypeDef  huart1;
extern DMA_HandleTypeDef  hdma_usart1_rx;
extern DMA_HandleTypeDef  hdma_usart1_tx;
#endif


#ifdef USING_UART6
extern u8 Uart6_Rx[UART6_RX_BUFF_LEN];
extern UART_HandleTypeDef  huart6;
extern DMA_HandleTypeDef  hdma_usart6_rx;
extern DMA_HandleTypeDef  hdma_usart6_tx;
#endif

#ifdef USING_DEBUG
#define RS232_printf(x) do{printf x; printf("\r\n");}while(0)
#define dbg_printf(x)    do{printf x; printf("\r\n");}while(0)
#define USB_Log(x) //do{printf x; printf("\r\n");}while(0)
//#define DBG_printf(x) x
#define DBG_printf(x)   do{printf x; printf("\r\n");}while(0)
#define User_printf(x)   do{printf x; printf("\r\n");}while(0)
#define User_str_printf(x) do{printf x;}while(0)
//#define RS232_printf printf
//#define DBG_printf(x) RS232_printf x
#else
#define DBG_printf(x)   do{printf x; printf("\r\n");}while(0)
#define dbg_printf
#define RS232_printf(x) do{printf x; printf("\r\n");}while(0)
#define User_printf(x)  do{printf x; printf("\r\n");}while(0)
#define User_str_printf(x) do{printf x;}while(0)
#define USB_Log(x) //do{printf x; printf("\r\n");}while(0)
#endif

int DEBUG_PRINT(unsigned int x,char *fmt, ...);

#ifdef USING_UART1
void bsp_uart1_init(void);
void uart1_init_baud(u32 baud);
void Uart1_Start_DMA_Tx(const uint8_t *data, uint16_t size);
void Usart1_send_bytes(uint8_t *send_buff, uint16_t length);
#endif

#ifdef USING_UART2
void bsp_uart2_init(void);
void uart2_init_baud(u32 baud);
void Uart2_Start_DMA_Tx(const uint8_t *data, uint16_t size);
void Uart2_send_bytes(uint8_t *send_buff, uint16_t length);
#endif

void bsp_uart_init(void);
void bsp_uart1_deinit(void);
void bsp_uart1_init(u32 baud);
void USART_ReceiveBytes(USART_TypeDef* USARTx, u8 * Recv_Buf, u16 Recv_Buf_Len);
void USART1_SendBytes(u8 * Recv_Buf);
// void USART1_SendByte(u8 * Send_Buf, uint16_t Send_Len);

#endif

