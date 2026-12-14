/*******************************************************************************
* @copyright: Shenzhen Hangshun Chip Technology R&D Co., Ltd
* @filename:  hk32f4xx_eval_lcd.c
* @brief:     This file provides
*             This file includes the LCD driver for LCD_ILI9806G
*             and LCD_ILI9806G Liquid Crystal Display Modules
*             of hk32f4xx-EVAL evaluation board.
* @author:    AE Team
* @version:   V1.0.0/2024-07-08
*             1.Initial version
* @log:
*******************************************************************************/


/* Includes ------------------------------------------------------------------*/
#include "hk32f4xx_eval_lcd.h"
#include "fonts.h"

/** @addtogroup Utilities
  * @{
  */

/** @addtogroup HK32_EVAL
  * @{
  */

/** @addtogroup HK3240x_EVAL
  * @{
  */


/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/

/* Scaling fonts */
#define ZOOMMAXBUFF 16384
/* Private macro -------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/

/* Scaling fonts */
/* Cache for scaling, supporting a maximum of 128 * 128 */
uint8_t zoomBuff[ZOOMMAXBUFF] = {0};
uint8_t zoomTempBuff[1024] = {0};

/* XY pixel width that varies according to the scanning direction of the liquid crystal */
/* When calling the ILI9806GramScan function to set the direction, it will automatically change */
uint16_t LCD_X_LENGTH = ILI9806G_MORE_PIXEL;
uint16_t LCD_Y_LENGTH = ILI9806G_LESS_PIXEL;

/* LCD screen scanning mode, this variable is mainly
used to facilitate the selection of touch screen
calculation parameters The optional values for
the parameter are 0-7 When calling the ILI9806GramScan
function to set the direction, it will automatically change
When the LCD is just initialized, it will use this default value */
uint8_t LCD_SCAN_MODE = 6;

/* English font */
static sFONT *LCD_Currentfonts = &Font16x32;
/* Front view */
static uint16_t CurrentTextColor   = WHITE;
/* Background color */
static uint16_t CurrentBackColor   = BLACK;
/* Cache the font data read back */
static uint8_t ucBuffer [ WIDTH_CH_CHAR * HEIGHT_CH_CHAR / 8 ];

/* Private function prototypes -----------------------------------------------*/
static uint16_t             ILI9806G_Read_Data           ( void );
static void                 ILI9806G_Delay               ( __IO uint32_t nCount );
static void                 ILI9806G_GPIO_Config         ( void );
static void                 ILI9806G_FSMC_Config         ( void );
static void                 ILI9806G_REG_Config          ( void );
static void                 ILI9806G_SetCursor           ( uint16_t usX, uint16_t usY );
static __INLINE void        ILI9806G_FillColor           ( uint32_t ulAmout_Point, uint16_t usColor );
static uint16_t             ILI9806G_Read_PixelData      ( void );

/* Private functions ---------------------------------------------------------*/

/**
  * @brief  Simple delay function
  * @param  nCount:Delay count value
  * @retval None
  */
static void Delay ( __IO uint32_t nCount )
{
    for ( ; nCount != 0; nCount -- )
    {
        ;
    }
}

/**
  * @brief  Write command to ILI9806G
  * @param  UsCMD: Command to be written (table register address)
  * @retval None
  */
void ILI9806G_Write_Cmd ( uint16_t usCmd )
{
    * ( __IO uint16_t * ) ( FSMC_Addr_ILI9806G_CMD ) = usCmd;
}

/**
  * @brief  Write data to ILI9806G
  * @param  UsData: Data to be written
  * @retval None
  */
static void ILI9806G_Write_Data ( uint16_t usData )
{
    * ( __IO uint16_t * ) ( FSMC_Addr_ILI9806G_DATA ) = usData;
}

/**
  * @brief  Read data from ILI9806G
  * @param  None
  * @retval Read data
  */
static uint16_t ILI9806G_Read_Data ( void )
{
    return ( * ( __IO uint16_t * ) ( FSMC_Addr_ILI9806G_DATA ) );
}

/**
  * @brief  Used for ILI9806G simple delay function
  * @param  nCount:Delay count value
  * @retval None
  */
static void ILI9806G_Delay ( __IO uint32_t nCount )
{
    for ( ; nCount != 0; nCount -- )
    {
        ;
    }
}

/**
  * @brief  Initialize the IO pins of ILI9806G
  * @param  None
  * @retval None
  */
static void ILI9806G_GPIO_Config ( void )
{
    GPIO_InitTypeDef GPIO_InitStructure;

    /* Enable FSMC to correspond to the corresponding pin clock */
    RCC_AHB1PeriphClockCmd (

    /* Control signal */
    ILI9806G_CS_CLK | ILI9806G_DC_CLK | ILI9806G_WR_CLK |
    ILI9806G_RD_CLK | ILI9806G_BK_CLK | ILI9806G_RST_CLK |

    /* Data signal */
    ILI9806G_D0_CLK | ILI9806G_D1_CLK |    ILI9806G_D2_CLK |
    ILI9806G_D3_CLK | ILI9806G_D4_CLK | ILI9806G_D5_CLK |
    ILI9806G_D6_CLK | ILI9806G_D7_CLK | ILI9806G_D8_CLK |
    ILI9806G_D9_CLK | ILI9806G_D10_CLK | ILI9806G_D11_CLK |
    ILI9806G_D12_CLK | ILI9806G_D13_CLK | ILI9806G_D14_CLK |
    ILI9806G_D15_CLK, ENABLE );


    /* Configure the data lines corresponding to FSMC, FSMC-D0~D15 */
    GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_Level_3;

    GPIO_InitStructure.GPIO_Pin = ILI9806G_D0_PIN;
    GPIO_Init(ILI9806G_D0_PORT, &GPIO_InitStructure);
    GPIO_PinAFConfig(ILI9806G_D0_PORT, ILI9806G_D0_PinSource, FSMC_AF);

    GPIO_InitStructure.GPIO_Pin = ILI9806G_D1_PIN;
    GPIO_Init(ILI9806G_D1_PORT, &GPIO_InitStructure);
    GPIO_PinAFConfig(ILI9806G_D1_PORT, ILI9806G_D1_PinSource, FSMC_AF);

    GPIO_InitStructure.GPIO_Pin = ILI9806G_D2_PIN;
    GPIO_Init(ILI9806G_D2_PORT, &GPIO_InitStructure);
    GPIO_PinAFConfig(ILI9806G_D2_PORT, ILI9806G_D2_PinSource, FSMC_AF);

    GPIO_InitStructure.GPIO_Pin = ILI9806G_D3_PIN;
    GPIO_Init(ILI9806G_D3_PORT, &GPIO_InitStructure);
    GPIO_PinAFConfig(ILI9806G_D3_PORT, ILI9806G_D3_PinSource, FSMC_AF);

    GPIO_InitStructure.GPIO_Pin = ILI9806G_D4_PIN;
    GPIO_Init(ILI9806G_D4_PORT, &GPIO_InitStructure);
    GPIO_PinAFConfig(ILI9806G_D4_PORT, ILI9806G_D4_PinSource, FSMC_AF);

    GPIO_InitStructure.GPIO_Pin = ILI9806G_D5_PIN;
    GPIO_Init(ILI9806G_D5_PORT, &GPIO_InitStructure);
    GPIO_PinAFConfig(ILI9806G_D5_PORT, ILI9806G_D5_PinSource, FSMC_AF);

    GPIO_InitStructure.GPIO_Pin = ILI9806G_D6_PIN;
    GPIO_Init(ILI9806G_D6_PORT, &GPIO_InitStructure);
    GPIO_PinAFConfig(ILI9806G_D6_PORT, ILI9806G_D6_PinSource, FSMC_AF);

    GPIO_InitStructure.GPIO_Pin = ILI9806G_D7_PIN;
    GPIO_Init(ILI9806G_D7_PORT, &GPIO_InitStructure);
    GPIO_PinAFConfig(ILI9806G_D7_PORT, ILI9806G_D7_PinSource, FSMC_AF);

    GPIO_InitStructure.GPIO_Pin = ILI9806G_D8_PIN;
    GPIO_Init(ILI9806G_D8_PORT, &GPIO_InitStructure);
    GPIO_PinAFConfig(ILI9806G_D8_PORT, ILI9806G_D8_PinSource, FSMC_AF);

    GPIO_InitStructure.GPIO_Pin = ILI9806G_D9_PIN;
    GPIO_Init(ILI9806G_D9_PORT, &GPIO_InitStructure);
    GPIO_PinAFConfig(ILI9806G_D9_PORT, ILI9806G_D9_PinSource, FSMC_AF);

    GPIO_InitStructure.GPIO_Pin = ILI9806G_D10_PIN;
    GPIO_Init(ILI9806G_D10_PORT, &GPIO_InitStructure);
    GPIO_PinAFConfig(ILI9806G_D10_PORT, ILI9806G_D10_PinSource, FSMC_AF);

    GPIO_InitStructure.GPIO_Pin = ILI9806G_D11_PIN;
    GPIO_Init(ILI9806G_D11_PORT, &GPIO_InitStructure);
    GPIO_PinAFConfig(ILI9806G_D11_PORT, ILI9806G_D11_PinSource, FSMC_AF);

    GPIO_InitStructure.GPIO_Pin = ILI9806G_D12_PIN;
    GPIO_Init(ILI9806G_D12_PORT, &GPIO_InitStructure);
    GPIO_PinAFConfig(ILI9806G_D12_PORT, ILI9806G_D12_PinSource, FSMC_AF);

    GPIO_InitStructure.GPIO_Pin = ILI9806G_D13_PIN;
    GPIO_Init(ILI9806G_D13_PORT, &GPIO_InitStructure);
    GPIO_PinAFConfig(ILI9806G_D13_PORT, ILI9806G_D13_PinSource, FSMC_AF);

    GPIO_InitStructure.GPIO_Pin = ILI9806G_D14_PIN;
    GPIO_Init(ILI9806G_D14_PORT, &GPIO_InitStructure);
    GPIO_PinAFConfig(ILI9806G_D14_PORT, ILI9806G_D14_PinSource, FSMC_AF);

    GPIO_InitStructure.GPIO_Pin = ILI9806G_D15_PIN;
    GPIO_Init(ILI9806G_D15_PORT, &GPIO_InitStructure);
    GPIO_PinAFConfig(ILI9806G_D15_PORT, ILI9806G_D15_PinSource, FSMC_AF);

    /* Configure the control lines corresponding to FSMC
     * FSMC_NOE   :LCD-RD
     * FSMC_NWE   :LCD-WR
     * FSMC_NE1   :LCD-CS
     * FSMC_A0    :LCD-DC
     */
    GPIO_InitStructure.GPIO_Pin = ILI9806G_RD_PIN;
    GPIO_Init(ILI9806G_RD_PORT, &GPIO_InitStructure);
    GPIO_PinAFConfig(ILI9806G_RD_PORT, ILI9806G_RD_PinSource, FSMC_AF);

    GPIO_InitStructure.GPIO_Pin = ILI9806G_WR_PIN;
    GPIO_Init(ILI9806G_WR_PORT, &GPIO_InitStructure);
    GPIO_PinAFConfig(ILI9806G_WR_PORT, ILI9806G_WR_PinSource, FSMC_AF);

    GPIO_InitStructure.GPIO_Pin = ILI9806G_CS_PIN;
    GPIO_Init(ILI9806G_CS_PORT, &GPIO_InitStructure);
    GPIO_PinAFConfig(ILI9806G_CS_PORT, ILI9806G_CS_PinSource, FSMC_AF);

    GPIO_InitStructure.GPIO_Pin = ILI9806G_DC_PIN;
    GPIO_Init(ILI9806G_DC_PORT, &GPIO_InitStructure);
    GPIO_PinAFConfig(ILI9806G_DC_PORT, ILI9806G_DC_PinSource, FSMC_AF);


    /* Configure LCD reset RST control pin */
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;
    GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;

    GPIO_InitStructure.GPIO_Pin = ILI9806G_RST_PIN;
    GPIO_Init ( ILI9806G_RST_PORT, & GPIO_InitStructure );

    /* Configure LCD backlight control pin BK */
    GPIO_InitStructure.GPIO_Pin = ILI9806G_BK_PIN;
    GPIO_Init ( ILI9806G_BK_PORT, & GPIO_InitStructure );

}

/**
 * @brief  LCD FSMC mode configuration
 * @param  None
 * @retval None
 */
static void ILI9806G_FSMC_Config ( void )
{
    FSMC_NORSRAMInitTypeDef  FSMC_NORSRAMInitStructure;
    FSMC_NORSRAMTimingInitTypeDef  readWriteTiming;
    
    FSMC_NORSRAMStructInit(&FSMC_NORSRAMInitStructure);

    /* Enable FSMC clock */
    RCC_AHB3PeriphClockCmd(RCC_AHB3Periph_FSMC, ENABLE);

    /* Address establishment time (ADDSET) is 1 HCLK 5/168M=30ns */
    readWriteTiming.FSMC_AddressSetupTime      = 0x04;

    /* Data retention time (DATAST)+1 HCLK=12/168M=72ns */
    readWriteTiming.FSMC_DataSetupTime         = 0x0b;

    /* Select the control mode */

    /* Mode B, asynchronous NOR FLASH mode, matched with the 8080 timing of ILI9806G */
    readWriteTiming.FSMC_AccessMode            = FSMC_AccessMode_B;

    /* The following configuration is not related to Mode B */

    /* Address Hold Time (ADDHLD) mode A not used */

    /* Address retention time */
    readWriteTiming.FSMC_AddressHoldTime       = 0x00;

    /* Set bus conversion cycle, only for NOR operation in reuse mode */
    readWriteTiming.FSMC_BusTurnAroundDuration = 0x00;

    /* Set clock division for synchronous type memory only */
    readWriteTiming.FSMC_CLKDivision           = 0x00;

    /* Data retention time, only used for synchronous NOR */
    readWriteTiming.FSMC_DataLatency           = 0x00;

    FSMC_NORSRAMInitStructure.FSMC_Bank                  = FSMC_Bank1_NORSRAMx;
    FSMC_NORSRAMInitStructure.FSMC_DataAddressMux        = FSMC_DataAddressMux_Disable;
    FSMC_NORSRAMInitStructure.FSMC_MemoryType            = FSMC_MemoryType_NOR;
    FSMC_NORSRAMInitStructure.FSMC_MemoryDataWidth       = FSMC_MemoryDataWidth_16b;
    FSMC_NORSRAMInitStructure.FSMC_BurstAccessMode       = FSMC_BurstAccessMode_Disable;
    FSMC_NORSRAMInitStructure.FSMC_WaitSignalPolarity    = FSMC_WaitSignalPolarity_Low;
    FSMC_NORSRAMInitStructure.FSMC_WrapMode              = FSMC_WrapMode_Disable;
    FSMC_NORSRAMInitStructure.FSMC_WaitSignalActive      = FSMC_WaitSignalActive_BeforeWaitState;
    FSMC_NORSRAMInitStructure.FSMC_WriteOperation        = FSMC_WriteOperation_Enable;
    FSMC_NORSRAMInitStructure.FSMC_WaitSignal            = FSMC_WaitSignal_Disable;
    FSMC_NORSRAMInitStructure.FSMC_ExtendedMode          = FSMC_ExtendedMode_Disable;
    FSMC_NORSRAMInitStructure.FSMC_WriteBurst            = FSMC_WriteBurst_Disable;
    FSMC_NORSRAMInitStructure.FSMC_ReadWriteTimingStruct = &readWriteTiming;
    FSMC_NORSRAMInitStructure.FSMC_WriteTimingStruct     = &readWriteTiming;

    FSMC_NORSRAMInit ( & FSMC_NORSRAMInitStructure );

    /* Enable FSMC_Bank1_NORSRAM3 */
    FSMC_NORSRAMCmd ( FSMC_Bank1_NORSRAMx, ENABLE );

}

/**
 * @brief  Initialize ILI9806G register
 * @param  None
 * @retval None
 */
static void ILI9806G_REG_Config ( void )
{
    /* Start Initial Sequence */

    /* EXTC Command Set enable register */
    ILI9806G_Write_Cmd(0xFF);
    ILI9806G_Write_Data(0xFF);
    ILI9806G_Write_Data(0x98);
    ILI9806G_Write_Data(0x06);

    /* SPI Interface Setting */
    ILI9806G_Write_Cmd(0xBA);
    ILI9806G_Write_Data(0x60);

    /* GIP 1 */
    ILI9806G_Write_Cmd(0xBC);
    ILI9806G_Write_Data(0x01);
    ILI9806G_Write_Data(0x0E);
    ILI9806G_Write_Data(0x61);
    ILI9806G_Write_Data(0xFB);
    ILI9806G_Write_Data(0x10);
    ILI9806G_Write_Data(0x10);
    ILI9806G_Write_Data(0x0B);
    ILI9806G_Write_Data(0x0F);
    ILI9806G_Write_Data(0x2E);
    ILI9806G_Write_Data(0x73);
    ILI9806G_Write_Data(0xFF);
    ILI9806G_Write_Data(0xFF);
    ILI9806G_Write_Data(0x0E);
    ILI9806G_Write_Data(0x0E);
    ILI9806G_Write_Data(0x00);
    ILI9806G_Write_Data(0x03);
    ILI9806G_Write_Data(0x66);
    ILI9806G_Write_Data(0x63);
    ILI9806G_Write_Data(0x01);
    ILI9806G_Write_Data(0x00);
    ILI9806G_Write_Data(0x00);

    /* GIP 2 */
    ILI9806G_Write_Cmd(0xBD);
    ILI9806G_Write_Data(0x01);
    ILI9806G_Write_Data(0x23);
    ILI9806G_Write_Data(0x45);
    ILI9806G_Write_Data(0x67);
    ILI9806G_Write_Data(0x01);
    ILI9806G_Write_Data(0x23);
    ILI9806G_Write_Data(0x45);
    ILI9806G_Write_Data(0x67);

    /* GIP 3 */
    ILI9806G_Write_Cmd(0xBE);
    ILI9806G_Write_Data(0x00);
    ILI9806G_Write_Data(0x21);
    ILI9806G_Write_Data(0xAB);
    ILI9806G_Write_Data(0x60);
    ILI9806G_Write_Data(0x22);
    ILI9806G_Write_Data(0x22);
    ILI9806G_Write_Data(0x22);
    ILI9806G_Write_Data(0x22);
    ILI9806G_Write_Data(0x22);

    /* Vcom */
    ILI9806G_Write_Cmd(0xC7);
    ILI9806G_Write_Data(0x6F);

    /* EN_volt_reg */
    ILI9806G_Write_Cmd(0xED);
    ILI9806G_Write_Data(0x7F);
    ILI9806G_Write_Data(0x0F);
    ILI9806G_Write_Data(0x00);

    /* Power Control 1 */
    ILI9806G_Write_Cmd(0xC0);
    ILI9806G_Write_Data(0x37);
    ILI9806G_Write_Data(0x0B);
    ILI9806G_Write_Data(0x0A);

    /* LVGL */
    ILI9806G_Write_Cmd(0xFC);
    ILI9806G_Write_Data(0x0A);

    /* Engineering Setting */
    ILI9806G_Write_Cmd(0xDF);
    ILI9806G_Write_Data(0x00);
    ILI9806G_Write_Data(0x00);
    ILI9806G_Write_Data(0x00);
    ILI9806G_Write_Data(0x00);
    ILI9806G_Write_Data(0x00);
    ILI9806G_Write_Data(0x20);

    /* DVDD Voltage Setting */
    ILI9806G_Write_Cmd(0xF3);
    ILI9806G_Write_Data(0x74);

    /* Display Inversion Control */
    ILI9806G_Write_Cmd(0xB4);
    ILI9806G_Write_Data(0x00);
    ILI9806G_Write_Data(0x00);
    ILI9806G_Write_Data(0x00);

    /* 480x800 */
    ILI9806G_Write_Cmd(0xF7);
    ILI9806G_Write_Data(0x8A);

    /* Frame Rate */
    ILI9806G_Write_Cmd(0xB1);
    ILI9806G_Write_Data(0x00);
    ILI9806G_Write_Data(0x12);
    ILI9806G_Write_Data(0x13);

    /* Panel Timing Control */
    ILI9806G_Write_Cmd(0xF2);
    ILI9806G_Write_Data(0x80);
    ILI9806G_Write_Data(0x5B);
    ILI9806G_Write_Data(0x40);
    ILI9806G_Write_Data(0x28);

    /* Power Control 2 */
    ILI9806G_Write_Cmd(0xC1);
    ILI9806G_Write_Data(0x17);
    ILI9806G_Write_Data(0x7D);
    ILI9806G_Write_Data(0x7A);
    ILI9806G_Write_Data(0x20);

    ILI9806G_Write_Cmd(0xE0);
    ILI9806G_Write_Data(0x00); //P1
    ILI9806G_Write_Data(0x11); //P2
    ILI9806G_Write_Data(0x1C); //P3
    ILI9806G_Write_Data(0x0E); //P4
    ILI9806G_Write_Data(0x0F); //P5
    ILI9806G_Write_Data(0x0C); //P6
    ILI9806G_Write_Data(0xC7); //P7
    ILI9806G_Write_Data(0x06); //P8
    ILI9806G_Write_Data(0x06); //P9
    ILI9806G_Write_Data(0x0A); //P10
    ILI9806G_Write_Data(0x10); //P11
    ILI9806G_Write_Data(0x12); //P12
    ILI9806G_Write_Data(0x0A); //P13
    ILI9806G_Write_Data(0x10); //P14
    ILI9806G_Write_Data(0x02); //P15
    ILI9806G_Write_Data(0x00); //P16

    ILI9806G_Write_Cmd(0xE1);
    ILI9806G_Write_Data(0x00); //P1
    ILI9806G_Write_Data(0x12); //P2
    ILI9806G_Write_Data(0x18); //P3
    ILI9806G_Write_Data(0x0C); //P4
    ILI9806G_Write_Data(0x0F); //P5
    ILI9806G_Write_Data(0x0A); //P6
    ILI9806G_Write_Data(0x77); //P7
    ILI9806G_Write_Data(0x06); //P8
    ILI9806G_Write_Data(0x07); //P9
    ILI9806G_Write_Data(0x0A); //P10
    ILI9806G_Write_Data(0x0E); //P11
    ILI9806G_Write_Data(0x0B); //P12
    ILI9806G_Write_Data(0x10); //P13
    ILI9806G_Write_Data(0x1D); //P14
    ILI9806G_Write_Data(0x17); //P15
    ILI9806G_Write_Data(0x00); //P16

    /* Tearing Effect ON */
    ILI9806G_Write_Cmd(0x35);
    ILI9806G_Write_Data(0x00);

    ILI9806G_Write_Cmd(0x3A);
    ILI9806G_Write_Data(0x55);

    /* Exit Sleep */
    ILI9806G_Write_Cmd(0x11);
    DEBUG_DELAY ();

    /* Display On */
    ILI9806G_Write_Cmd(0x29);

}


/**
 * @brief  ILI9806G initialization function, if you want to use LCD, be sure to call this function
 * @param  None
 * @retval None
 */
void ILI9806G_Init ( void )
{
    /* ILI9806G LCD GPIO initialization */
    ILI9806G_GPIO_Config ();
    ILI9806G_FSMC_Config ();

    /* ILI9806G LCD REG initialization */
    ILI9806G_Rst ();
    ILI9806G_REG_Config ();

    /* Set default scanning direction, with 6 modes
       being the default display direction for most LCD routines  */
    ILI9806G_GramScan(LCD_SCAN_MODE);

    /* Clear screen, Display black */
    ILI9806G_Clear(0, 0, LCD_X_LENGTH, LCD_Y_LENGTH);

    /* Turn on the LCD backlight */
    ILI9806G_BackLed_Control ( ENABLE );
}


/**
 * @brief  ILI9806G Backlight LED Control
 * @param  enumState:Determine whether to enable backlight LED
 * @retval None
 */
void ILI9806G_BackLed_Control ( FunctionalState enumState )
{
    if ( enumState )
        GPIO_SetBits( ILI9806G_BK_PORT, ILI9806G_BK_PIN );
    else
        GPIO_ResetBits( ILI9806G_BK_PORT, ILI9806G_BK_PIN );
}

/**
 * @brief  ILI9806G Software Reset
 * @param  None
 * @retval None
 */
void ILI9806G_Rst ( void )
{
    /* Low level reset */
    GPIO_ResetBits ( ILI9806G_RST_PORT, ILI9806G_RST_PIN );
    ILI9806G_Delay ( 30000 );
    GPIO_SetBits ( ILI9806G_RST_PORT, ILI9806G_RST_PIN );
    ILI9806G_Delay ( 30000 );
}

/**
 * @brief  Set the scanning direction of the GRAM for ILI9806G
 * @param  ucOption: Select the scanning direction for GRAM
 *     @arg 0-7 :The optional values for the parameters are in the eight directions of 0-7
 *      £¡£¡£¡ The 0, 3, 5, and 6 modes are suitable for displaying text from left to right,
 *      Not recommended to use other modes to display text.
 *      Other modes may have a mirror effect when displaying text
 *      The X direction pixels of 0, 2, 4, and 6 modes are 480, and the Y direction pixels are 854
 *      In modes 1, 3, 5, and 7, the X direction pixels are 854 and the Y direction pixels are 480
 *      Among them, 6 modes are the default display directions for most LCD routines
 *      Among them, 3 modes are the directions used by the camera routine
 *      The 0 mode is the direction used by the BMP image display routine
 * @note  Coordinate legend: A represents up, V represents down,<represents left,>represents right
 *          X represents the X-axis, Y represents the Y-axis
 *      ------------------------------------------------------------
 *      Mode0£º             .       Mode1£º     .   Mode2£º         .   Mode3£º
 *                          A       .                   A       .       A                   .       A
 *                          |       .                   |       .       |                   .       |
 *                          Y       .                   X       .       Y                   .       X
 *                          0       .                   1       .       2                   .       3
 *          <--- X0 o       .   <----Y1 o       .       o 2X--->  .     o 3Y--->
 *      ------------------------------------------------------------
 *      Mode4£º             .   Mode5£º         .   Mode6£º         .   Mode7£º
 *          <--- X4 o       .   <--- Y5 o       .       o 6X--->  .     o 7Y--->
 *                          4       .                   5       .       6                   .       7
 *                          Y       .                   X       .       Y                   .       X
 *                          |       .                   |       .       |                   .       |
 *                          V       .                   V       .       V                   .       V
 *      ---------------------------------------------------------
 *                                                   LCDScreen example
 *                                      |-----------------|
 *                                      |           XxxLogo |
 *                                      |                                   |
 *                                      |                                   |
 *                                      |                                   |
 *                                      |                                   |
 *                                      |                                   |
 *                                      |                                   |
 *                                      |                                   |
 *                                      |                                   |
 *                                      |-----------------|
 *                                      Screen front (width 480, height 854)
 * @retval None
*******************************************************/
void ILI9806G_GramScan ( uint8_t ucOption )
{
    /* Parameter check, can only input 0-7 */
    if (ucOption > 7 )
        return;

    /* Update the value of LCD_SCAN MODE according to the mode,
    mainly used for selecting calculation parameters on the touch screen */
    LCD_SCAN_MODE = ucOption;

    /* Update pixel width in XY direction according to the mode */
    if (ucOption % 2 == 0)
    {
        /* In the 0 2 4 6 mode, the pixel width in the X
           direction is 480, and in the Y direction it is 854 */
        LCD_X_LENGTH = ILI9806G_LESS_PIXEL;
        LCD_Y_LENGTH =  ILI9806G_MORE_PIXEL;
    }
    else
    {
        /* In the 1 3 5 7 mode, the pixel width in the X
           direction is 854, and in the Y direction it is 480 */
        LCD_X_LENGTH = ILI9806G_MORE_PIXEL;
        LCD_Y_LENGTH =  ILI9806G_LESS_PIXEL;
    }

    /* The top 3 bits of the 0x36 command parameter
        can be used to set the GRAM scanning direction */
    ILI9806G_Write_Cmd ( 0x36 );

    /* Set LCD parameters based on the value of ucOption, with a total of 0-7 modes */
    ILI9806G_Write_Data (0x00 | (ucOption << 5));
    ILI9806G_Write_Cmd ( CMD_SetCoordinateX );

    /* The starting coordinate of x is 8 digits higher */
    ILI9806G_Write_Data ( 0x00 );

    /* The starting coordinate of x is 8 digits lower*/
    ILI9806G_Write_Data ( 0x00 );

    /* The ending coordinate of x is 8 digits higher */
    ILI9806G_Write_Data ( ((LCD_X_LENGTH - 1) >> 8) & 0xFF );

    /* The ending coordinate of x is 8 digits lower */
    ILI9806G_Write_Data ( (LCD_X_LENGTH - 1) & 0xFF );

    ILI9806G_Write_Cmd ( CMD_SetCoordinateY );

    /* The starting coordinate of y is 8 digits higher */
    ILI9806G_Write_Data ( 0x00 );

    /* The starting coordinate of y is 8 digits lower*/
    ILI9806G_Write_Data ( 0x00 );

    /* The ending coordinate of y is 8 digits higher */
    ILI9806G_Write_Data ( ((LCD_Y_LENGTH - 1) >> 8) & 0xFF );

    /* The ending coordinate of y is 8 digits lower */
    ILI9806G_Write_Data ( (LCD_Y_LENGTH - 1) & 0xFF );

    /* write gram start */
    ILI9806G_Write_Cmd ( CMD_SetPixel );
}

/**
 * @brief  Open a window on the ILI9806G monitor
 * @param  usX: The starting point X coordinate of the window in a specific scanning direction
 * @param  usY: Y coordinate of the starting point of the window in a specific scanning direction
 * @param  usWidth: The width of the window
 * @param  usHeight: The height of the window
 * @retval None
 */
void ILI9806G_OpenWindow ( uint16_t usX, uint16_t usY, uint16_t usWidth, uint16_t usHeight )
{
    /* Set X coordinate */
    ILI9806G_Write_Cmd ( CMD_SetCoordinateX );

    /* First increase by 8 digits, then decrease by 8 digits */
    ILI9806G_Write_Data ( usX >> 8  );

    /* Set starting and ending points */
    ILI9806G_Write_Data ( usX & 0xff  );
    ILI9806G_Write_Data ( ( usX + usWidth - 1 ) >> 8  );
    ILI9806G_Write_Data ( ( usX + usWidth - 1 ) & 0xff  );

    /* Set Y coordinate */
    ILI9806G_Write_Cmd ( CMD_SetCoordinateY );
    ILI9806G_Write_Data ( usY >> 8  );
    ILI9806G_Write_Data ( usY & 0xff  );
    ILI9806G_Write_Data ( ( usY + usHeight - 1 ) >> 8 );
    ILI9806G_Write_Data ( ( usY + usHeight - 1) & 0xff );
}

/**
 * @brief  Set cursor coordinates for ILI9806G
 * @param  usX £ºThe X coordinate of the cursor in a specific scanning direction
 * @param  usY £ºThe Y coordinate of the cursor in a specific scanning direction
 * @retval None
 */
static void ILI9806G_SetCursor ( uint16_t usX, uint16_t usY )
{
    ILI9806G_OpenWindow ( usX, usY, 1, 1 );
}

/**
 * @brief  Fill pixels with a certain color on the ILI9806G monitor
 * @param  ulAmout_Point:The total number of pixels to be filled with color
 * @param  usColor:Color
 * @retval None
 */
static __INLINE void ILI9806G_FillColor ( uint32_t ulAmout_Point, uint16_t usColor )
{
    uint32_t i = 0;

    /* memory write */
    ILI9806G_Write_Cmd ( CMD_SetPixel );

    for ( i = 0; i < ulAmout_Point; i ++ )
        ILI9806G_Write_Data ( usColor );

}

/**
 * @brief  Clear a certain window of the ILI9806G monitor with a certain color
 * @param  usX £ºThe starting point X coordinate of the window in a specific scanning direction
 * @param  usY £ºThe starting point Y coordinate of the window in a specific scanning direction
 * @param  usWidth £ºThe width of the window
 * @param  usHeight £ºThe height of the window
 * @note   The LCD_SetBackColor, LCD_SetTextColor, and LCD_SetColors functions can be used to set colors
 * @retval None
 */
void ILI9806G_Clear ( uint16_t usX, uint16_t usY, uint16_t usWidth, uint16_t usHeight )
{
    ILI9806G_OpenWindow ( usX, usY, usWidth, usHeight );

    ILI9806G_FillColor ( usWidth * usHeight, CurrentBackColor );
}

/**
 * @brief  Fill a certain point of the ILI9806G monitor with a certain color
 * @param  usX £ºThe X coordinate of the point in a specific scanning direction
 * @param  usY £ºThe Y coordinate of the point in a specific scanning direction
 * @note   The LCD_SetBackColor, LCD_SetTextColor, and LCD_SetColors functions can be used to set colors
 * @retval None
 */
void ILI9806G_SetPointPixel ( uint16_t usX, uint16_t usY )
{
    if ( ( usX < LCD_X_LENGTH ) && ( usY < LCD_Y_LENGTH ) )
    {
        ILI9806G_SetCursor ( usX, usY );

        ILI9806G_FillColor ( 1, CurrentTextColor );
    }
}

/**
 * @brief  Read one pixel data of ILI9806G GRAN
 * @param  None
 * @retval pixel data
 */
static uint16_t ILI9806G_Read_PixelData ( void )
{
    uint16_t usR = 0, usG = 0, usB = 0 ;

    /* Read Data */
    ILI9806G_Write_Cmd ( 0x2E );

    /*FIRST READ OUT DUMMY DATA*/
    usR = ILI9806G_Read_Data ();

    /*READ OUT RED DATA  */
    usR = ILI9806G_Read_Data ();

    /*READ OUT BLUE DATA*/
    usB = ILI9806G_Read_Data ();

    /*READ OUT GREEN DATA*/
    usG = ILI9806G_Read_Data ();

    return ( ( ( usR >> 11 ) << 11 ) | ( ( usG >> 10 ) << 5 ) | ( usB >> 11 ) );

}

/**
 * @brief  Obtain pixel data of a certain coordinate point on the ILI9806G monitor
 * @param  usX £ºThe X coordinate of the point in a specific scanning direction
 * @param  usY £ºThe Y coordinate of the point in a specific scanning direction
 * @retval pixel data
 */
uint16_t ILI9806G_GetPointPixel ( uint16_t usX, uint16_t usY )
{
    uint16_t usPixelData;

    ILI9806G_SetCursor ( usX, usY );

    usPixelData = ILI9806G_Read_PixelData ();

    return usPixelData;
}

/**
 * @brief  Using Bresenham algorithm to draw line segments on ILI9806G monitor
 * @param  usX1 £ºX coordinate of one endpoint of a line segment in a specific scanning direction
 * @param  usY1 £ºY coordinate of one endpoint of a line segment in a specific scanning direction
 * @param  usX2 £ºThe X coordinate of the other endpoint of the line segment in a specific scanning direction
 * @param  usY2 £ºThe Y coordinate of the other endpoint of the line segment in a specific scanning direction
 * @note   The LCD_SetBackColor, LCD_SetTextColor, and LCD_SetColors functions can be used to set colors
 * @retval None
 */
void ILI9806G_DrawLine ( uint16_t usX1, uint16_t usY1, uint16_t usX2, uint16_t usY2 )
{
    uint16_t us;
    uint16_t usX_Current, usY_Current;

    int32_t lError_X = 0, lError_Y = 0, lDelta_X, lDelta_Y, lDistance;
    int32_t lIncrease_X, lIncrease_Y;

    /* Calculate coordinate increment */
    lDelta_X = usX2 - usX1;
    lDelta_Y = usY2 - usY1;

    usX_Current = usX1;
    usY_Current = usY1;

    /* Set single step direction */
    if ( lDelta_X > 0 )
        lIncrease_X = 1;

    /* vertical line */
    else if ( lDelta_X == 0 )
        lIncrease_X = 0;

    else
    {
        lIncrease_X = -1;
        lDelta_X = - lDelta_X;
    }


    if ( lDelta_Y > 0 )
        lIncrease_Y = 1;

    /* horizontal line */
    else if ( lDelta_Y == 0 )
        lIncrease_Y = 0;

    else
    {
        lIncrease_Y = -1;
        lDelta_Y = - lDelta_Y;
    }

    /* Select the basic incremental coordinate axis */
    if (  lDelta_X > lDelta_Y )
        lDistance = lDelta_X;

    else
        lDistance = lDelta_Y;

    /* Draw line output */
    for ( us = 0; us <= lDistance + 1; us ++ )
    {
        /* Draw point */
        ILI9806G_SetPointPixel ( usX_Current, usY_Current );

        lError_X += lDelta_X ;
        lError_Y += lDelta_Y ;

        if ( lError_X > lDistance )
        {
            lError_X -= lDistance;
            usX_Current += lIncrease_X;
        }

        if ( lError_Y > lDistance )
        {
            lError_Y -= lDistance;
            usY_Current += lIncrease_Y;
        }
    }
}

/**
 * @brief  Draw a rectangle on the ILI9806G monitor
 * @param  usX_Start £ºThe starting point X coordinate of the rectangle in a specific scanning direction
 * @param  usY_Start £ºThe Y coordinate of the starting point of the rectangle in a specific scanning direction
 * @param  usWidth£ºWidth of rectangle (in pixels)
 * @param  usHeight£ºThe height of the rectangle (in pixels)
 * @param  ucFilled £ºChoose whether to fill the rectangle or not
  *     @arg 0 :hollow rectangle
  *     @arg 1 :filled rectangle
 * @note   The LCD_SetBackColor, LCD_SetTextColor, and LCD_SetColors functions can be used to set colors
 * @retval None
 */
void ILI9806G_DrawRectangle ( uint16_t usX_Start, uint16_t usY_Start, uint16_t usWidth, uint16_t usHeight, uint8_t ucFilled )
{
    if ( ucFilled )
    {
        ILI9806G_OpenWindow ( usX_Start, usY_Start, usWidth, usHeight );
        ILI9806G_FillColor ( usWidth * usHeight, CurrentTextColor);
    }
    else
    {
        ILI9806G_DrawLine ( usX_Start, usY_Start, usX_Start + usWidth - 1, usY_Start );
        ILI9806G_DrawLine ( usX_Start, usY_Start + usHeight - 1, usX_Start + usWidth - 1, usY_Start + usHeight - 1 );
        ILI9806G_DrawLine ( usX_Start, usY_Start, usX_Start, usY_Start + usHeight - 1 );
        ILI9806G_DrawLine ( usX_Start + usWidth - 1, usY_Start, usX_Start + usWidth - 1, usY_Start + usHeight - 1 );
    }

}

/**
 * @brief  Using Bresenham algorithm to draw circles on ILI9806G monitor
 * @param  usX_Center £ºThe X coordinate of the center of the circle in a specific scanning direction
 * @param  usY_Center £ºThe Y coordinate of the center of the circle in a specific scanning direction
 * @param  usRadius£ºThe radius of a circle (in pixels)
 * @param  ucFilled £ºChoose whether to fill the circle or not
 *     @arg 0 :Hollow Circle
 *     @arg 1 :solid circle
 * @note   The LCD_SetBackColor, LCD_SetTextColor, and LCD_SetColors functions can be used to set colors
 * @retval None
 */
void ILI9806G_DrawCircle ( uint16_t usX_Center, uint16_t usY_Center, uint16_t usRadius, uint8_t ucFilled )
{
    int16_t sCurrentX, sCurrentY;
    int16_t sError;

    sCurrentX = 0;
    sCurrentY = usRadius;

    /* Identify the marker for determining the position of the next point */
    sError = 3 - ( usRadius << 1 );

    while ( sCurrentX <= sCurrentY )
    {
        int16_t sCountY;


        if ( ucFilled )
            for ( sCountY = sCurrentX; sCountY <= sCurrentY; sCountY ++ )
            {
                ILI9806G_SetPointPixel ( usX_Center + sCurrentX, usY_Center + sCountY );           //1
                ILI9806G_SetPointPixel ( usX_Center - sCurrentX, usY_Center + sCountY );           //2
                ILI9806G_SetPointPixel ( usX_Center - sCountY,   usY_Center + sCurrentX );         //3
                ILI9806G_SetPointPixel ( usX_Center - sCountY,   usY_Center - sCurrentX );         //4
                ILI9806G_SetPointPixel ( usX_Center - sCurrentX, usY_Center - sCountY );           //5
                ILI9806G_SetPointPixel ( usX_Center + sCurrentX, usY_Center - sCountY );           //6
                ILI9806G_SetPointPixel ( usX_Center + sCountY,   usY_Center - sCurrentX );         //7
                ILI9806G_SetPointPixel ( usX_Center + sCountY,   usY_Center + sCurrentX );         //0
            }

        else
        {
            ILI9806G_SetPointPixel ( usX_Center + sCurrentX, usY_Center + sCurrentY );             //1
            ILI9806G_SetPointPixel ( usX_Center - sCurrentX, usY_Center + sCurrentY );             //2
            ILI9806G_SetPointPixel ( usX_Center - sCurrentY, usY_Center + sCurrentX );             //3
            ILI9806G_SetPointPixel ( usX_Center - sCurrentY, usY_Center - sCurrentX );             //4
            ILI9806G_SetPointPixel ( usX_Center - sCurrentX, usY_Center - sCurrentY );             //5
            ILI9806G_SetPointPixel ( usX_Center + sCurrentX, usY_Center - sCurrentY );             //6
            ILI9806G_SetPointPixel ( usX_Center + sCurrentY, usY_Center - sCurrentX );             //7
            ILI9806G_SetPointPixel ( usX_Center + sCurrentY, usY_Center + sCurrentX );             //0
        }

        sCurrentX ++;

        if ( sError < 0 )
            sError += 4 * sCurrentX + 6;

        else
        {
            sError += 10 + 4 * ( sCurrentX - sCurrentY );
            sCurrentY --;
        }
    }
}

/**
 * @brief  Display an English character on the ILI9806G monitor
 * @param  usX £ºThe starting X coordinate of a character in a specific scanning direction
 * @param  usY £ºThe starting Y coordinate of the point in a specific scanning direction
 * @param  cChar £ºEnglish characters to be displayed
 * @note   The LCD_SetBackColor, LCD_SetTextColor, and LCD_SetColors functions can be used to set colors
 * @retval None
 */
void ILI9806G_DispChar_EN ( uint16_t usX, uint16_t usY, const char cChar )
{
    uint8_t  byteCount, bitCount, fontLength;
    uint16_t ucRelativePositon;
    uint8_t *Pfont;

    /* Offset of ASCII code table
       (font table does not include the first 32 non graphic symbols of ASCII table) */
    ucRelativePositon = cChar - ' ';

    /* The number of bytes per font */
    fontLength = (LCD_Currentfonts->Width * LCD_Currentfonts->Height) / 8;

    /* Initial address of font */
    Pfont = (uint8_t *)&LCD_Currentfonts->table[ucRelativePositon * fontLength];

    /* Set display window */
    ILI9806G_OpenWindow ( usX, usY, LCD_Currentfonts->Width, LCD_Currentfonts->Height);

    ILI9806G_Write_Cmd ( CMD_SetPixel );

    /* Read font data by byte */
    /* Due to the direct setting of the display window earlier,
        the displayed data will automatically wrap */
    for ( byteCount = 0; byteCount < fontLength; byteCount++ )
    {
        /* Process the colors to be displayed one by one */
        for ( bitCount = 0; bitCount < 8; bitCount++ )
        {
            if ( Pfont[byteCount] & (0x80 >> bitCount) )
                ILI9806G_Write_Data ( CurrentTextColor );
            else
                ILI9806G_Write_Data ( CurrentBackColor );
        }
    }
}

/**
 * @brief  Display English strings on ILI9806G monitor
 * @param  line £ºThe starting Y coordinate of a string in a specific scanning direction
 * @param  pStr £ºThe first address of the English string to be displayed
 * @note   The LCD_SetBackColor, LCD_SetTextColor, and LCD_SetColors functions can be used to set colors
 * @retval None
 */
void ILI9806G_DispStringLine_EN (  uint16_t line,  char * pStr )
{
    uint16_t usX = 0;

    while ( * pStr != '\0' )
    {
        if ( ( usX - ILI9806G_DispWindow_X_Star + LCD_Currentfonts->Width ) > LCD_X_LENGTH )
        {
            usX = ILI9806G_DispWindow_X_Star;
            line += LCD_Currentfonts->Height;
        }

        if ( ( line - ILI9806G_DispWindow_Y_Star + LCD_Currentfonts->Height ) > LCD_Y_LENGTH )
        {
            usX = ILI9806G_DispWindow_X_Star;
            line = ILI9806G_DispWindow_Y_Star;
        }

        ILI9806G_DispChar_EN ( usX, line, * pStr);

        pStr ++;

        usX += LCD_Currentfonts->Width;

    }

}


/**
 * @brief  Display English strings on ILI9806G monitor
 * @param  usX £ºThe starting X coordinate of a character in a specific scanning direction
 * @param  usY £ºThe starting Y coordinate of a character in a specific scanning direction
 * @param  pStr £ºThe first address of the English string to be displayed
 * @note   The LCD_SetBackColor, LCD_SetTextColor, and LCD_SetColors functions can be used to set colors
 * @retval None
 */
void ILI9806G_DispString_EN (   uint16_t usX, uint16_t usY,  char * pStr )
{
    while ( * pStr != '\0' )
    {
        if ( ( usX - ILI9806G_DispWindow_X_Star + LCD_Currentfonts->Width ) > LCD_X_LENGTH )
        {
            usX = ILI9806G_DispWindow_X_Star;
            usY += LCD_Currentfonts->Height;
        }

        if ( ( usY - ILI9806G_DispWindow_Y_Star + LCD_Currentfonts->Height ) > LCD_Y_LENGTH )
        {
            usX = ILI9806G_DispWindow_X_Star;
            usY = ILI9806G_DispWindow_Y_Star;
        }

        ILI9806G_DispChar_EN ( usX, usY, * pStr);

        pStr ++;

        usX += LCD_Currentfonts->Width;

    }
}

/**
 * @brief  Display English strings (along the Y-axis) on the ILI9806G monitor
 * @param  usX £ºThe starting X coordinate of a character in a specific scanning direction
 * @param  usY £ºThe starting Y coordinate of a character in a specific scanning direction
 * @param  pStr £ºThe first address of the English string to be displayed
 * @note   The LCD_SetBackColor, LCD_SetTextColor, and LCD_SetColors functions can be used to set colors
 * @retval None
 */
void ILI9806G_DispString_EN_YDir (   uint16_t usX, uint16_t usY,  char * pStr )
{
    while ( * pStr != '\0' )
    {
        if ( ( usY - ILI9806G_DispWindow_Y_Star + LCD_Currentfonts->Height ) > LCD_Y_LENGTH  )
        {
            usY = ILI9806G_DispWindow_Y_Star;
            usX += LCD_Currentfonts->Width;
        }

        if ( ( usX - ILI9806G_DispWindow_X_Star + LCD_Currentfonts->Width ) >  LCD_X_LENGTH)
        {
            usX = ILI9806G_DispWindow_X_Star;
            usY = ILI9806G_DispWindow_Y_Star;
        }

        ILI9806G_DispChar_EN ( usX, usY, * pStr);

        pStr ++;

        usY += LCD_Currentfonts->Height;
    }
}



/**
 * @brief  Display a Chinese character on the ILI9806G monitor
 * @param  usX £ºThe starting X coordinate of a character in a specific scanning direction
 * @param  usY £ºThe starting Y coordinate of a character in a specific scanning direction
 * @param  usChar £ºChinese characters to be displayed (GB code)
 * @note   The LCD_SetBackColor, LCD_SetTextColor, and LCD_SetColors functions can be used to set colors
 * @retval None
 */
void ILI9806G_DispChar_CH ( uint16_t usX, uint16_t usY, uint16_t usChar )
{
    uint8_t rowCount, bitCount;
    uint32_t usTemp;

    /* Set display window */
    ILI9806G_OpenWindow ( usX, usY, WIDTH_CH_CHAR, HEIGHT_CH_CHAR );

    ILI9806G_Write_Cmd ( CMD_SetPixel );

    /* Retrieve font data */
    GetGBKCode ( ucBuffer, usChar );

    for ( rowCount = 0; rowCount < HEIGHT_CH_CHAR; rowCount++ )
    {
        /* Extract four bytes of data, which on the LCD is one line of Chinese characters */
        usTemp = ucBuffer [ rowCount * 4 ];
        usTemp = ( usTemp << 8 );
        usTemp |= ucBuffer [ rowCount * 4 + 1 ];
        usTemp = ( usTemp << 8 );
        usTemp |= ucBuffer [ rowCount * 4 + 2 ];
        usTemp = ( usTemp << 8 );
        usTemp |= ucBuffer [ rowCount * 4 + 3 ];

        for ( bitCount = 0; bitCount < WIDTH_CH_CHAR; bitCount ++ )
        {
            /* MSB first */
            if ( usTemp & ( 0x80000000 >> bitCount ) )
                ILI9806G_Write_Data ( CurrentTextColor );
            else
                ILI9806G_Write_Data ( CurrentBackColor );
        }
    }
}

/**
 * @brief  Display Chinese strings on ILI9806G monitor
 * @param  line £ºThe starting Y coordinate of a string in a specific scanning direction
 * @param  pStr £ºThe first address of the English string to be displayed
 * @note   The LCD_SetBackColor, LCD_SetTextColor, and LCD_SetColors functions can be used to set colors
 * @retval None
 */
void ILI9806G_DispString_CH (   uint16_t usX, uint16_t usY, char * pStr )
{
    uint16_t usCh;

    while ( * pStr != '\0' )
    {
        if ( ( usX - ILI9806G_DispWindow_X_Star + WIDTH_CH_CHAR ) > LCD_X_LENGTH )
        {
            usX = ILI9806G_DispWindow_X_Star;
            usY += HEIGHT_CH_CHAR;
        }

        if ( ( usY - ILI9806G_DispWindow_Y_Star + HEIGHT_CH_CHAR ) > LCD_Y_LENGTH )
        {
            usX = ILI9806G_DispWindow_X_Star;
            usY = ILI9806G_DispWindow_Y_Star;
        }

        usCh = * ( uint16_t * ) pStr;
        usCh = ( usCh << 8 ) + ( usCh >> 8 );

        ILI9806G_DispChar_CH ( usX, usY, usCh );

        usX += WIDTH_CH_CHAR;

        /* Two bytes per Chinese character */
        pStr += 2;

    }
}

/**
 * @brief  Display Chinese and English strings on ILI9806G monitor
 * @param  line £ºThe starting Y coordinate of a string in a specific scanning direction
 * @param  pStr £ºThe first address of the string to be displayed
 * @note   The LCD_SetBackColor, LCD_SetTextColor, and LCD_SetColors functions can be used to set colors
 * @retval None
 */
void ILI9806G_DispStringLine_EN_CH (  uint16_t line, char * pStr )
{
    uint16_t usCh;
    uint16_t usX = 0;

    while ( * pStr != '\0' )
    {
        /* English characters */
        if ( * pStr <= 126 )
        {
            if ( ( usX - ILI9806G_DispWindow_X_Star + LCD_Currentfonts->Width ) > LCD_X_LENGTH )
            {
                usX = ILI9806G_DispWindow_X_Star;
                line += LCD_Currentfonts->Height;
            }

            if ( ( line - ILI9806G_DispWindow_Y_Star + LCD_Currentfonts->Height ) > LCD_Y_LENGTH )
            {
                usX = ILI9806G_DispWindow_X_Star;
                line = ILI9806G_DispWindow_Y_Star;
            }

            ILI9806G_DispChar_EN ( usX, line, * pStr );

            usX +=  LCD_Currentfonts->Width;

            pStr ++;

        }
        /* Chinese characters */
        else
        {
            if ( ( usX - ILI9806G_DispWindow_X_Star + WIDTH_CH_CHAR ) > LCD_X_LENGTH )
            {
                usX = ILI9806G_DispWindow_X_Star;
                line += HEIGHT_CH_CHAR;
            }

            if ( ( line - ILI9806G_DispWindow_Y_Star + HEIGHT_CH_CHAR ) > LCD_Y_LENGTH )
            {
                usX = ILI9806G_DispWindow_X_Star;
                line = ILI9806G_DispWindow_Y_Star;
            }

            usCh = * ( uint16_t * ) pStr;

            usCh = ( usCh << 8 ) + ( usCh >> 8 );

            ILI9806G_DispChar_CH ( usX, line, usCh );

            usX += WIDTH_CH_CHAR;

            /* Two bytes per Chinese character */
            pStr += 2;
        }
    }
}

/**
 * @brief  Display Chinese and English strings on ILI9806G monitor
 * @param  usX £ºThe starting X coordinate of a character in a specific scanning direction
 * @param  usY £ºThe starting Y coordinate of a character in a specific scanning direction
 * @param  pStr £ºThe first address of the string to be displayed
 * @note   The LCD_SetBackColor, LCD_SetTextColor, and LCD_SetColors functions can be used to set colors
 * @retval None
 */
void ILI9806G_DispString_EN_CH (    uint16_t usX, uint16_t usY, char * pStr )
{
    uint16_t usCh;

    while ( * pStr != '\0' )
    {
        /* English characters */
        if ( * pStr <= 126 )
        {
            if ( ( usX - ILI9806G_DispWindow_X_Star + LCD_Currentfonts->Width ) > LCD_X_LENGTH )
            {
                usX = ILI9806G_DispWindow_X_Star;
                usY += LCD_Currentfonts->Height;
            }

            if ( ( usY - ILI9806G_DispWindow_Y_Star + LCD_Currentfonts->Height ) > LCD_Y_LENGTH )
            {
                usX = ILI9806G_DispWindow_X_Star;
                usY = ILI9806G_DispWindow_Y_Star;
            }

            ILI9806G_DispChar_EN ( usX, usY, * pStr );

            usX +=  LCD_Currentfonts->Width;

            pStr ++;

        }
        /* Chinese characters */
        else
        {
            if ( ( usX - ILI9806G_DispWindow_X_Star + WIDTH_CH_CHAR ) > LCD_X_LENGTH )
            {
                usX = ILI9806G_DispWindow_X_Star;
                usY += HEIGHT_CH_CHAR;
            }

            if ( ( usY - ILI9806G_DispWindow_Y_Star + HEIGHT_CH_CHAR ) > LCD_Y_LENGTH )
            {
                usX = ILI9806G_DispWindow_X_Star;
                usY = ILI9806G_DispWindow_Y_Star;
            }

            usCh = * ( uint16_t * ) pStr;

            usCh = ( usCh << 8 ) + ( usCh >> 8 );

            ILI9806G_DispChar_CH ( usX, usY, usCh );

            usX += WIDTH_CH_CHAR;

            /* Two bytes per Chinese character */
            pStr += 2;

        }

    }
}

/**
 * @brief  Display Chinese and English strings (along the Y-axis) on the ILI9806G monitor
 * @param  usX £ºThe starting X coordinate of a character in a specific scanning direction
 * @param  usY £ºThe starting Y coordinate of a character in a specific scanning direction
 * @param  pStr £ºThe first address of the Chinese and English strings to be displayed
 * @note   The LCD_SetBackColor, LCD_SetTextColor, and LCD_SetColors functions can be used to set colors
 * @retval None
 */
void ILI9806G_DispString_EN_CH_YDir (  uint16_t usX, uint16_t usY, char * pStr )
{
    uint16_t usCh;

    while ( * pStr != '\0' )
    {
        /* Use the width and height of Chinese characters uniformly to calculate line breaks */
        if ( ( usY - ILI9806G_DispWindow_Y_Star + HEIGHT_CH_CHAR ) > LCD_Y_LENGTH  )
        {
            usY = ILI9806G_DispWindow_Y_Star;
            usX += WIDTH_CH_CHAR;
        }

        if ( ( usX - ILI9806G_DispWindow_X_Star + WIDTH_CH_CHAR ) >  LCD_X_LENGTH)
        {
            usX = ILI9806G_DispWindow_X_Star;
            usY = ILI9806G_DispWindow_Y_Star;
        }

        /* Display */
        if ( * pStr <= 126 )
        {
            ILI9806G_DispChar_EN ( usX, usY, * pStr);

            pStr ++;

            usY += HEIGHT_CH_CHAR;
        }
        else
        {
            usCh = * ( uint16_t * ) pStr;

            usCh = ( usCh << 8 ) + ( usCh >> 8 );

            ILI9806G_DispChar_CH ( usX, usY, usCh );

            usY += HEIGHT_CH_CHAR;

            /* Two bytes per Chinese character */
            pStr += 2;

        }

    }
}

/**
  * @brief  Scaling the font, the scaled font is represented by 1 pixel and 8 data bits
  *         0x01 represents handwriting, 0x00 represents blank space
  * @param  in_width £ºOriginal character width
  * @param  in_heig £ºOriginal character height
  * @param  out_width £ºScaled character width
  * @param  out_heig£ºHeight of scaled characters
  * @param  in_ptr £ºFont library input pointer attention£º1pixel 1bit
  * @param  out_ptr £ºscaled character output pointer attention: 1pixel 8bit
  * @param  en_cn £º0 English£¬1 Chinese
  * @retval None
  */
void ILI9806G_zoomChar(uint16_t in_width,
                       uint16_t in_heig,
                       uint16_t out_width,
                       uint16_t out_heig,
                       uint8_t *in_ptr,
                       uint8_t *out_ptr,
                       uint8_t en_cn)
{
    uint8_t *pts, *ots;

    /* Based on the size of the source and target fonts,
        set the scaling factor for the operation. Shifting
        to the left by 16 is to convert floating-point
        operations into fixed-point operations */
    unsigned int xrIntFloat_16 = (in_width << 16) / out_width + 1;
    unsigned int yrIntFloat_16 = (in_heig << 16) / out_heig + 1;

    unsigned int srcy_16 = 0;
    unsigned int y, x;
    uint8_t *pSrcLine;

    uint16_t byteCount, bitCount;

    /* Check if the parameters are valid */
    if (in_width > 48) return;

    /* Font library cannot exceed 48 pixels */
    if (in_width * in_heig == 0) return;

    /* Limit input to maximum 48*48 */
    if (in_width * in_heig > 48 * 48 ) return;

    if (out_width * out_heig == 0) return;

    /* Limit maximum zoom 128*128 */
    if (out_width * out_heig >= ZOOMMAXBUFF ) return;

    pts = (uint8_t*)&zoomTempBuff;

    /* For the convenience of computation, the data in the font
     library is mapped from 1 pixel/1-bit to 1 pixel/8-bit */

    /* 0x01 represents handwriting, 0x00 represents blank space */
    if (en_cn == 0x00)
    {
        for (byteCount = 0; byteCount < in_heig * in_width / 8; byteCount++)
        {
            for (bitCount = 0; bitCount < 8; bitCount++)
            {
                /* Map source font data from bits to bytes
                   If bitX is 1 in inptr, then the entire byte value in pts is 1
                   If bitX is 0 in inptr, then the entire byte value in pts is 0 */
                *pts++ = (in_ptr[byteCount] & (0x80 >> bitCount)) ? 1 : 0;
            }
        }
    }

    /* English */
    else
    {
        for (byteCount = 0; byteCount < in_heig * in_width / 8; byteCount++)
        {
            for (bitCount = 0; bitCount < 8; bitCount++)
            {
                /* Map source font data from bits to bytes
                   If bitX is 1 in inptr, then the entire byte value in pts is 1
                   If bitX is 0 in inptr, then the entire byte value in pts is 0 */
                *pts++ = (in_ptr[byteCount] & (0x80 >> bitCount)) ? 1 : 0;
            }
        }
    }

    /* zoom process */
    /* Mapped source data pointer */
    pts = (uint8_t*)&zoomTempBuff;

    /* Pointer to output data */
    ots = (uint8_t*)&zoomBuff;

    /* Row traversal */
    for (y = 0; y < out_heig; y++)
    {
        unsigned int srcx_16 = 0;
        pSrcLine = pts + in_width * (srcy_16 >> 16);

        /* Traverse intra row pixels */
        for (x = 0; x < out_width; x++)
        {
            /* Copy the source font data to the target pointer */
            ots[x] = pSrcLine[srcx_16 >> 16];

            /* Offset source pixels proportionally */
            srcx_16 += xrIntFloat_16;
        }

        /* Offset source pixels proportionally */
        srcy_16 += yrIntFloat_16;
        ots += out_width;
    }

    /*£¡£¡£¡ The scaled font data is directly stored in the global pointer ZoomBuff */
    /* Out_ptr was not transmitted correctly,
        and later calls were directly changed to global variable pointers! */
    out_ptr = (uint8_t*)&zoomBuff;

    out_ptr++;
}


/**
  * @brief  Display characters using scaled font
  * @param  Xpos £ºCharacter display position x
  * @param  Ypos £ºCharacter display position y
  * @param  Font_width £ºcharacter width
  * @param  Font_Heig£ºCharacter height
  * @param  c £ºTypography data to be displayed
  * @param  DrawModel £ºShould it be displayed in reverse color
  * @retval None
  */
void ILI9806G_DrawChar_Ex(uint16_t usX,
                          uint16_t usY,
                          uint16_t Font_width,
                          uint16_t Font_Height,
                          uint8_t *c,
                          uint16_t DrawModel)
{
    uint32_t index = 0, counter = 0;

    /* Set display window */
    ILI9806G_OpenWindow ( usX, usY, Font_width, Font_Height);

    ILI9806G_Write_Cmd ( CMD_SetPixel );

    /* Read font data by byte */
    /* Due to the direct setting of the display window earlier,
       the displayed data will automatically wrap */
    for ( index = 0; index < Font_Height; index++ )
    {
        //Process the colors to be displayed one by one
        for ( counter = 0; counter < Font_width; counter++ )
        {
            /* The scaled font data represents one pixel bit in one byte
               A byte value of 1 indicates that the pixel is handwritten
               A byte value of 0 indicates that the pixel is the background */
            if ( *c++ == DrawModel )
                ILI9806G_Write_Data ( CurrentBackColor );
            else
                ILI9806G_Write_Data ( CurrentTextColor );
        }
    }
}

/**
  * @brief  uses scaled font to display strings
  * @param  xpos: Character display position x
  * @param  ypos: Character display position y
  * @param  Fontw_width: character width, based on which English
  *         characters are divided by 2. Note that it is an even number
  * @param  Font_Height: Character height, note even numbers
  * @param  ptr: The string to be displayed
  * @param  DrawModel: Should it be displayed in reverse color
  * @retval None
  */
void ILI9806G_DisplayStringEx(uint16_t x,
                              uint16_t y,
                              uint16_t Font_width,
                              uint16_t Font_Height,
                              uint8_t *ptr,
                              uint16_t DrawModel)



{
    /* The default is Fontw_width, and the English width is half of the Chinese width */
    uint16_t Charwidth = Font_width;
    uint8_t *psr;

    /* English */
    uint8_t Ascii;

    /* Chinese */
    uint16_t usCh;

    while ( *ptr != '\0')
    {
        /* Processing line breaks */
        if ( ( x - ILI9806G_DispWindow_X_Star + Charwidth ) > LCD_X_LENGTH )
        {
            x = ILI9806G_DispWindow_X_Star;
            y += Font_Height;
        }

        if ( ( y - ILI9806G_DispWindow_Y_Star + Font_Height ) > LCD_Y_LENGTH )
        {
            x = ILI9806G_DispWindow_X_Star;
            y = ILI9806G_DispWindow_Y_Star;
        }

        /* If it is Chinese */
        if (*ptr > 0x80)
        {
            Charwidth = Font_width;
            usCh = * ( uint16_t * ) ptr;
            usCh = ( usCh << 8 ) + ( usCh >> 8 );

            /* Retrieve font data */
            GetGBKCode ( ucBuffer, usCh );

            /* Scaling font data, with a source font size of 32 * 32 */
            ILI9806G_zoomChar(WIDTH_CH_CHAR, HEIGHT_CH_CHAR, Charwidth, Font_Height, (uint8_t *)&ucBuffer, psr, 1);

            /* Display a single character */
            ILI9806G_DrawChar_Ex(x, y, Charwidth, Font_Height, (uint8_t*)&zoomBuff, DrawModel);
            x += Charwidth;
            ptr += 2;
        }
        else
        {
            Charwidth = Font_width / 2;
            Ascii = *ptr - 32;

            /* Use 16 * 32 font to scale font data */
            ILI9806G_zoomChar(16, 32, Charwidth, Font_Height, (uint8_t *)&Font16x32.table[Ascii * Font16x32.Height * Font16x32.Width / 8], psr, 0);

            /* Display a single character */
            ILI9806G_DrawChar_Ex(x, y, Charwidth, Font_Height, (uint8_t*)&zoomBuff, DrawModel);
            x += Charwidth;
            ptr++;
        }
    }
}


/**
  * @brief  Display string using scaled font (along the Y-axis direction)
  * @param  Xpos £ºCharacter display position x
  * @param  Ypos £ºCharacter display position y
  * @param  Font_width £ºCharacter width, based on which English characters are divided by 2. Note that it is an even number
  * @param  Font_Heig£º
  * @param  ptr £ºThe string to be displayed
  * @param  DrawModel £ºIs it displayed in reverse color
  * @retval None
  */
void ILI9806G_DisplayStringEx_YDir(uint16_t x,
                                   uint16_t y,
                                   uint16_t Font_width,
                                   uint16_t Font_Height,
                                   uint8_t *ptr,
                                   uint16_t DrawModel)
{
    /* The default is Fontw_width, and the English width is half of the Chinese width */
    uint16_t Charwidth = Font_width;
    uint8_t *psr;
    uint8_t Ascii;
    uint16_t usCh;
    uint8_t ucBuffer [ WIDTH_CH_CHAR * HEIGHT_CH_CHAR / 8 ];

    while ( *ptr != '\0')
    {
        /* Use the width and height of Chinese
            characters uniformly to calculate line breaks */
        if ( ( y - ILI9806G_DispWindow_X_Star + Font_width ) > LCD_X_LENGTH )
        {
            y = ILI9806G_DispWindow_X_Star;
            x += Font_width;
        }

        if ( ( x - ILI9806G_DispWindow_Y_Star + Font_Height ) > LCD_Y_LENGTH )
        {
            y = ILI9806G_DispWindow_X_Star;
            x = ILI9806G_DispWindow_Y_Star;
        }

        if (*ptr > 0x80)
        {
            Charwidth = Font_width;
            usCh = * ( uint16_t * ) ptr;
            usCh = ( usCh << 8 ) + ( usCh >> 8 );

            /* Retrieve font data */
            GetGBKCode ( ucBuffer, usCh );

            /* Scaling font data, with a source font size of 16 * 16 */
            ILI9806G_zoomChar(WIDTH_CH_CHAR, HEIGHT_CH_CHAR, Charwidth, Font_Height, (uint8_t *)&ucBuffer, psr, 1);

            /* Display a single character */
            ILI9806G_DrawChar_Ex(x, y, Charwidth, Font_Height, (uint8_t*)&zoomBuff, DrawModel);
            y += Font_Height;
            ptr += 2;
        }
        else
        {
            Charwidth = Font_width / 2;
            Ascii = *ptr - 32;

            /* Use 16 * 24 font to scale font data */
            ILI9806G_zoomChar(16, 24, Charwidth, Font_Height, (uint8_t *)&Font16x32.table[Ascii * Font16x32.Height * Font16x32.Width / 8], psr, 0);

            /* Display a single character */
            ILI9806G_DrawChar_Ex(x, y, Charwidth, Font_Height, (uint8_t*)&zoomBuff, DrawModel);
            y += Font_Height;
            ptr++;
        }
    }
}

/**
  * @brief  Set English font type
  * @param  fonts: Specify the font to be selected
  *            @arg £ºFont24x32;
  *            @arg £ºFont16x24;
  *            @arg £ºFont8x16;
  * @retval None
  */
void LCD_SetFont(sFONT *fonts)
{
    LCD_Currentfonts = fonts;
}

/**
  * @brief  Get the current font type
  * @param  None.
  * @retval Return the current font type
  */
sFONT *LCD_GetFont(void)
{
    return LCD_Currentfonts;
}


/**
  * @brief  Set the foreground (font) and background colors of the LCD, RGB565
  * @param  TextColor: Specify foreground (font) color
  * @param  BackColor: Specify background color
  * @retval None
  */
void LCD_SetColors(uint16_t TextColor, uint16_t BackColor)
{
    CurrentTextColor = TextColor;
    CurrentBackColor = BackColor;
}

/**
  * @brief  Obtain the foreground (font) and background color of the LCD, RGB565
  * @param  TextColor: Pointer variable used to store foreground (font) color
  * @param  BackColor: Pointer variable used to store background color
  * @retval None
  */
void LCD_GetColors(uint16_t *TextColor, uint16_t *BackColor)
{
    *TextColor = CurrentTextColor;
    *BackColor = CurrentBackColor;
}

/**
  * @brief  Set the foreground (font) color of LCD, RGB565
  * @param  Color: Specify foreground (font) color
  * @retval None
  */
void LCD_SetTextColor(uint16_t Color)
{
    CurrentTextColor = Color;
}

/**
  * @brief  Set the background color of the LCD, RGB565
  * @param  Color: Specify background color
  * @retval None
  */
void LCD_SetBackColor(uint16_t Color)
{
    CurrentBackColor = Color;
}

/**
  * @brief  Clear a line of text
  * @param  Line: Specify the rows to be deleted
  * @retval None
  */
void ILI9806G_ClearLine(uint16_t Line)
{
    ILI9806G_Clear(0, Line, LCD_X_LENGTH, ((sFONT *)LCD_GetFont())->Height);

}

/**
  * @}
  */

/**
  * @}
  */

/**
  * @}
  */


