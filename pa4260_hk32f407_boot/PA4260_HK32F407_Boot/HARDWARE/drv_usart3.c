// drv_usart3.c
#include "drv_usart3.h"
#include <string.h>
#include <ctype.h>
#include "bsp_uart.h"          // 包含 myMessageBox 和 MESSBOXLEN 的定义

volatile uint8_t USART3_RxBuffer[USART3_BUFFER_SIZE] = {0};

static uint16_t g_usart3_rx_count = 0;
static uint16_t g_usart3_rx_count_backup = 0;
static uint16_t g_usart3_rx_count_backup_first = 0;

void USART3_DMA_Init(void)
{
    DMA_InitTypeDef DMA_InitStructure;

    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_DMA1, ENABLE);
    DMA_DeInit(DMA1_Stream1);

    DMA_InitStructure.DMA_Channel = DMA_Channel_4;
    DMA_InitStructure.DMA_PeripheralBaseAddr = (uint32_t)&USART3->DR;
    DMA_InitStructure.DMA_Memory0BaseAddr = (uint32_t)USART3_RxBuffer;
    DMA_InitStructure.DMA_DIR = DMA_DIR_PeripheralToMemory;
    DMA_InitStructure.DMA_BufferSize = USART3_BUFFER_SIZE;
    DMA_InitStructure.DMA_PeripheralInc = DMA_PeripheralInc_Disable;
    DMA_InitStructure.DMA_MemoryInc = DMA_MemoryInc_Enable;
    DMA_InitStructure.DMA_PeripheralDataSize = DMA_PeripheralDataSize_Byte;
    DMA_InitStructure.DMA_MemoryDataSize = DMA_MemoryDataSize_Byte;
    DMA_InitStructure.DMA_Mode = DMA_Mode_Circular;
    DMA_InitStructure.DMA_Priority = DMA_Priority_High;
    DMA_InitStructure.DMA_FIFOMode = DMA_FIFOMode_Disable;
    DMA_InitStructure.DMA_FIFOThreshold = DMA_FIFOThreshold_Full;
    DMA_InitStructure.DMA_MemoryBurst = DMA_MemoryBurst_Single;
    DMA_InitStructure.DMA_PeripheralBurst = DMA_PeripheralBurst_Single;

    DMA_Init(DMA1_Stream1, &DMA_InitStructure);
    DMA_Cmd(DMA1_Stream1, ENABLE);
}

void USART3_Init(void)
{
    GPIO_InitTypeDef   GPIO_InitStruct;
    USART_InitTypeDef  USART_InitStruct;
    NVIC_InitTypeDef   NVIC_InitStruct;

    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOC, ENABLE);
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART3, ENABLE);

    GPIO_PinAFConfig(GPIOC, GPIO_PinSource10, GPIO_AF_7);
    GPIO_PinAFConfig(GPIOC, GPIO_PinSource11, GPIO_AF_7);

    GPIO_InitStruct.GPIO_Pin   = GPIO_Pin_10;
    GPIO_InitStruct.GPIO_Mode  = GPIO_Mode_AF;
    GPIO_InitStruct.GPIO_OType = GPIO_OType_PP;
    GPIO_InitStruct.GPIO_PuPd  = GPIO_PuPd_UP;
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOC, &GPIO_InitStruct);

    GPIO_InitStruct.GPIO_Pin   = GPIO_Pin_11;
    GPIO_InitStruct.GPIO_Mode  = GPIO_Mode_AF;
    GPIO_InitStruct.GPIO_PuPd  = GPIO_PuPd_UP;
    GPIO_Init(GPIOC, &GPIO_InitStruct);

    USART_InitStruct.USART_BaudRate            = USART3_BAND;
    USART_InitStruct.USART_WordLength          = USART_WordLength_8b;
    USART_InitStruct.USART_StopBits            = USART_StopBits_1;
    USART_InitStruct.USART_Parity              = USART_Parity_No;
    USART_InitStruct.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
    USART_InitStruct.USART_Mode                = USART_Mode_Rx | USART_Mode_Tx;
    USART_Init(USART3, &USART_InitStruct);

    NVIC_InitStruct.NVIC_IRQChannel                   = USART3_IRQn;
    NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority = 0;
    NVIC_InitStruct.NVIC_IRQChannelSubPriority        = 1;
    NVIC_InitStruct.NVIC_IRQChannelCmd                = ENABLE;
    NVIC_Init(&NVIC_InitStruct);

    USART_ITConfig(USART3, USART_IT_RXNE, ENABLE);
    USART_ITConfig(USART3, USART_IT_IDLE, ENABLE);

    USART3_DMA_Init();
    USART_DMACmd(USART3, USART_DMAReq_Rx, ENABLE);
    USART_ITConfig(USART3, USART_IT_RXNE, DISABLE);
    USART_ITConfig(USART3, USART_IT_IDLE, ENABLE);

    USART_Cmd(USART3, ENABLE);

    g_usart3_rx_count = 0;
    g_usart3_rx_count_backup = 0;
    g_usart3_rx_count_backup_first = 0;
}

void USART3_SendData(uint8_t *pData, uint16_t Length)
{
    for (uint16_t i = 0; i < Length; i++)
    {
        USART_SendData(USART3, pData[i]);
        while (USART_GetFlagStatus(USART3, USART_FLAG_TC) == RESET);
    }
}

void USART3_SendString(char *str)
{
    while (*str)
    {
        USART_SendData(USART3, (uint8_t)(*str++));
        while (USART_GetFlagStatus(USART3, USART_FLAG_TC) == RESET);
    }
}

void USART3_Printf(const char *format, ...)
{
    char buffer[256];
    va_list args;
    
    va_start(args, format);
    vsnprintf(buffer, sizeof(buffer), format, args);
    va_end(args);
    
    USART3_SendString(buffer);
}

void USART3_SendByte(uint8_t data)
{
    USART_SendData(USART3, data);
    while (USART_GetFlagStatus(USART3, USART_FLAG_TC) == RESET);
}

void USART3_IRQHandler(void)
{
    if (USART_GetITStatus(USART3, USART_IT_IDLE) != RESET)
    {
        USART_ClearFlag(USART3, USART_IT_IDLE);
        uint16_t remaining = DMA1_Stream1->NDTR;
        USART_ReceiveData(USART3);

        u8 endchar = USART3_RxBuffer[USART3_BUFFER_SIZE - remaining - 1];

        if ((endchar == '.') || (endchar == '\r') || (endchar == '\n'))
        {
            for (u8 i = 0; i < MESSBOXLEN; i++)
            {
                if (myMessageBox[i].Len == 0)
                {
                    myMessageBox[i].Start = (unsigned char*)&USART3_RxBuffer[g_usart3_rx_count];
                    if ((USART3_BUFFER_SIZE - remaining) <= g_usart3_rx_count)
                        myMessageBox[i].Len = 2 * USART3_BUFFER_SIZE - remaining - g_usart3_rx_count;
                    else
                        myMessageBox[i].Len = USART3_BUFFER_SIZE - remaining - g_usart3_rx_count;
                    myMessageBox[i].Last = (unsigned char*)&USART3_RxBuffer[USART3_BUFFER_SIZE - 1];

                    if ((g_usart3_rx_count_backup_first != g_usart3_rx_count_backup) &&
                        (g_usart3_rx_count_backup_first != g_usart3_rx_count))
                    {
                        g_usart3_rx_count = g_usart3_rx_count_backup_first;
                        g_usart3_rx_count_backup_first = g_usart3_rx_count_backup;
                        continue;
                    }
                    if (g_usart3_rx_count_backup != g_usart3_rx_count)
                    {
                        g_usart3_rx_count = g_usart3_rx_count_backup;
                        continue;
                    }
                    else
                        break;
                }
            }
            g_usart3_rx_count = USART3_BUFFER_SIZE - remaining;
            g_usart3_rx_count_backup = g_usart3_rx_count;
            g_usart3_rx_count_backup_first = g_usart3_rx_count;
        }
        else
        {
            g_usart3_rx_count_backup = USART3_BUFFER_SIZE - remaining;
            if (g_usart3_rx_count_backup_first == g_usart3_rx_count)
                g_usart3_rx_count_backup_first = USART3_BUFFER_SIZE - remaining;
        }
    }
}


int fputc(int ch, FILE *f)
{
  Console->DR = (u8) ch; 
	while((Console->SR&0X40)==0);//循环发送,直到发送完毕
  return ch;
}

