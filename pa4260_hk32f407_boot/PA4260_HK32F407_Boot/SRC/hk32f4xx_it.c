/*******************************************************************************
* @copyright: Shenzhen Hangshun Chip Technology R&D Co., Ltd
* @filename:  hk32f4xx_it.c
* @brief:     This file provides the hk32f4xx interrupt source file.
* @author:    AE Team
* @version:   V1.0.0/2024-07-10
*             1.Initial version
* @log:
*******************************************************************************/


/* Includes ------------------------------------------------------------------*/
#include "hk32f4xx_it.h"
#include "main.h"
#include "App.h"

/** @addtogroup HK32F4xx_StdPeriph_Template
  * @{
  */
extern USB_OTG_CORE_HANDLE USB_OTG_dev;
/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
extern uint32_t USBD_OTG_ISR_Handler(USB_OTG_CORE_HANDLE * pdev);

#ifdef USB_OTG_HS_DEDICATED_EP1_ENABLED
    extern uint32_t USBD_OTG_EP1IN_ISR_Handler(USB_OTG_CORE_HANDLE * pdev);
    extern uint32_t USBD_OTG_EP1OUT_ISR_Handler(USB_OTG_CORE_HANDLE * pdev);
#endif
/* Private macro -------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
uint16_t ADC2ConvertedValue;
/* Private function prototypes -----------------------------------------------*/
/* Private functions ---------------------------------------------------------*/

/******************************************************************************/
/*            Cortex-M4 Processor Exceptions Handlers                         */
/******************************************************************************/

/**
  * @brief  This function handles NMI exception.
  * @param  None
  * @retval None
  */
void NMI_Handler(void)
{
}

/**
  * @brief  This function handles Hard Fault exception.
  * @param  None
  * @retval None
  */
void HardFault_Handler(void)
{
    /* Go to infinite loop when Hard Fault exception occurs */
    while (1)
    {
    }
}

/**
  * @brief  This function handles Memory Manage exception.
  * @param  None
  * @retval None
  */
void MemManage_Handler(void)
{
    /* Go to infinite loop when Memory Manage exception occurs */
    while (1)
    {
    }
}

/**
  * @brief  This function handles Bus Fault exception.
  * @param  None
  * @retval None
  */
void BusFault_Handler(void)
{
    /* Go to infinite loop when Bus Fault exception occurs */
    while (1)
    {
    }
}

/**
  * @brief  This function handles Usage Fault exception.
  * @param  None
  * @retval None
  */
void UsageFault_Handler(void)
{
    /* Go to infinite loop when Usage Fault exception occurs */
    while (1)
    {
    }
}

/**
  * @brief  This function handles SVCall exception.
  * @param  None
  * @retval None
  */
//void SVC_Handler(void)
//{
//}


/**
  * @brief  This function handles Debug Monitor exception.
  * @param  None
  * @retval None
  */
void DebugMon_Handler(void)
{
}

/**
  * @brief  This function handles PendSVC exception.
  * @param  None
  * @retval None
  */
//void PendSV_Handler(void)
//{
//}

/**
  * @brief  This function handles SysTick Handler.
  * @param  None
  * @retval None
  */
void SysTick_Handler(void)
{
    TimingDelay_Decrement();
}

// ǿ��ת������ַ + ƫ��������д��
#define USB_OTG_FS_PERIPH_BASE       0x50000000  // HK32F407 OTG FS ����ַ
#define GINTSTS_OFFSET              0x014       // GINTSTS ƫ����

#ifdef USE_USB_OTG_HS
/**
  * @brief  This function handles OTG_HS Handler.
  * @param  None
  * @retval None
  */
void OTG_HS_IRQHandler(void)
{
    uint32_t gintsts = USBD_OTG_ISR_Handler(&USB_OTG_dev);
//	printf("GINTSTS: 0x%08X\n", gintsts);
}

/**
  * @brief  This function handles EXTI15_10_IRQ Handler.
  * @param  None
  * @retval None
  */
void OTG_HS_WKUP_IRQHandler(void)
{
    if (USB_OTG_dev.cfg.low_power)
    {
        /* Reset SLEEPDEEP and SLEEPONEXIT bits */
        SCB->SCR &=
            (uint32_t) ~
            ((uint32_t) (SCB_SCR_SLEEPDEEP_Msk | SCB_SCR_SLEEPONEXIT_Msk));

        /* After wake-up from sleep mode, reconfigure the system clock */
        RCC_HSEConfig(RCC_HSE_ON);

        /* Wait till HSE is ready */
        while (RCC_GetFlagStatus(RCC_FLAG_HSERDY) == RESET)
        {
        }

        /* Enable PLL */
        RCC_PLLCmd(ENABLE);

        /* Wait till PLL is ready */
        while (RCC_GetFlagStatus(RCC_FLAG_PLLRDY) == RESET)
        {
        }

        /* Select PLL as system clock source */
        RCC_SYSCLKConfig(RCC_SYSCLKSource_PLLCLK);

        /* Wait till PLL is used as system clock source */
        while (RCC_GetSYSCLKSource() != 0x08)
        {
        }

        USB_OTG_UngateClock(&USB_OTG_dev);
    }
    
    EXTI_ClearITPendingBit(EXTI_Line20);
}

#endif

void OTG_FS_IRQHandler(void)
{
    USBD_OTG_ISR_Handler(&USB_OTG_dev);
}

#ifdef USB_OTG_HS_DEDICATED_EP1_ENABLED
/**
  * @brief  This function handles EP1_IN Handler.
  * @param  None
  * @retval None
  */
void OTG_HS_EP1_IN_IRQHandler(void)
{
    USBD_OTG_EP1IN_ISR_Handler(&USB_OTG_dev);
}

/**
  * @brief  This function handles EP1_OUT Handler.
  * @param  None
  * @retval None
  */
void OTG_HS_EP1_OUT_IRQHandler(void)
{
    USBD_OTG_EP1OUT_ISR_Handler(&USB_OTG_dev);
}
#endif

/**
  * @brief  This function handles SDIO global interrupt request.
  * @param  None
  * @retval None
  */
void SDIO_IRQHandler(void)
{
    /* Process All SDIO Interrupt Sources */
    SD_ProcessIRQSrc();
}


/******************************************************************************/
/*                 HK32F4xx Peripherals Interrupt Handlers                   */
/*  Add here the Interrupt Handler for the used peripheral(s) (PPP), for the  */
/*  available peripheral interrupt handler's name please refer to the startup */
/*  file (startup_hk32f4xx.s).  */
/******************************************************************************/

/**
  * @brief  This function handles ADC interrupt request.
  * @param  None
  * @retval None
  */
void ADC_IRQHandler(void)
{
    if (ADC_GetITStatus(ADC2, ADC_IT_EOC) != RESET)
    {
        ADC_ClearITPendingBit(ADC2, ADC_IT_EOC);
        ADC2ConvertedValue = ADC_GetConversionValue(ADC2);
    }
}

extern u32 g_uart1_rx_count_backup;
extern u32 g_uart1_rx_count_backup_first;

/**
  * @brief  This function handles USART interrupt request.
  * @retval None
  */
// void USART1_IRQHandler(void)
// {
//     /* USART in mode Receiver --------------------------------------------------*/
// //    if (USART_GetITStatus(USART1, USART_IT_RXNE) == SET)
// //    {
// //        USART_ClearFlag(USART1, USART_IT_RXNE);
// //        u8 recv_byte = USART_ReceiveData(USART1);
// //        //USART_SendData(USART1, recv_byte);
// //        Uart1_Rx[g_uart1_rx_count] = recv_byte;
// //        g_uart1_rx_count ++;
// //        if(g_uart1_rx_count > UART1_RX_BUFF_LEN)
// //        {
// //            g_uart1_rx_count = 0;
// //            memset(Uart1_Rx, 0, UART1_RX_BUFF_LEN);
// //        }
// //    }  
//     if (USART_GetITStatus(USART1, USART_IT_IDLE) == SET)
//     {
//         USART_ClearFlag(USART1, USART_IT_IDLE);
//         uint16_t remaining = DMA2_Stream2->NDTR;
//         //��˼������⣬�������Ҫ��ȡһ��USART_DR�Ĵ����������������
//         USART_ReceiveData(USART1);  
//         //printf("%s\r\n", Uart1_Rx);        
//         u8 endchar=Uart1_Rx[UART1_RX_BUFF_LEN-remaining-1];
//         //printf("endchar %c %d\r\n", endchar, remaining);
//         if((endchar=='.')||(endchar=='\r')||(endchar=='\n'))
//         {
//             for(u8 i=0;i<MESSBOXLEN;i++)
//             {
//                 if(myMessageBox[i].Len==0)
//                 {
//                     myMessageBox[i].Start=&Uart1_Rx[g_uart1_rx_count];
//                     if((UART1_RX_BUFF_LEN-remaining)<=g_uart1_rx_count)
//                     {
//                         myMessageBox[i].Len=2*UART1_RX_BUFF_LEN-remaining-g_uart1_rx_count;
//                     }
//                     else
//                     {
//                         myMessageBox[i].Len=UART1_RX_BUFF_LEN-remaining-g_uart1_rx_count;
//                     }
//                     myMessageBox[i].Last=&Uart1_Rx[UART1_RX_BUFF_LEN-1];
//                     if((g_uart1_rx_count_backup_first!=g_uart1_rx_count_backup)&&(g_uart1_rx_count_backup_first!=g_uart1_rx_count))
//                     {
//                         g_uart1_rx_count=g_uart1_rx_count_backup_first;
//                         g_uart1_rx_count_backup_first=g_uart1_rx_count_backup;
//                         continue;
//                     }
//                     if(g_uart1_rx_count_backup!=g_uart1_rx_count)
//                     {
//                         g_uart1_rx_count=g_uart1_rx_count_backup;
//                         continue;
//                     }
//                     else
//                     {
//                         break;
//                     }

//                 }
//             }
//             g_uart1_rx_count=UART1_RX_BUFF_LEN-remaining;
//             g_uart1_rx_count_backup=g_uart1_rx_count;
//             g_uart1_rx_count_backup_first=g_uart1_rx_count;
//         }
//         else
//        {
//             g_uart1_rx_count_backup=UART1_RX_BUFF_LEN-remaining;
//             if(g_uart1_rx_count_backup_first==g_uart1_rx_count)
//             {
//                   g_uart1_rx_count_backup_first=UART1_RX_BUFF_LEN-remaining;
//             }
//         }   
//     }
// }

/**
  * @brief  This function handles PPP interrupt request.
  * @param  None
  * @retval None
  */
/*void PPP_IRQHandler(void)
{
}*/


/**
  * @}
  */

