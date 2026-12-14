/*******************************************************************************
* @copyright: Shenzhen Hangshun Chip Technology R&D Co., Ltd
* @filename:  lcd_log.c
* @brief:     This file provides all the LCD Log firmware functions.
*             The LCD Log module allows to automatically set a header and footer
*             on any application using the LCD display and allows to dump user,
*             debug and error messages by using the following macros: LCD_ErrLog(),
*             LCD_UsrLog() and LCD_DbgLog().
*             It supports also the scroll feature by embedding an internal software
*             cache for display. This feature allows to dump message sequentially
*             on the display even if the number of displayed lines is bigger than
*             the total number of line allowed by the display.
* @author:    AE Team
* @version:   V1.0.0/2024-07-10
*             1.Initial version
* @log:
*******************************************************************************/


/* Includes ------------------------------------------------------------------*/
#include  "lcd_log.h"

/** @defgroup HK32_EVAL
* @{
*/

/** @defgroup HK3240x_EVAL
  * @{
  */

/** @defgroup LCD_LOG LCD_LOG
* @brief LCD Log LCD_Application module
* @{
*/

/* Private typedef -----------------------------------------------------------*/
/* Exported typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
/* Private macro -------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/

/** @defgroup LCD_LOG_Private_Variables
* @{
*/

LCD_LOG_line LCD_CacheBuffer [LCD_CACHE_DEPTH];
uint16_t LCD_LineColor;
uint16_t LCD_CacheBuffer_xptr;
uint16_t LCD_CacheBuffer_yptr_top;
uint16_t LCD_CacheBuffer_yptr_bottom;

uint16_t LCD_CacheBuffer_yptr_top_bak;
uint16_t LCD_CacheBuffer_yptr_bottom_bak;

FunctionalState LCD_CacheBuffer_yptr_invert;
FunctionalState LCD_ScrollActive;
FunctionalState LCD_Lock;
FunctionalState LCD_Scrolled;
uint16_t LCD_ScrollBackStep;

/**
* @}
*/

/* Private function prototypes -----------------------------------------------*/
/** @defgroup LCD_LOG_Private_FunctionPrototypes
* @{
*/
static void LCD_LOG_UpdateDisplay (void);
/**
* @}
*/

/* Private functions ---------------------------------------------------------*/
/** @defgroup LCD_LOG_Private_Functions
* @{
*/


/**
  * @brief  Init the LCD Log module
  * @param  None
  * @retval None
  */

void LCD_LOG_Init ( void)
{
    /* Deinit LCD cache */
    LCD_LOG_DeInit();

    /* Clear screen, Display black */
    ILI9806G_Clear(0, 0, LCD_X_LENGTH, LCD_Y_LENGTH);
}

/**
  * @brief  DeInitializes the LCD Log module.
  * @param  None
  * @retval None
  */
void LCD_LOG_DeInit(void)
{
    LCD_LineColor = LCD_LOG_DEFAULT_COLOR;
    LCD_CacheBuffer_xptr = 0;
    LCD_CacheBuffer_yptr_top = 0;
    LCD_CacheBuffer_yptr_bottom = 0;

    LCD_CacheBuffer_yptr_top_bak = 0;
    LCD_CacheBuffer_yptr_bottom_bak = 0;

    LCD_CacheBuffer_yptr_invert = ENABLE;
    LCD_ScrollActive = DISABLE;
    LCD_Lock = DISABLE;
    LCD_Scrolled = DISABLE;
    LCD_ScrollBackStep = 0;
}

/**
  * @brief  Display the application header (title) on the LCD screen
  * @param  Title :  pointer to the string to be displayed
  * @retval None
  */
void LCD_LOG_SetHeader (uint8_t *Title)
{
    sFONT *cFont;
    uint32_t size = 0, idx;
    uint8_t  *ptr = Title;

    uint8_t  tmp[(LCD_PIXEL_WIDTH / 8) + 1];

    /* center the header */
    while (*ptr++) 
    {
        size ++ ;
    }

    /* truncate extra text */
    if (size > (LCD_PIXEL_WIDTH / 8))
    {
        size = (LCD_PIXEL_WIDTH / 8);
    }

    for (idx = 0 ; idx < (LCD_PIXEL_WIDTH / 8) + 1 ; idx ++)
    {
        tmp[idx] = ' ';
    }

    for (idx = 0 ; idx < size ; idx ++)
    {
        tmp[idx + (((LCD_PIXEL_WIDTH / 8) + 1) - size) / 2] = Title[idx];
    }

    /* Clear screen, Display black */
    ILI9806G_Clear(0, 0, LCD_X_LENGTH, LCD_Y_LENGTH);

    /* Set the LCD Font */
    LCD_SetFont (&Font8x16);

    cFont = LCD_GetFont();
    /* Set the LCD Text Color */
    LCD_SetTextColor(WHITE);
    LCD_SetBackColor(BLUE);
    LCD_ClearLine(0);
    ILI9806G_DispStringLine_EN(cFont->Height, (char*)tmp);
    LCD_ClearLine(2 * cFont->Height);

    LCD_SetBackColor(BLACK);
    LCD_SetFont (&Font8x16);
}

/**
  * @brief  Display the application footer (status) on the LCD screen
  * @param  Status :  pointer to the string to be displayed
  * @retval None
  */
void LCD_LOG_SetFooter(uint8_t *Status)
{
    sFONT *cFont;
    uint8_t  tmp[(LCD_PIXEL_WIDTH / 8)+1], i;
    LCD_SetBackColor(BLUE);
    cFont = LCD_GetFont();

    for (i = 0; i < (LCD_PIXEL_WIDTH / cFont->Width) ; i++)
    {
        tmp[i] = ' ';
    }

    tmp[i] = 0;
    ILI9806G_DispStringLine_EN(LCD_PIXEL_HEIGHT - cFont->Height, (char*)tmp);
    ILI9806G_DispStringLine_EN(LCD_PIXEL_HEIGHT - cFont->Height, (char*)Status);
    LCD_SetBackColor(BLACK);
}

/**
  * @brief  Clear the Text Zone
  * @param  None
  * @retval None
  */
void LCD_LOG_ClearTextZone(void)
{
    uint8_t i = 0;
    sFONT *cFont = LCD_GetFont();

    for (i = 0 ; i < YWINDOW_SIZE; i++)
    {
        LCD_ClearLine((i + YWINDOW_MIN) * cFont->Height);
    }

    LCD_LOG_DeInit();
}

/**
  * @brief  Redirect the printf to the lcd
  * @param  c: character to be displayed
  * @param  f: output file pointer
  * @retval None
  */
PUTCHAR_PROTOTYPE
{
    sFONT *cFont = LCD_GetFont();
    uint32_t idx;

    if (LCD_Lock == DISABLE)
    {
        if (LCD_ScrollActive == ENABLE)
        {
            LCD_CacheBuffer_yptr_bottom = LCD_CacheBuffer_yptr_bottom_bak;
            LCD_CacheBuffer_yptr_top    = LCD_CacheBuffer_yptr_top_bak;
            LCD_ScrollActive = DISABLE;
            LCD_Scrolled = DISABLE;
            LCD_ScrollBackStep = 0;
        }

        if ((LCD_CacheBuffer_xptr < LCD_PIXEL_WIDTH / cFont->Width ) &&  (ch != '\n'))
        {
            LCD_CacheBuffer[LCD_CacheBuffer_yptr_bottom].line[LCD_CacheBuffer_xptr++] = (uint16_t)ch;
        }
        else
        {
            if (LCD_CacheBuffer_yptr_top >= LCD_CacheBuffer_yptr_bottom)
            {
                if (LCD_CacheBuffer_yptr_invert == DISABLE)
                {
                    LCD_CacheBuffer_yptr_top++;

                    if (LCD_CacheBuffer_yptr_top == LCD_CACHE_DEPTH)
                    {
                        LCD_CacheBuffer_yptr_top = 0;
                    }
                }
                else
                {
                    LCD_CacheBuffer_yptr_invert = DISABLE;
                }
            }

            for (idx = LCD_CacheBuffer_xptr ; idx < LCD_PIXEL_WIDTH / cFont->Width; idx++)
            {
                LCD_CacheBuffer[LCD_CacheBuffer_yptr_bottom].line[LCD_CacheBuffer_xptr++] = ' ';
            }

            LCD_CacheBuffer[LCD_CacheBuffer_yptr_bottom].color = LCD_LineColor;

            LCD_CacheBuffer_xptr = 0;

            LCD_LOG_UpdateDisplay ();

            LCD_CacheBuffer_yptr_bottom ++;

            if (LCD_CacheBuffer_yptr_bottom == LCD_CACHE_DEPTH)
            {
                LCD_CacheBuffer_yptr_bottom = 0;
                LCD_CacheBuffer_yptr_top = 1;
                LCD_CacheBuffer_yptr_invert = ENABLE;
            }

            if ( ch != '\n')
            {
                LCD_CacheBuffer[LCD_CacheBuffer_yptr_bottom].line[LCD_CacheBuffer_xptr++] = (uint16_t)ch;
            }

        }
    }

    return ch;
}

/**
  * @brief  Update the text area display
  * @param  None
  * @retval None
  */
static void LCD_LOG_UpdateDisplay (void)
{
    uint8_t cnt = 0 ;
    uint16_t length = 0 ;
    uint16_t ptr = 0, index = 0;

    sFONT *cFont = LCD_GetFont();

    if ((LCD_CacheBuffer_yptr_bottom  < (YWINDOW_SIZE - 1)) &&
            (LCD_CacheBuffer_yptr_bottom  >= LCD_CacheBuffer_yptr_top))
    {
        LCD_SetTextColor(LCD_CacheBuffer[cnt + LCD_CacheBuffer_yptr_bottom].color);
        ILI9806G_DispStringLine_EN ((YWINDOW_MIN + LCD_CacheBuffer_yptr_bottom) * cFont->Height,
                                    (char *)(LCD_CacheBuffer[cnt + LCD_CacheBuffer_yptr_bottom].line));
    }
    else
    {
        if (LCD_CacheBuffer_yptr_bottom < LCD_CacheBuffer_yptr_top)
        {
            /* Virtual length for rolling */
            length = LCD_CACHE_DEPTH + LCD_CacheBuffer_yptr_bottom ;
        }
        else
        {
            length = LCD_CacheBuffer_yptr_bottom;
        }

        ptr = length - YWINDOW_SIZE + 1;

        for  (cnt = 0 ; cnt < YWINDOW_SIZE ; cnt ++)
        {

            index = (cnt + ptr) % LCD_CACHE_DEPTH ;

            LCD_SetTextColor(LCD_CacheBuffer[index].color);
            ILI9806G_DispStringLine_EN((cnt + YWINDOW_MIN) * cFont->Height,
                                       (char *)(LCD_CacheBuffer[index].line));
        }
    }
}

#ifdef LCD_SCROLL_ENABLED
/**
  * @brief  Display previous text frame
  * @param  None
  * @retval Status
  */
ErrorStatus LCD_LOG_ScrollBack (void)
{
    if (LCD_ScrollActive == DISABLE)
    {
        LCD_CacheBuffer_yptr_bottom_bak = LCD_CacheBuffer_yptr_bottom;
        LCD_CacheBuffer_yptr_top_bak    = LCD_CacheBuffer_yptr_top;

        if (LCD_CacheBuffer_yptr_bottom > LCD_CacheBuffer_yptr_top)
        {
            if ((LCD_CacheBuffer_yptr_bottom - LCD_CacheBuffer_yptr_top) <=  YWINDOW_SIZE)
            {
                LCD_Lock = DISABLE;
                return ERROR;
            }
        }

        LCD_ScrollActive = ENABLE;

        if ((LCD_CacheBuffer_yptr_bottom  > LCD_CacheBuffer_yptr_top) &&
                (LCD_Scrolled == DISABLE))
        {
            LCD_CacheBuffer_yptr_bottom--;
            LCD_Scrolled = ENABLE;
        }
    }

    if (LCD_ScrollActive == ENABLE)
    {
        LCD_Lock = ENABLE;

        if (LCD_CacheBuffer_yptr_bottom > LCD_CacheBuffer_yptr_top)
        {
            if ((LCD_CacheBuffer_yptr_bottom  - LCD_CacheBuffer_yptr_top) <  YWINDOW_SIZE)
            {
                LCD_Lock = DISABLE;
                return ERROR;
            }

            LCD_CacheBuffer_yptr_bottom --;
        }
        else if (LCD_CacheBuffer_yptr_bottom <= LCD_CacheBuffer_yptr_top)
        {
            if ((LCD_CACHE_DEPTH  - LCD_CacheBuffer_yptr_top + LCD_CacheBuffer_yptr_bottom) < YWINDOW_SIZE)
            {
                LCD_Lock = DISABLE;
                return ERROR;
            }

            LCD_CacheBuffer_yptr_bottom --;

            if (LCD_CacheBuffer_yptr_bottom == 0xFFFF)
            {
                LCD_CacheBuffer_yptr_bottom = LCD_CACHE_DEPTH - 2;
            }
        }

        LCD_ScrollBackStep++;
        LCD_LOG_UpdateDisplay();
        LCD_Lock = DISABLE;
    }

    return SUCCESS;
}

/**
  * @brief  Display next text frame
  * @param  None
  * @retval Status
  */
ErrorStatus LCD_LOG_ScrollForward (void)
{
    if (LCD_ScrollBackStep != 0)
    {
        if (LCD_ScrollActive == DISABLE)
        {
            LCD_CacheBuffer_yptr_bottom_bak = LCD_CacheBuffer_yptr_bottom;
            LCD_CacheBuffer_yptr_top_bak    = LCD_CacheBuffer_yptr_top;

            if (LCD_CacheBuffer_yptr_bottom > LCD_CacheBuffer_yptr_top)
            {
                if ((LCD_CacheBuffer_yptr_bottom - LCD_CacheBuffer_yptr_top) <=  YWINDOW_SIZE)
                {
                    LCD_Lock = DISABLE;
                    return ERROR;
                }
            }

            LCD_ScrollActive = ENABLE;

            if ((LCD_CacheBuffer_yptr_bottom  > LCD_CacheBuffer_yptr_top) &&
                    (LCD_Scrolled == DISABLE ))
            {
                LCD_CacheBuffer_yptr_bottom--;
                LCD_Scrolled = ENABLE;
            }
        }

        if (LCD_ScrollActive == ENABLE)
        {
            LCD_Lock = ENABLE;
            LCD_ScrollBackStep--;

            if (++LCD_CacheBuffer_yptr_bottom == LCD_CACHE_DEPTH)
            {
                LCD_CacheBuffer_yptr_bottom = 0;
            }

            LCD_LOG_UpdateDisplay();
            LCD_Lock = DISABLE;

        }

        return SUCCESS;
    }
    else /* LCD_ScrollBackStep == 0 */
    {
        LCD_Lock = DISABLE;
        return ERROR;
    }
}
#endif /* LCD_SCROLL_ENABLED */

/**
  * @}
  */

/**
  * @}
  */

/**
  * @}
  */

/**
  * @}
  */

/************************ (C) COPYRIGHT HKMicroelectronics *****END OF FILE****/
