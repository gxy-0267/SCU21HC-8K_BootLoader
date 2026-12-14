/*******************************************************************************
* @copyright: Shenzhen Hangshun Chip Technology R&D Co., Ltd
* @filename:  fonts.h
* @brief:     fonts init and functions configure
* @author:    AE Team
*******************************************************************************/


/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __FONTS_H
#define __FONTS_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "hk32f4xx.h"
#include "fonts.h"

/* Exported types ------------------------------------------------------------*/

/** @defgroup FONTS_Exported_Types
  * @{
  */
typedef struct _tFont
{
    const uint8_t *table;
    uint16_t Width;
    uint16_t Height;

} sFONT;

/**
  * @}
  */

/* Exported constants --------------------------------------------------------*/

extern sFONT Font24x48;
extern sFONT Font16x32;
extern sFONT Font8x16;

/* Exported macro ------------------------------------------------------------*/

#define LINE(x) ((x) * (((sFONT *)LCD_GetFont())->Height))
#define LINEY(x) ((x) * (((sFONT *)LCD_GetFont())->Width))
#define      GetGBKCode( ucBuffer, usChar )
#define      WIDTH_CH_CHAR                      32
#define      HEIGHT_CH_CHAR                     32

/* Exported functions ------------------------------------------------------- */

#ifdef __cplusplus
}
#endif



#endif /*__FONTS_H */
