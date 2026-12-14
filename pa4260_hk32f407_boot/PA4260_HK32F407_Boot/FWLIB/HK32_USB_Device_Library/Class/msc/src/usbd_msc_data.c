/*******************************************************************************
* @copyright: Shenzhen Hangshun Chip Technology R&D Co., Ltd
* @filename:  usbd_msc_data.c
* @brief:     This file provides all the vital inquiry pages and sense data.
* @author:    AE Team
* @version:   V1.0.0/2024-04-16
*             1.Initial version
* @log:
*******************************************************************************/


/* Includes ------------------------------------------------------------------*/
#include "usbd_msc_data.h"


/** @addtogroup USBD_MSC_CLASS
  * @{
  */


/** @defgroup usbd_msc_data usbd_msc_data
  * @brief Mass storage info/data module
  * @{
  */


/** @defgroup MSC_DATA_Private_Variables MSC_DATA_Private_Variables
  * @{
  */


/* USB Mass storage Page 0 Inquiry Data */
const uint8_t  MSC_Page00_Inquiry_Data[] =  //7
{
    0x00,
    0x00,
    0x00,
    (LENGTH_INQUIRY_PAGE00 - 4),
    0x00,
    0x80,
    0x83
};
/* USB Mass storage sense 6  Data */
const uint8_t  MSC_Mode_Sense6_data[] =
{
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00
};
/* USB Mass storage sense 10  Data */
const uint8_t  MSC_Mode_Sense10_data[] =
{
    0x00,
    0x06,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00
};
/**
  * @}
  */


/**
  * @}
  */


/**
  * @}
  */


