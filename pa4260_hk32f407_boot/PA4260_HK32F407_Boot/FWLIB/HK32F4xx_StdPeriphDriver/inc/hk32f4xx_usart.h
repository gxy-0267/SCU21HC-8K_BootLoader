/*******************************************************************************
* @copyright: Shenzhen Hangshun Chip Technology R&D Co., Ltd
* @filename:  hk32f4xx_usart.h
* @brief:     Header for hk32f4xx_usart.h file.
* @author:    AE Team
*******************************************************************************/


/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __HK32F4XX_USART_H
#define __HK32F4XX_USART_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "hk32f4xx.h"



/** @addtogroup USART USART
  * @{
  */

/* Exported types ------------------------------------------------------------*/

/**
  * @brief  USART Init Structure definition
  */

typedef struct
{
    uint32_t USART_BaudRate;            /*!< This member configures the USART communication baud rate.
                                           The baud rate is computed using the following formula:
                                            - IntegerDivider = ((PCLKx) / (8 * (OVR8+1) * (USART_InitStruct->USART_BaudRate)))
                                            - FractionalDivider = ((IntegerDivider - ((u32) IntegerDivider)) * 8 * (OVR8+1)) + 0.5
                                           Where OVR8 is the "oversampling by 8 mode" configuration bit in the CR1 register. */

    uint16_t USART_WordLength;          /*!< Specifies the number of data bits transmitted or received in a frame.
                                           This parameter can be a value of @ref USART_Word_Length */

    uint16_t USART_StopBits;            /*!< Specifies the number of stop bits transmitted.
                                           This parameter can be a value of @ref USART_Stop_Bits */

    uint16_t USART_Parity;              /*!< Specifies the parity mode.
                                           This parameter can be a value of @ref USART_Parity
                                           @note When parity is enabled, the computed parity is inserted
                                                 at the MSB position of the transmitted data (9th bit when
                                                 the word length is set to 9 data bits; 8th bit when the
                                                 word length is set to 8 data bits). */

    uint16_t USART_Mode;                /*!< Specifies whether the Receive or Transmit mode is enabled or disabled.
                                           This parameter can be a value of @ref USART_Mode */

    uint16_t USART_HardwareFlowControl; /*!< Specifies wether the hardware flow control mode is enabled
                                           or disabled.
                                           This parameter can be a value of @ref USART_Hardware_Flow_Control */
} USART_InitTypeDef;

/**
  * @brief  USART Clock Init Structure definition
  */

typedef struct
{

    uint16_t USART_Clock;   /*!< Specifies whether the USART clock is enabled or disabled.
                               This parameter can be a value of @ref USART_Clock */

    uint16_t USART_CPOL;    /*!< Specifies the steady state of the serial clock.
                               This parameter can be a value of @ref USART_Clock_Polarity */

    uint16_t USART_CPHA;    /*!< Specifies the clock transition on which the bit capture is made.
                               This parameter can be a value of @ref USART_Clock_Phase */

    uint16_t USART_LastBit; /*!< Specifies whether the clock pulse corresponding to the last transmitted
                               data bit (MSB) has to be output on the SCLK pin in synchronous mode.
                               This parameter can be a value of @ref USART_Last_Bit */
} USART_ClockInitTypeDef;

/* Exported constants --------------------------------------------------------*/

/** @defgroup USART_Exported_Constants USART_Exported_Constants
  * @{
  */

#define IS_USART_ALL_PERIPH(PERIPH) (((PERIPH) == USART1) || \
                                     ((PERIPH) == USART2) || \
                                     ((PERIPH) == USART3) || \
                                     ((PERIPH) == USART4)  || \
                                     ((PERIPH) == USART5)  || \
                                     ((PERIPH) == USART6) || \
                                     ((PERIPH) == USART7)  || \
                                     ((PERIPH) == USART8)  || \
                                     ((PERIPH) == USART9)  || \
                                     ((PERIPH) == USART10)) /*!< UART all PERIPH*/

#define IS_USART_1236_PERIPH(PERIPH) (((PERIPH) == USART1) || \
                                      ((PERIPH) == USART2) || \
                                      ((PERIPH) == USART3) || \
                                      ((PERIPH) == USART6)) /*!< USART all PERIPH*/

/** @defgroup USART_Word_Length USART_Word_Length
  * @{
  */

#define USART_WordLength_8b                  ((uint16_t)0x0000)/*!< USART word length is 8 bit*/
#define USART_WordLength_9b                  ((uint16_t)0x1000)/*!< USART word length is 9 bit*/

#define IS_USART_WORD_LENGTH(LENGTH) (((LENGTH) == USART_WordLength_8b) || \
                                      ((LENGTH) == USART_WordLength_9b))/*!< USART word length */
/**
  * @}
  */

/** @defgroup USART_Stop_Bits USART_Stop_Bits
  * @{
  */

#define USART_StopBits_1                     ((uint16_t)0x0000) /*!< USART stop bits is 1 bit*/
#define USART_StopBits_0_5                   ((uint16_t)0x1000) /*!< USART stop bits  is 0.5 bit*/
#define USART_StopBits_2                     ((uint16_t)0x2000) /*!< USART stop bits  is 2 bit*/
#define USART_StopBits_1_5                   ((uint16_t)0x3000) /*!< USART stop bits  is 1.5 bit*/
#define IS_USART_STOPBITS(STOPBITS) (((STOPBITS) == USART_StopBits_1) || \
                                     ((STOPBITS) == USART_StopBits_0_5) || \
                                     ((STOPBITS) == USART_StopBits_2) || \
                                     ((STOPBITS) == USART_StopBits_1_5)) /*!< USART stop bits set*/
/**
  * @}
  */

/** @defgroup  USART_Parity USART_Parity
  * @{
  */

#define USART_Parity_No                      ((uint16_t)0x0000) /*!< USART no parity*/
#define USART_Parity_Even                    ((uint16_t)0x0400) /*!< USART even parity*/
#define USART_Parity_Odd                     ((uint16_t)0x0600) /*!< USART odd parity*/
#define IS_USART_PARITY(PARITY) (((PARITY) == USART_Parity_No) || \
                                 ((PARITY) == USART_Parity_Even) || \
                                 ((PARITY) == USART_Parity_Odd)) /*!< USART parity set*/
/**
  * @}
  */

/** @defgroup USART_Mode  USART_Mode
  * @{
  */

#define USART_Mode_Rx                        ((uint16_t)0x0004) /*!< USART Rx  enable*/
#define USART_Mode_Tx                        ((uint16_t)0x0008) /*!< USART Tx  enable*/
#define IS_USART_MODE(MODE) ((((MODE) & (uint16_t)0xFFF3) == 0x00) && ((MODE) != (uint16_t)0x00))/*!< USART mode set*/
/**
  * @}
  */

/** @defgroup USART_Hardware_Flow_Control USART_Hardware_Flow_Control
  * @{
  */
#define USART_HardwareFlowControl_None       ((uint16_t)0x0000) /*!< USART Hardware flow  control mode is  none*/
#define USART_HardwareFlowControl_RTS        ((uint16_t)0x0100) /*!< USART RTS enable*/
#define USART_HardwareFlowControl_CTS        ((uint16_t)0x0200) /*!< USART CTS enable*/
#define USART_HardwareFlowControl_RTS_CTS    ((uint16_t)0x0300) /*!< USART RTS and CTS enable*/
#define IS_USART_HARDWARE_FLOW_CONTROL(CONTROL)\
                              (((CONTROL) == USART_HardwareFlowControl_None) || \
                               ((CONTROL) == USART_HardwareFlowControl_RTS) || \
                               ((CONTROL) == USART_HardwareFlowControl_CTS) || \
                               ((CONTROL) == USART_HardwareFlowControl_RTS_CTS)) /*!< USART Hardware flow control*/
/**
  * @}
  */

/** @defgroup USART_Clock USART_Clock
  * @{
  */
#define USART_Clock_Disable                  ((uint16_t)0x0000) /*!< USART clock disabled*/
#define USART_Clock_Enable                   ((uint16_t)0x0800) /*!< USART clock endable*/
#define IS_USART_CLOCK(CLOCK) (((CLOCK) == USART_Clock_Disable) || \
                               ((CLOCK) == USART_Clock_Enable)) /*!< USART clock control*/
/**
  * @}
  */

/** @defgroup USART_Clock_Polarity USART_Clock_Polarity
  * @{
  */

#define USART_CPOL_Low                       ((uint16_t)0x0000) /*!< USART polarity  is low*/
#define USART_CPOL_High                      ((uint16_t)0x0400) /*!< USART polarity  is high*/
#define IS_USART_CPOL(CPOL) (((CPOL) == USART_CPOL_Low) || ((CPOL) == USART_CPOL_High)) /*!< USART polarity choice*/

/**
  * @}
  */

/** @defgroup USART_Clock_Phase USART_Clock_Phase
  * @{
  */

#define USART_CPHA_1Edge                     ((uint16_t)0x0000) /*!< USART clock phase is fist edge*/
#define USART_CPHA_2Edge                     ((uint16_t)0x0200) /*!< USART clock phase is second edge*/
#define IS_USART_CPHA(CPHA) (((CPHA) == USART_CPHA_1Edge) || ((CPHA) == USART_CPHA_2Edge)) /*!< USART clock phase choice*/

/**
  * @}
  */

/** @defgroup USART_Last_Bit USART_Last_Bit
  * @{
  */

#define USART_LastBit_Disable                ((uint16_t)0x0000) /*!< USART clock phase choice*/
#define USART_LastBit_Enable                 ((uint16_t)0x0100) /*!< USART clock phase choice*/
#define IS_USART_LASTBIT(LASTBIT) (((LASTBIT) == USART_LastBit_Disable) || \
                                   ((LASTBIT) == USART_LastBit_Enable)) /*!< USART clock phase choice*/
/**
  * @}
  */

/** @defgroup USART_Interrupt_definition  USART_Interrupt_definition
  * @{
  */

#define USART_IT_PE                          ((uint16_t)0x0028) /*!< In case interrupt is generated if the PEIE bit is set */
#define USART_IT_TXE                         ((uint16_t)0x0727) /*!< In case interrupt is generated if the TXE bit is set */
#define USART_IT_TC                          ((uint16_t)0x0626) /*!< In case interrupt is generated if the TCIE bit is set */
#define USART_IT_RXNE                        ((uint16_t)0x0525) /*!< In case interrupt is generated if the RE bit is set */
#define USART_IT_ORE_RX                      ((uint16_t)0x0325) /*!< In case interrupt is generated if the RXNEIE bit is set */
#define USART_IT_IDLE                        ((uint16_t)0x0424) /*!< In case interrupt is generated if the IDLEIE bit is set */
#define USART_IT_LBD                         ((uint16_t)0x0846) /*!< In case interrupt is generated if the LBDIE bit is set */
#define USART_IT_CTS                         ((uint16_t)0x096A) /*!< In case interrupt is generated if the CTSIE bit is set */
#define USART_IT_ERR                         ((uint16_t)0x0060) /*!< In case interrupt is generated if the IDLEIE bit is set */
#define USART_IT_ORE_ER                      ((uint16_t)0x0360) /*!< In case interrupt is generated if the EIE bit is set */
#define USART_IT_NE                          ((uint16_t)0x0260) /*!< Noise error flag*/
#define USART_IT_FE                          ((uint16_t)0x0160) /*!< Framing error  flag*/

/** @defgroup USART_Legacy USART_Legacy
  * @{
  */
#define USART_IT_ORE                          USART_IT_ORE_ER  /*!< Overrun error flag*/
/**
  * @}
  */

#define IS_USART_CONFIG_IT(IT) (((IT) == USART_IT_PE) || ((IT) == USART_IT_TXE) || \
                                ((IT) == USART_IT_TC) || ((IT) == USART_IT_RXNE) || \
                                ((IT) == USART_IT_IDLE) || ((IT) == USART_IT_LBD) || \
                                ((IT) == USART_IT_CTS) || ((IT) == USART_IT_ERR)) /*!< Configurate IT definition */
#define IS_USART_GET_IT(IT) (((IT) == USART_IT_PE) || ((IT) == USART_IT_TXE) || \
                             ((IT) == USART_IT_TC) || ((IT) == USART_IT_RXNE) || \
                             ((IT) == USART_IT_IDLE) || ((IT) == USART_IT_LBD) || \
                             ((IT) == USART_IT_CTS) || ((IT) == USART_IT_ORE) || \
                             ((IT) == USART_IT_ORE_RX) || ((IT) == USART_IT_ORE_ER) || \
                             ((IT) == USART_IT_NE) || ((IT) == USART_IT_FE)) /*!< GET IT flag definition */
#define IS_USART_CLEAR_IT(IT) (((IT) == USART_IT_TC) || ((IT) == USART_IT_RXNE) || \
                               ((IT) == USART_IT_LBD) || ((IT) == USART_IT_CTS)) /*!< Clear IT flag definition*/
/**
  * @}
  */

/** @defgroup USART_DMA_Requests  USART_DMA_Requests
  * @{
  */

#define USART_DMAReq_Tx                      ((uint16_t)0x0080) /*!< DMA enable transmitter*/
#define USART_DMAReq_Rx                      ((uint16_t)0x0040) /*!< DMA enable receiver*/
#define IS_USART_DMAREQ(DMAREQ) ((((DMAREQ) & (uint16_t)0xFF3F) == 0x00) && ((DMAREQ) != (uint16_t)0x00)) /*!< DMA enable requests*/

/**
  * @}
  */

/** @defgroup USART_WakeUp_methods USART_WakeUp_methods
  * @{
  */

#define USART_WakeUp_IdleLine                ((uint16_t)0x0000) /*!<  Wakeup in IdleLine*/
#define USART_WakeUp_AddressMark             ((uint16_t)0x0800) /*!<  Wakeup in AddressMark*/
#define IS_USART_WAKEUP(WAKEUP) (((WAKEUP) == USART_WakeUp_IdleLine) || \
                                 ((WAKEUP) == USART_WakeUp_AddressMark)) /*!< WakeUp methods*/
/**
  * @}
  */

/** @defgroup USART_LIN_Break_Detection_Length USART_LIN_Break_Detection_Length
  * @{
  */

#define USART_LINBreakDetectLength_10b      ((uint16_t)0x0000) /*!<  LIN break detection length is 10 bit*/
#define USART_LINBreakDetectLength_11b      ((uint16_t)0x0020) /*!<  LIN break detection length is 11 bit*/
#define IS_USART_LIN_BREAK_DETECT_LENGTH(LENGTH) \
                               (((LENGTH) == USART_LINBreakDetectLength_10b) || \
                                ((LENGTH) == USART_LINBreakDetectLength_11b)) /*!<  LIN break detection length control*/
/**
  * @}
  */

/** @defgroup USART_IrDA_Low_Power USART_IrDA_Low_Power
  * @{
  */

#define USART_IrDAMode_LowPower              ((uint16_t)0x0004) /*!< IrDAMode is low power mode*/
#define USART_IrDAMode_Normal                ((uint16_t)0x0000) /*!< IrDAMode is normal mode*/
#define IS_USART_IRDA_MODE(MODE) (((MODE) == USART_IrDAMode_LowPower) || \
                                  ((MODE) == USART_IrDAMode_Normal)) /*!<  IrDA mode control*/
/**
  * @}
  */

/** @defgroup USART_Flags USART_Flags
  * @{
  */

#define USART_FLAG_CTS                       ((uint16_t)0x0200) /*!<  CTS  flag*/
#define USART_FLAG_LBD                       ((uint16_t)0x0100) /*!<  LIN break detection flag*/
#define USART_FLAG_TXE                       ((uint16_t)0x0080) /*!<  Transmit data register empty flag*/
#define USART_FLAG_TC                        ((uint16_t)0x0040) /*!<  Transmission complete flag*/
#define USART_FLAG_RXNE                      ((uint16_t)0x0020) /*!<  Read data register not empty flag*/
#define USART_FLAG_IDLE                      ((uint16_t)0x0010) /*!<  IDLE line detected flag*/
#define USART_FLAG_ORE                       ((uint16_t)0x0008) /*!<  Overrun error flag*/
#define USART_FLAG_NE                        ((uint16_t)0x0004) /*!<  Noise error flag*/
#define USART_FLAG_FE                        ((uint16_t)0x0002) /*!<  Framing error flag*/
#define USART_FLAG_PE                        ((uint16_t)0x0001) /*!<  Parity error flag*/
#define IS_USART_FLAG(FLAG) (((FLAG) == USART_FLAG_PE) || ((FLAG) == USART_FLAG_TXE) || \
                             ((FLAG) == USART_FLAG_TC) || ((FLAG) == USART_FLAG_RXNE) || \
                             ((FLAG) == USART_FLAG_IDLE) || ((FLAG) == USART_FLAG_LBD) || \
                             ((FLAG) == USART_FLAG_CTS) || ((FLAG) == USART_FLAG_ORE) || \
                             ((FLAG) == USART_FLAG_NE) || ((FLAG) == USART_FLAG_FE)) /*!<  USART Flags*/

#define IS_USART_CLEAR_FLAG(FLAG) ((((FLAG) & (uint16_t)0xFC9F) == 0x00) && ((FLAG) != (uint16_t)0x00)) /*!<  Clear Flags*/

#define IS_USART_BAUDRATE(BAUDRATE) (((BAUDRATE) > 0) && ((BAUDRATE) < 7500001)) /*!<  BAUDRATE Value range*/
#define IS_USART_ADDRESS(ADDRESS) ((ADDRESS) <= 0xF) /*!<  USART ADDRESS range*/
#define IS_USART_DATA(DATA) ((DATA) <= 0x1FF)  /*!<  USART DATA range*/

/**
  * @}
  */

/**
  * @}
  */

/* Exported macro ------------------------------------------------------------*/
/* Exported functions --------------------------------------------------------*/

/* Function used to set the USART configuration to the default reset state ***/
void USART_DeInit(USART_TypeDef* USARTx); /*!<  USART DeInit*/

/* Initialization and Configuration functions *********************************/
void USART_Init(USART_TypeDef* USARTx, USART_InitTypeDef* USART_InitStruct);/*!<  USART init*/
void USART_StructInit(USART_InitTypeDef* USART_InitStruct); /*!<  USART StructIni*/
void USART_ClockInit(USART_TypeDef* USARTx, USART_ClockInitTypeDef* USART_ClockInitStruct); /*!<  USART clock init*/
void USART_ClockStructInit(USART_ClockInitTypeDef* USART_ClockInitStruct); /*!<  USART clock struct init*/
void USART_Cmd(USART_TypeDef* USARTx, FunctionalState NewState); /*!<  USART enable*/
void USART_SetPrescaler(USART_TypeDef* USARTx, uint8_t USART_Prescaler); /*!<  USART set prescale*/
void USART_OverSampling8Cmd(USART_TypeDef* USARTx, FunctionalState NewState); /*!<  USART OverSampling8 control*/
void USART_OneBitMethodCmd(USART_TypeDef* USARTx, FunctionalState NewState); /*!<  USART OneBitMethod control*/

/* Data transfers functions ***************************************************/
void USART_SendData(USART_TypeDef* USARTx, uint16_t Data); /*!<  USART SendData*/
uint16_t USART_ReceiveData(USART_TypeDef* USARTx); /*!<  USART ReceiveData*/

/* Multi-Processor Communication functions ************************************/
void USART_SetAddress(USART_TypeDef* USARTx, uint8_t USART_Address); /*!<  USART Set Address*/
void USART_WakeUpConfig(USART_TypeDef* USARTx, uint16_t USART_WakeUp); /*!<  USART WakeUp Config*/
void USART_ReceiverWakeUpCmd(USART_TypeDef* USARTx, FunctionalState NewState); /*!<  USART receiver WakeUp control*/

/* LIN mode functions *********************************************************/
void USART_LINBreakDetectLengthConfig(USART_TypeDef* USARTx, uint16_t USART_LINBreakDetectLength); /*!<  USART LIN break detect length config*/
void USART_LINCmd(USART_TypeDef* USARTx, FunctionalState NewState); /*!<  USART LIN enable*/
void USART_SendBreak(USART_TypeDef* USARTx); /*!<  USART SendBreak*/

/* Half-duplex mode function **************************************************/
void USART_HalfDuplexCmd(USART_TypeDef* USARTx, FunctionalState NewState); /*!<  USART HalfDuplex control*/

/* Smartcard mode functions ***************************************************/
void USART_SmartCardCmd(USART_TypeDef* USARTx, FunctionalState NewState); /*!<  USART SmartCard mode control*/
void USART_SmartCardNACKCmd(USART_TypeDef* USARTx, FunctionalState NewState); /*!<  USART SmartCard NACK control*/
void USART_SetGuardTime(USART_TypeDef* USARTx, uint8_t USART_GuardTime); /*!<  USART SetGuard time*/

/* IrDA mode functions ********************************************************/
void USART_IrDAConfig(USART_TypeDef* USARTx, uint16_t USART_IrDAMode); /*!<  USART IrDA config*/
void USART_IrDACmd(USART_TypeDef* USARTx, FunctionalState NewState); /*!<  USART IrDA enable*/

/* DMA transfers management functions *****************************************/
void USART_DMACmd(USART_TypeDef* USARTx, uint16_t USART_DMAReq, FunctionalState NewState); /*!<  USART DMA enable*/

/*  Interrupts and flags management functions **********************************/

void USART_ITConfig(USART_TypeDef* USARTx, uint16_t USART_IT, FunctionalState NewState); /*!< USART IT config*/
FlagStatus USART_GetFlagStatus(USART_TypeDef* USARTx, uint16_t USART_FLAG); /*!<  USART Get flag status*/
void USART_ClearFlag(USART_TypeDef* USARTx, uint16_t USART_FLAG); /*!<  USART clear flag*/
ITStatus USART_GetITStatus(USART_TypeDef* USARTx, uint16_t USART_IT); /*!<  USART get IT status*/
void USART_ClearITPendingBit(USART_TypeDef* USARTx, uint16_t USART_IT); /*!<  USART Clear IT pending bit*/






#ifdef __cplusplus
}
#endif

#endif /*__HK32F4XX_USART_H */

/**
  * @}
  */




