/*******************************************************************************
* @copyright: Shenzhen Hangshun Chip Technology R&D Co., Ltd
* @filename:  usbd_storage_template.c
* @brief:     Memory management layer
* @author:    AE Team
* @version:   V1.0.0/2024-04-16
*             1.Initial version
* @log:
*******************************************************************************/


/* Includes ------------------------------------------------------------------*/
#include "usbd_msc_mem.h"

/** @addtogroup USBD_MSC_CLASS
  * @{
  */

/** @defgroup usbd_storage_template usbd_storage_template
  * @{
  */

/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
/* Private macro -------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
/* Private function prototypes -----------------------------------------------*/
/* Extern function prototypes ------------------------------------------------*/
/* Private functions ---------------------------------------------------------*/

/** @defgroup Private_Variables Private_Variables
  * @{
  */

#define STORAGE_LUN_NBR                  1

/**
  * @}
  */

/** @defgroup Private_Function_Prototypes Private_Function_Prototypes
  * @{
  */

int8_t STORAGE_Init (uint8_t lun);

int8_t STORAGE_GetCapacity (uint8_t lun,
                            uint32_t *block_num,
                            uint16_t *block_size);

int8_t  STORAGE_IsReady (uint8_t lun);

int8_t  STORAGE_IsWriteProtected (uint8_t lun);

int8_t STORAGE_Read (uint8_t lun,
                     uint8_t *buf,
                     uint32_t blk_addr,
                     uint16_t blk_len);

int8_t STORAGE_Write (uint8_t lun,
                      uint8_t *buf,
                      uint32_t blk_addr,
                      uint16_t blk_len);

int8_t STORAGE_GetMaxLun (void);

/**
  * @}
  */




/* USB Mass storage Standard Inquiry Data */
const int8_t  STORAGE_Inquirydata[] =  //36
{

    /* LUN 0 */
    0x00,
    0x80,
    0x02,
    0x02,
    (USBD_STD_INQUIRY_LENGTH - 5),
    0x00,
    0x00,
    0x00,
    'S', 'T', 'M', ' ', ' ', ' ', ' ', ' ', /* Manufacturer : 8 bytes */
    'P', 'r', 'o', 'd', 'u', 't', ' ', ' ', /* Product      : 16 Bytes */
    ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ',
    '0', '.', '0', '1',                     /* Version      : 4 Bytes */
};

USBD_STORAGE_cb_TypeDef USBD_MICRO_SDIO_fops =
{
    STORAGE_Init,
    STORAGE_GetCapacity,
    STORAGE_IsReady,
    STORAGE_IsWriteProtected,
    STORAGE_Read,
    STORAGE_Write,
    STORAGE_GetMaxLun,
    STORAGE_Inquirydata,

};

USBD_STORAGE_cb_TypeDef  *USBD_STORAGE_fops = &USBD_MICRO_SDIO_fops;

/** @defgroup Private_Function Private_Function
  * @{
  */

/**
* @brief  Read_Memory
*         Handle the Read operation from the microSD card.
* @retval status
*/
int8_t STORAGE_Init (uint8_t lun)
{
    return (0);
}


/**
* @brief  STORAGE_GetCapacity
*         Handle the Read operation from the STORAGE card.
* @param  lun: lun
* @param  block_num: block_num
* @param  block_size: block_size
* @retval status
*/
int8_t STORAGE_GetCapacity (uint8_t lun, uint32_t *block_num, uint16_t *block_size)
{
    return (0);
}

/**
* @brief  STORAGE_IsRead
* @param  lun: lun
* @retval status
*/
int8_t  STORAGE_IsReady (uint8_t lun)
{
    return (0);
}

/**
* @brief  STORAGE_IsWriteProtected
* @param  lun: lun
* @retval status
*/
int8_t  STORAGE_IsWriteProtected (uint8_t lun)
{
    return  0;
}

/**
* @brief  STORAGE_Read
* @param  lun: lun
* @param  buf: buf
* @param  blk_addr: blk_addr
* @param  blk_len: blk_len
* @retval status
*/
int8_t STORAGE_Read (uint8_t lun,
                     uint8_t *buf,
                     uint32_t blk_addr,
                     uint16_t blk_len)
{
    return 0;
}

/**
* @brief  STORAGE_Write
* @param  lun: lun
* @param  buf: buf
* @param  blk_addr: blk_addr
* @param  blk_len: blk_len
* @retval status
*/
int8_t STORAGE_Write (uint8_t lun,
                      uint8_t *buf,
                      uint32_t blk_addr,
                      uint16_t blk_len)
{
    return (0);
}

/**
* @brief  STORAGE_GetMaxLun
* @retval status
*/
int8_t STORAGE_GetMaxLun (void)
{
    return (STORAGE_LUN_NBR - 1);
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

/************************ (C) COPYRIGHT HKMicroelectronics *****END OF FILE****/

