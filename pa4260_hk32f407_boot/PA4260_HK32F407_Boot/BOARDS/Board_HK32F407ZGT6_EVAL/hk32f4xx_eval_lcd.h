/*******************************************************************************
* @copyright: Shenzhen Hangshun Chip Technology R&D Co., Ltd
* @filename:  hk32f4xx_eval_lcd.h
* @brief:     This file includes the LCD driver for LCD_ILI9806G
*             and LCD_ILI9806G Liquid Crystal Display Modules
*             of hk32f4xx-EVAL evaluation board.
* @author:    AE Team
*******************************************************************************/


/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __HK32F4XX_EVAL_LCD_H
#define __HK32F4XX_EVAL_LCD_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "hk32f4xx.h"
#include "fonts.h"

/* Exported types ------------------------------------------------------------*/
/* Exported constants --------------------------------------------------------*/
/* Exported macro ------------------------------------------------------------*/

/***************************************************************************************
2^26 =0X0400 0000 = 64MB,Each bank has 4 * 64MB=256MB
64MB:FSMC_Bank1_NORSRAM1:0X6000 0000 ~ 0X63FF FFFF
64MB:FSMC_Bank1_NORSRAM2:0X6400 0000 ~ 0X67FF FFFF
64MB:FSMC_Bank1_NORSRAM3:0X6800 0000 ~ 0X6BFF FFFF
64MB:FSMC_Bank1_NORSRAM4:0X6C00 0000 ~ 0X6FFF FFFF

Select BANK1-BORSRAM3 to connect TFT, with an address range of 0X6800 0000~0X6BFF FFFF
FSMC_A0 is connected to the DC (register/data selection) pin of the LCD
Register base address=0X6C00 0000
RAM base address=0X6D00 0000=0X6C00 0000+2 ^ 0 * 2=0X6800 0000+0X2=0X6800 0002
When selecting different address lines, the address needs to be recalculated
****************************************************************************************/

/*******************************FSMC parameter definition for ILI9806G display screen***************************/
//FSMC_Bank1_NORSRAM Address for LCD Command Operations
#define      FSMC_Addr_ILI9806G_CMD         ( ( uint32_t ) 0x68000000 )

//FSMC_Bank1_NORSRAM Address for LCD Data Operations
#define      FSMC_Addr_ILI9806G_DATA        ( ( uint32_t ) 0x68000002 )

//NOR/SRAM block determined by chip selection pins
#define      FSMC_Bank1_NORSRAMx           FSMC_Bank1_NORSRAM3


/*******************************ILI9806G Display 8080 Communication Pin Definition***************************/
/******Control signal line******/
#define      FSMC_AF                       GPIO_AF_12

//Film selection, choose NOR/SRAM block
#define      ILI9806G_CS_CLK                RCC_AHB1Periph_GPIOG
#define      ILI9806G_CS_PORT               GPIOG
#define      ILI9806G_CS_PIN                GPIO_Pin_10
#define      ILI9806G_CS_PinSource          GPIO_PinSource10

/*The DC pin is controlled by the address signal of FSMC, 
which determines the address used to access the LCD
PF0 FSMC_A0*/
#define      ILI9806G_DC_CLK                RCC_AHB1Periph_GPIOF
#define      ILI9806G_DC_PORT               GPIOF
#define      ILI9806G_DC_PIN                GPIO_Pin_0
#define      ILI9806G_DC_PinSource          GPIO_PinSource0

//WRITE
#define      ILI9806G_WR_CLK                RCC_AHB1Periph_GPIOD
#define      ILI9806G_WR_PORT               GPIOD
#define      ILI9806G_WR_PIN                GPIO_Pin_5
#define      ILI9806G_WR_PinSource          GPIO_PinSource5

//READ
#define      ILI9806G_RD_CLK                RCC_AHB1Periph_GPIOD
#define      ILI9806G_RD_PORT               GPIOD
#define      ILI9806G_RD_PIN                GPIO_Pin_4
#define      ILI9806G_RD_PinSource          GPIO_PinSource4

//RESET
#define      ILI9806G_RST_CLK               RCC_AHB1Periph_GPIOF
#define      ILI9806G_RST_PORT              GPIOF
#define      ILI9806G_RST_PIN               GPIO_Pin_11

//BACKLIGHT
#define      ILI9806G_BK_CLK                RCC_AHB1Periph_GPIOF
#define      ILI9806G_BK_PORT               GPIOF
#define      ILI9806G_BK_PIN                GPIO_Pin_9

/********DATA***************/
#define      ILI9806G_D0_CLK                RCC_AHB1Periph_GPIOD
#define      ILI9806G_D0_PORT               GPIOD
#define      ILI9806G_D0_PIN                GPIO_Pin_14
#define      ILI9806G_D0_PinSource          GPIO_PinSource14

#define      ILI9806G_D1_CLK                RCC_AHB1Periph_GPIOD
#define      ILI9806G_D1_PORT               GPIOD
#define      ILI9806G_D1_PIN                GPIO_Pin_15
#define      ILI9806G_D1_PinSource          GPIO_PinSource15

#define      ILI9806G_D2_CLK                RCC_AHB1Periph_GPIOD
#define      ILI9806G_D2_PORT               GPIOD
#define      ILI9806G_D2_PIN                GPIO_Pin_0
#define      ILI9806G_D2_PinSource          GPIO_PinSource0

#define      ILI9806G_D3_CLK                RCC_AHB1Periph_GPIOD
#define      ILI9806G_D3_PORT               GPIOD
#define      ILI9806G_D3_PIN                GPIO_Pin_1
#define      ILI9806G_D3_PinSource          GPIO_PinSource1

#define      ILI9806G_D4_CLK                RCC_AHB1Periph_GPIOE
#define      ILI9806G_D4_PORT               GPIOE
#define      ILI9806G_D4_PIN                GPIO_Pin_7
#define      ILI9806G_D4_PinSource          GPIO_PinSource7

#define      ILI9806G_D5_CLK                RCC_AHB1Periph_GPIOE
#define      ILI9806G_D5_PORT               GPIOE
#define      ILI9806G_D5_PIN                GPIO_Pin_8
#define      ILI9806G_D5_PinSource          GPIO_PinSource8

#define      ILI9806G_D6_CLK                RCC_AHB1Periph_GPIOE
#define      ILI9806G_D6_PORT               GPIOE
#define      ILI9806G_D6_PIN                GPIO_Pin_9
#define      ILI9806G_D6_PinSource          GPIO_PinSource9

#define      ILI9806G_D7_CLK                RCC_AHB1Periph_GPIOE
#define      ILI9806G_D7_PORT               GPIOE
#define      ILI9806G_D7_PIN                GPIO_Pin_10
#define      ILI9806G_D7_PinSource          GPIO_PinSource10

#define      ILI9806G_D8_CLK                RCC_AHB1Periph_GPIOE
#define      ILI9806G_D8_PORT               GPIOE
#define      ILI9806G_D8_PIN                GPIO_Pin_11
#define      ILI9806G_D8_PinSource          GPIO_PinSource11

#define      ILI9806G_D9_CLK                RCC_AHB1Periph_GPIOE
#define      ILI9806G_D9_PORT               GPIOE
#define      ILI9806G_D9_PIN                GPIO_Pin_12
#define      ILI9806G_D9_PinSource          GPIO_PinSource12

#define      ILI9806G_D10_CLK                RCC_AHB1Periph_GPIOE
#define      ILI9806G_D10_PORT               GPIOE
#define      ILI9806G_D10_PIN                GPIO_Pin_13
#define      ILI9806G_D10_PinSource          GPIO_PinSource13

#define      ILI9806G_D11_CLK                RCC_AHB1Periph_GPIOE
#define      ILI9806G_D11_PORT               GPIOE
#define      ILI9806G_D11_PIN                GPIO_Pin_14
#define      ILI9806G_D11_PinSource          GPIO_PinSource14

#define      ILI9806G_D12_CLK                RCC_AHB1Periph_GPIOE
#define      ILI9806G_D12_PORT               GPIOE
#define      ILI9806G_D12_PIN                GPIO_Pin_15
#define      ILI9806G_D12_PinSource          GPIO_PinSource15

#define      ILI9806G_D13_CLK                RCC_AHB1Periph_GPIOD
#define      ILI9806G_D13_PORT               GPIOD
#define      ILI9806G_D13_PIN                GPIO_Pin_8
#define      ILI9806G_D13_PinSource          GPIO_PinSource8

#define      ILI9806G_D14_CLK                RCC_AHB1Periph_GPIOD
#define      ILI9806G_D14_PORT               GPIOD
#define      ILI9806G_D14_PIN                GPIO_Pin_9
#define      ILI9806G_D14_PinSource          GPIO_PinSource9

#define      ILI9806G_D15_CLK                RCC_AHB1Periph_GPIOD
#define      ILI9806G_D15_PORT               GPIOD
#define      ILI9806G_D15_PIN                GPIO_Pin_10
#define      ILI9806G_D15_PinSource          GPIO_PinSource10

/*************************************** Debugging pre use ******************************************/
#define      DEBUG_DELAY()               Delay(0x5000)

/***************************** ILI934 display area's starting coordinates and total row column count ***************************/
#define      ILI9806G_DispWindow_X_Star         0     //The X coordinate of the starting point
#define      ILI9806G_DispWindow_Y_Star         0     //The Y coordinate of the starting point

#define             ILI9806G_LESS_PIXEL         480         //Pixel width in the shorter direction of the LCD screen
#define             ILI9806G_MORE_PIXEL         800         //Pixel width in the longer direction of the LCD screen

//XY pixel width that varies according to the scanning direction of the liquid crystal When calling the ILI9806GramScan function to set the direction, it will automatically change
extern uint16_t LCD_X_LENGTH, LCD_Y_LENGTH;

//LCD screen scanning mode The optional values for the parameter are 0-7
extern uint8_t LCD_SCAN_MODE;

/******************************* Define common colors for ILI934 display screens ********************************/
#define      BACKGROUND                     BLACK   //Default background color

#define      WHITE                         0xFFFF       //White
#define      BLACK                         0x0000      //Black
#define      GREY                          0xF7DE      //grey
#define      BLUE                          0x001F      //blue 
#define      BLUE2                         0x051F      //light blue 
#define      RED                           0xF800      //red
#define      MAGENTA                       0xF81F      //magenta 
#define      GREEN                         0x07E0      //green
#define      CYAN                          0x7FFF      //cyan 
#define      YELLOW                        0xFFE0      //yellow 
#define      BRED                          0xF81F
#define      GRED                          0xFFE0
#define      GBLUE                         0x07FF

/******************************* Define common commands for ILI934 ********************************/
#define      CMD_SetCoordinateX                 0x2A         //Set X coordinate
#define      CMD_SetCoordinateY                 0x2B         //Set Y coordinate
#define      CMD_SetPixel                       0x2C         //Fill pixels

#define                                     LCD_ClearLine                       ILI9806G_ClearLine

/* Exported functions ------------------------------------------------------- */

void                     ILI9806G_Init                    ( void );
void                     ILI9806G_Rst                     ( void );
void                     ILI9806G_BackLed_Control         ( FunctionalState enumState );
void                     ILI9806G_GramScan                ( uint8_t ucOtion );
void                     ILI9806G_OpenWindow              ( uint16_t usX, uint16_t usY, uint16_t usWidth, uint16_t usHeight );
void                     ILI9806G_Clear                   ( uint16_t usX, uint16_t usY, uint16_t usWidth, uint16_t usHeight );
void                     ILI9806G_SetPointPixel           ( uint16_t usX, uint16_t usY );
uint16_t                 ILI9806G_GetPointPixel           ( uint16_t usX, uint16_t usY );
void                     ILI9806G_DrawLine                ( uint16_t usX1, uint16_t usY1, uint16_t usX2, uint16_t usY2 );
void                     ILI9806G_DrawRectangle           ( uint16_t usX_Start, uint16_t usY_Start, uint16_t usWidth, uint16_t usHeight, uint8_t ucFilled );
void                     ILI9806G_DrawCircle              ( uint16_t usX_Center, uint16_t usY_Center, uint16_t usRadius, uint8_t ucFilled );
void                     ILI9806G_DispChar_EN             ( uint16_t usX, uint16_t usY, const char cChar );
void                     ILI9806G_DispStringLine_EN      ( uint16_t line, char * pStr );
void                     ILI9806G_DispString_EN                 ( uint16_t usX, uint16_t usY, char * pStr );
void                                            ILI9806G_DispString_EN_YDir         (   uint16_t usX, uint16_t usY,  char * pStr );
void                     ILI9806G_DispChar_CH             ( uint16_t usX, uint16_t usY, uint16_t usChar );
void                     ILI9806G_DispString_CH           ( uint16_t usX, uint16_t usY,  char * pStr );
void                     ILI9806G_DispString_EN_CH        ( uint16_t usX, uint16_t usY,  char * pStr );
void                                            ILI9806G_DispStringLine_EN_CH   (  uint16_t line, char * pStr );
void                                            ILI9806G_DispString_EN_YDir         (   uint16_t usX, uint16_t usY,  char * pStr );
void                                            ILI9806G_DispString_EN_CH_YDir  (   uint16_t usX, uint16_t usY, char * pStr );

void                                            LCD_SetFont                                         (sFONT *fonts);
sFONT                                       *LCD_GetFont                                            (void);
void                                            ILI9806G_ClearLine                                      (uint16_t Line);
void                                            LCD_SetBackColor                                (uint16_t Color);
void                                            LCD_SetTextColor                                (uint16_t Color)    ;
void                                            LCD_SetColors                                       (uint16_t TextColor, uint16_t BackColor);
void                                            LCD_GetColors                                       (uint16_t *TextColor, uint16_t *BackColor);

void ILI9806G_DisplayStringEx(uint16_t x,       
                              uint16_t y,                
                              uint16_t Font_width,   
                              uint16_t Font_Height,  
                              uint8_t *ptr,                  
                              uint16_t DrawModel);  

void ILI9806G_DisplayStringEx_YDir(uint16_t x,      
                                   uint16_t y,                
                                   uint16_t Font_width,   
                                   uint16_t Font_Height,  
                                   uint8_t *ptr,                  
                                   uint16_t DrawModel);  

void                 ILI9806G_Write_Cmd           ( uint16_t usCmd );

#endif /*__HK32F4XX_EVAL_LCD_H */


