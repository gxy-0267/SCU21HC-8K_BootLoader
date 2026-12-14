/*******************************************************************************
* @copyright: Shenzhen Hangshun Chip Technology R&D Co., Ltd
* @filename:  usbd_flash_if.c
* @brief:     Specific media access Layer for internal flash.
* @author:    AE Team
* @version:   V1.0.0/2024-04-16
*             1.Initial version
* @log:
*******************************************************************************/


/* Includes ------------------------------------------------------------------*/
#include "usbd_flash_if.h"
#include "usbd_dfu_mal.h"

/** @addtogroup USBD_DFU_CLASS
  * @{
  */

/** @defgroup usbd_flash_if usbd_flash_if
  * @brief usbd core module
  * @{
  */

/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
/* Private macro -------------------------------------------------------------*/

/** @defgroup Private_Prototypes Private_Prototypes
  * @{
  */

/* Private function prototypes -----------------------------------------------*/
uint16_t FLASH_If_Init(void);
uint16_t FLASH_If_Erase (uint32_t Add);
uint16_t FLASH_If_Write (uint32_t Add, uint32_t Len);
uint8_t *FLASH_If_Read  (uint32_t Add, uint32_t Len);
uint16_t FLASH_If_DeInit(void);
uint16_t FLASH_If_CheckAdd(uint32_t Add);

/**
  * @}
  */

/** @defgroup Private_Variables Private_Variables
  * @{
  */

/* Private variables ---------------------------------------------------------*/
DFU_MAL_Prop_TypeDef DFU_Flash_cb =
{
    FLASH_IF_STRING,
    FLASH_If_Init,
    FLASH_If_DeInit,
    FLASH_If_Erase,
    FLASH_If_Write,
    FLASH_If_Read,
    FLASH_If_CheckAdd,
    50, /* Erase Time in ms */
    50  /* Programming Time in ms */
};

/**
  * @}
  */

/** @defgroup Private_Functions Private_Functions
  * @{
  */

/* Private functions ---------------------------------------------------------*/

/**
  * @brief  FLASH_If_Init
  *         Memory initialization routine.
  * @retval MAL_OK if operation is successful, MAL_FAIL else.
  */
uint16_t FLASH_If_Init(void)
{
    /* Unlock the internal flash */
    FLASH_Unlock();

    return MAL_OK;
}

/**
  * @brief  FLASH_If_DeInit
  *         Memory deinitialization routine.
  * @retval MAL_OK if operation is successful, MAL_FAIL else.
  */
uint16_t FLASH_If_DeInit(void)
{
    /* Lock the internal flash */
    FLASH_Lock();

    return MAL_OK;
}

/*******************************************************************************
* Function Name  : FLASH_If_Erase
* Description    : Erase sector
* Input          : None
* Output         : None
* Return         : None
*******************************************************************************/
uint16_t FLASH_If_Erase(uint32_t Add)
{
    /* Check which sector has to be erased */
    if (Add < 0x08004000)
    {
        FLASH_EraseSector(FLASH_Sector_0);
    }
    else if (Add < 0x08008000)
    {
        FLASH_EraseSector(FLASH_Sector_1);
    }
    else if (Add < 0x0800C000)
    {
        FLASH_EraseSector(FLASH_Sector_2);
    }
    else if (Add < 0x08010000)
    {
        FLASH_EraseSector(FLASH_Sector_3);
    }
    else if (Add < 0x08020000)
    {
        FLASH_EraseSector(FLASH_Sector_4);
    }
    else if (Add < 0x08040000)
    {
        FLASH_EraseSector(FLASH_Sector_5);
    }
    else if (Add < 0x08060000)
    {
        FLASH_EraseSector(FLASH_Sector_6);
    }
    else if (Add < 0x08080000)
    {
        FLASH_EraseSector(FLASH_Sector_7);
    }
    else if (Add < 0x080A0000)
    {
        FLASH_EraseSector(FLASH_Sector_8);
    }
    else if (Add < 0x080C0000)
    {
        FLASH_EraseSector(FLASH_Sector_9);
    }
    else if (Add < 0x080E0000)
    {
        FLASH_EraseSector(FLASH_Sector_10);
    }
    else if (Add < 0x08100000)
    {
        FLASH_EraseSector(FLASH_Sector_11);
    }
    else
    {
        return MAL_FAIL;
    }

    return MAL_OK;
}

/**
  * @brief  FLASH_If_Write
  *         Memory write routine.
  * @param  Add: Address to be written to.
  * @param  Len: Number of data to be written (in bytes).
  * @retval MAL_OK if operation is successful, MAL_FAIL else.
  */
uint16_t FLASH_If_Write(uint32_t Add, uint32_t Len)
{
    uint32_t idx = 0;

    if  (Len & 0x3) /* Not an aligned data */
    {
        for (idx = Len; idx < ((Len & 0xFFFC) + 4); idx++)
        {
            MAL_Buffer[idx] = 0xFF;
        }
    }

    /* Data received are Word multiple */
    for (idx = 0; idx <  Len; idx = idx + 4)
    {
        FLASH_ProgramWord(Add, *(uint32_t *)(MAL_Buffer + idx));
        Add += 4;
    }

    return MAL_OK;
}

/**
  * @brief  FLASH_If_Read
  *         Memory read routine.
  * @param  Add: Address to be read from.
  * @param  Len: Number of data to be read (in bytes).
  * @retval Pointer to the physical address where data should be read.
  */
uint8_t *FLASH_If_Read (uint32_t Add, uint32_t Len)
{
#ifdef USB_OTG_HS_INTERNAL_DMA_ENABLED
    uint32_t idx = 0;

    for (idx = 0; idx < Len; idx += 4)
    {
        *(uint32_t*)(MAL_Buffer + idx) = *(uint32_t *)(Add + idx);
    }

    return (uint8_t*)(MAL_Buffer);
#else
    return  (uint8_t *)(Add);
#endif /* USB_OTG_HS_INTERNAL_DMA_ENABLED */
}

/**
  * @brief  FLASH_If_CheckAdd
  *         Check if the address is an allowed address for this memory.
  * @param  Add: Address to be checked.
  * @retval MAL_OK if the address is allowed, MAL_FAIL else.
  */
uint16_t FLASH_If_CheckAdd(uint32_t Add)
{
    if ((Add >= FLASH_START_ADD) && (Add < FLASH_END_ADD))
    {
        return MAL_OK;
    }
    else
    {
        return MAL_FAIL;
    }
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
