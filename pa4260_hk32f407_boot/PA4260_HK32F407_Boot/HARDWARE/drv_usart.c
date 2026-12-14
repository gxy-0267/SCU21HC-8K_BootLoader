#include "drv_usart.h"
#include <stdarg.h>

volatile uint8_t  USART_RxBuffer[USART_BUFFER_SIZE] = {0};
volatile uint16_t USART_RxCount = 0;

volatile uint8_t  USART_TxBuffer[USART_BUFFER_SIZE] = {0};
volatile uint16_t USART_TxCount = 0;
volatile uint16_t USART_TxLength = 0;


void USART1_Init(void)
{
    GPIO_InitTypeDef   GPIO_InitStruct;
    USART_InitTypeDef  USART_InitStruct;
    NVIC_InitTypeDef   NVIC_InitStruct;

    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOB, ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1, ENABLE);

    GPIO_PinAFConfig(GPIOB, GPIO_PinSource6, GPIO_AF_7);
    GPIO_PinAFConfig(GPIOB, GPIO_PinSource7, GPIO_AF_7);

    GPIO_InitStruct.GPIO_Pin   = GPIO_Pin_6;
    GPIO_InitStruct.GPIO_Mode  = GPIO_Mode_AF;
    GPIO_InitStruct.GPIO_OType = GPIO_OType_PP;
    GPIO_InitStruct.GPIO_PuPd  = GPIO_PuPd_UP;
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOB, &GPIO_InitStruct);

    GPIO_InitStruct.GPIO_Pin   = GPIO_Pin_7;
    GPIO_InitStruct.GPIO_Mode  = GPIO_Mode_AF;
    GPIO_InitStruct.GPIO_PuPd  = GPIO_PuPd_UP;
    GPIO_Init(GPIOB, &GPIO_InitStruct);

    USART_InitStruct.USART_BaudRate            = USART_BAND;
    USART_InitStruct.USART_WordLength          = USART_WordLength_8b;
    USART_InitStruct.USART_StopBits            = USART_StopBits_1;
    USART_InitStruct.USART_Parity              = USART_Parity_No;
    USART_InitStruct.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
    USART_InitStruct.USART_Mode                = USART_Mode_Rx | USART_Mode_Tx;
    USART_Init(USART1, &USART_InitStruct);

    NVIC_InitStruct.NVIC_IRQChannel                   = USART1_IRQn;
    NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority = 0;
    NVIC_InitStruct.NVIC_IRQChannelSubPriority        = 0;
    NVIC_InitStruct.NVIC_IRQChannelCmd                = ENABLE;
    NVIC_Init(&NVIC_InitStruct);

    USART_ITConfig(USART1, USART_IT_RXNE, ENABLE);

    USART_Cmd(USART1, ENABLE);
}


void USART1_SendData(uint8_t *pData, uint16_t Length)
{
    for (uint16_t i = 0; i < Length; i++)
    {
        USART_SendData(USART1, pData[i]);
        while (USART_GetFlagStatus(USART1, USART_FLAG_TC) == RESET);
    }
}

void USART1_SendString(char *str)
{
    while (*str)
    {
        USART_SendData(USART1, (uint8_t)(*str++));
        while (USART_GetFlagStatus(USART1, USART_FLAG_TC) == RESET);
    }
}

void USART1_SendByte(uint8_t data)
{
    USART_SendData(USART1, data);
    while (USART_GetFlagStatus(USART1, USART_FLAG_TC) == RESET);
}

void USART1_IRQHandler(void)
{
    if (USART_GetITStatus(USART1, USART_IT_RXNE) != RESET)
    {
        uint8_t received = USART_ReceiveData(USART1);
		USART1->DR = USART1->DR;
        if (USART_RxCount < USART_BUFFER_SIZE)
        {
            USART_RxBuffer[USART_RxCount++] = received;
        }
        
    }
    
    if (USART_GetITStatus(USART1, USART_IT_TC) != RESET)
    {
        if (USART_TxCount < USART_TxLength)
        {
            USART_SendData(USART1, USART_TxBuffer[USART_TxCount++]);
        }
        else
        {
            USART_ITConfig(USART1, USART_IT_TC, DISABLE);
        }
        USART_ClearFlag(USART1, USART_FLAG_TC);
    }
}

int printf_null(const char * __restrict format, ...)
{
	return 0;
}

void USART1_Printf(const char *format, ...)
{
    char buffer[256];
    va_list args;
    
    va_start(args, format);
    vsnprintf(buffer, sizeof(buffer), format, args);
    va_end(args);
    
    USART1_SendString(buffer);   // 调用 USART1 的字符串发送函数
}


int CMD_Printf(const char * __restrict format, ...)
{
// 	va_list ap;
// 	uint8_t data[CMD_PRINTF_MAX];
// 	uint32_t len;
// 	va_start(ap, format);
// 	len = vsprintf((char*)data,format, ap);
// 	USART_SendArrData(DBG_COM, data, len);
// #if (SUPPORT_TELNET_COMMAND == 1)
// 	hostcpu_telnet_server_send(data, len);
// #endif
// 	va_end(ap);
	
	return 0;
}




