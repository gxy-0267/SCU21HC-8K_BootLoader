/*******************************************************************************
* @copyright: Shenzhen Hangshun Chip Technology R&D Co., Ltd
* @filename:  lcd_log.h
* @brief:     header for the lcd_log.c file
* @author:    AE Team
*******************************************************************************/


/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __LCD_LOG_H
#define __LCD_LOG_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "lcd_log_conf.h"

/** @addtogroup Utilities
  * @{
  */

/** @addtogroup HK32_EVAL
  * @{
  */

/** @addtogroup HK3240x_EVAL
  * @{
  */

/** @addtogroup LCD_LOG
  * @{
  */

/* Exported constants --------------------------------------------------------*/
/* Exported defines ----------------------------------------------------------*/

/** @defgroup LCD_LOG_Exported_Defines
  * @{
  */

/** These value can be changed by user */

#ifdef LCD_SCROLL_ENABLED
    #define     LCD_CACHE_DEPTH     (YWINDOW_SIZE + CACHE_SIZE)
#else
    #define     LCD_CACHE_DEPTH     YWINDOW_SIZE
#endif


#define LCD_PIXEL_WIDTH         480  
#define LCD_PIXEL_HEIGHT        800  


/**
  * @}
  */

/* Exported types ------------------------------------------------------------*/
/** @defgroup LCD_LOG_Exported_Types
  * @{
  */
typedef struct _LCD_LOG_line
{
    uint8_t  line[XWINDOW_MAX];
    uint16_t color;

} LCD_LOG_line;

/**
  * @}
  */

/* Exported macro ------------------------------------------------------------*/
/** @defgroup LCD_LOG_Exported_Macros
  * @{
  */
#define  LCD_ErrLog(...)    LCD_LineColor = RED;\
                            printf("ERROR: ") ;\
                            printf(__VA_ARGS__);\
                            LCD_LineColor = LCD_LOG_DEFAULT_COLOR

#define  LCD_UsrLog(...)    LCD_LineColor = LCD_LOG_DEFAULT_COLOR;\
                            printf(__VA_ARGS__);\


#define  LCD_DbgLog(...)    LCD_LineColor = CYAN;\
                            printf(__VA_ARGS__);\
                            LCD_LineColor = LCD_LOG_DEFAULT_COLOR
/**
  * @}
  */

/* Exported variables --------------------------------------------------------*/
/** @defgroup LCD_LOG_Exported_Variables
  * @{
  */
extern uint16_t LCD_LineColor;
/**
  * @}
  */

/* Exported functions ------------------------------------------------------- */
/** @defgroup LCD_LOG_Exported_FunctionsPrototype
  * @{
  */
void LCD_LOG_Init(void);
void LCD_LOG_DeInit(void);
void LCD_LOG_SetHeader(uint8_t *Title);
void LCD_LOG_SetFooter(uint8_t *Status);
void LCD_LOG_ClearTextZone(void);
#ifdef LCD_SCROLL_ENABLED
    ErrorStatus LCD_LOG_ScrollBack(void);
    ErrorStatus LCD_LOG_ScrollForward(void);
#endif
/**
  * @}
  */


#ifdef __cplusplus
}
#endif

#endif /*__LCD_LOG_H */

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
