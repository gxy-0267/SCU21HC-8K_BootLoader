#include "bsp_uart.h"
#include <stdarg.h>

MessageBox myMessageBox[MESSBOXLEN]={0};//指令集和,用于接收

#define USARTx_TDR_ADDRESS                0x40011004
#define USARTx_RDR_ADDRESS                0x40011004

#define RXBUFFERSIZE1                     UART1_RX_BUFF_LEN
#define RXBUFFERSIZE2                     1024

u8 Uart1_Rx[UART1_RX_BUFF_LEN] = {0};
u8 Uart1_Tx[UART1_RX_BUFF_LEN] = {0};
u16 g_uart1_rx_count = 0;
u32 g_uart1_rx_count_backup = 0;
u32 g_uart1_rx_count_backup_first= 0;

//.#include "stdio.h"
#ifdef USING_UART1
u8 Uart1_Rx[UART1_RX_BUFF_LEN] = {0};
u16 static g_uart1_rx_count = 0;
//u8 Uart1_Tx[UART1_RX_BUFF_LEN] = {0};
UART_HandleTypeDef  huart1;
DMA_HandleTypeDef  hdma_usart1_rx;
DMA_HandleTypeDef  hdma_usart1_tx;
#endif

#ifdef USING_UART2
u8 Uart2_Rx[UART2_RX_BUFF_LEN] = {0};
u16 static g_uart2_rx_count = 0;
u8 Uart2_Tx[UART2_RX_BUFF_LEN] = {0};
UART_HandleTypeDef  huart2;
DMA_HandleTypeDef  hdma_usart2_rx;
DMA_HandleTypeDef  hdma_usart2_tx;
#endif

void UART1_DMA_init(void);
void UART2_DMA_init(void);

//////////////////////////////////////////////////////////////////
//加入以下代码,支持printf函数,而不需要选择use MicroLIB
#if 0
#pragma import(__use_no_semihosting)             
//标准库需要的支持函数
struct __FILE 
{ 
	int handle; 

}; 

FILE __stdout;       
//定义_sys_exit()以避免使用半主机模式
_sys_exit(int x) 
{ 
	x = x; 
} 
//重定义fputc函数
int fputc(int ch, FILE *f)
{      
	while((Console->SR&0X40)==0);//循环发送,直到发送完毕
    Console->DR = (u8) ch;      
	return ch;
}
#endif 

/*
*********************************************************************************************************
*	函 数 名: fputc
*	功能说明: 重定义putc函数，这样可以使用printf函数从串口1打印输出
*	形    参: 无
*	返 回 值: 无
*********************************************************************************************************
*/
// int fputc(int ch, FILE *f)
// {
//   Console->DR = (u8) ch; 
// 	while((Console->SR&0X40)==0);//循环发送,直到发送完毕
//   return ch;
// }

void USART_ReceiveBytes(USART_TypeDef* USARTx, u8 * Recv_Buf, u16 Recv_Buf_Len)
{
    for(u16 i = 0; i < Recv_Buf_Len; i++)
    {
        Recv_Buf[i] = USART_ReceiveData(USARTx);
    }
}

void USART1_SendBytes(u8 * Recv_Buf)
{
    for(u16 i = 0; i < strlen((const char *)Recv_Buf); i++)
    {
        USART_SendData(USART1, Recv_Buf[i]);
    }
}

// void USART1_SendByte(u8 * Send_Buf, uint16_t Send_Len)
// {
//     for(u16 i = 0; i < Send_Len; i++)
//     {
//         USART_SendData(USART1, Send_Buf[i]);
//     }
// }

void bsp_uart_init(void)
{
    bsp_uart1_init(57600);
}

//配置串口1
void bsp_uart1_init(u32 baud)
{
    USART_InitTypeDef USART_InitStructure;
    NVIC_InitTypeDef NVIC_InitStructure;

    /* Enable the USART1 Interrupt */
    NVIC_InitStructure.NVIC_IRQChannel = USART1_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);

    /* USARTx configured as follow:
    - BaudRate = baud
    - Word Length = 8 Bits
    - Stop Bit = 1 Stop Bit
    - Parity = No Parity
    - Hardware flow control disabled (RTS and CTS signals)
    - Receive and transmit enabled
    */
    USART_InitStructure.USART_BaudRate = baud;
    USART_InitStructure.USART_WordLength = USART_WordLength_8b;
    USART_InitStructure.USART_StopBits = USART_StopBits_1;
    USART_InitStructure.USART_Parity = USART_Parity_No;
    USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
    USART_InitStructure.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;

    HK_EVAL_COMInit(COM1, &USART_InitStructure);
    
    USART_ITConfig(USART1, USART_IT_IDLE, ENABLE);
    
    UART1_DMA_init();
}

//配置串口1
void bsp_uart1_deinit(void)
{
    USART_DeInit(USART1);
    USART_ITConfig(USART1, USART_IT_IDLE, DISABLE);
    DMA_DeInit(DMA2_Stream2);
}

void UART1_DMA_init(void)
{
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_DMA2, ENABLE);
    DMA_InitTypeDef DMA_InitType;
    DMA_DeInit(DMA2_Stream2);

    /* Ensure that the DMA data stream reset is complete */
    while (DMA_GetCmdStatus(DMA2_Stream2) != DISABLE)
    {
    }

    DMA_InitType.DMA_Channel =  DMA_Channel_4;

    /*Set DMA source: USART data register address*/
    DMA_InitType.DMA_PeripheralBaseAddr = USARTx_RDR_ADDRESS;
    /*Memory address (pointer to the variable to transfer)*/
    DMA_InitType.DMA_Memory0BaseAddr = (uint32_t)Uart1_Rx;

    DMA_InitType.DMA_DIR = DMA_DIR_PeripheralToMemory;
    DMA_InitType.DMA_BufferSize =  RXBUFFERSIZE1;
    /*Memory address incremen*/
    DMA_InitType.DMA_MemoryInc = DMA_MemoryInc_Enable;
    /*Peripheral addresses are not incremented*/
    DMA_InitType.DMA_PeripheralInc = DMA_PeripheralInc_Disable;
    /*外设数据单位*/
    DMA_InitType.DMA_PeripheralDataSize =  DMA_PeripheralDataSize_Byte;
    /*Peripheral data size*/
    DMA_InitType.DMA_MemoryDataSize = DMA_MemoryDataSize_Byte;
    DMA_InitType.DMA_Mode = DMA_Mode_Circular;  //要设置为环形DMA
    DMA_InitType.DMA_Priority = DMA_Priority_Medium;

    DMA_InitType.DMA_FIFOThreshold = DMA_FIFOThreshold_Full;
    DMA_InitType.DMA_FIFOMode = DMA_FIFOMode_Disable;
    /*Memory burst transfer: single transfer*/
    DMA_InitType.DMA_MemoryBurst = DMA_MemoryBurst_Single;
    /*Peripheral burst transfer: single transfer*/
    DMA_InitType.DMA_PeripheralBurst = DMA_PeripheralBurst_Single;
    DMA_Init(DMA2_Stream2, &DMA_InitType);

    /*Enable DMA*/
    DMA_Cmd(DMA2_Stream2, ENABLE);

    /* Wait for DMA stream to be valid*/
    while (DMA_GetCmdStatus(DMA2_Stream2) != ENABLE)
    {
    }

    USART_DMACmd(USART1, USART_DMAReq_Rx, ENABLE);
}


