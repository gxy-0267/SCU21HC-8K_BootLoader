/*******************************************************************************
* @copyright: Shenzhen Hangshun Chip Technology R&D Co., Ltd
* @filename:  hk32f4xx_ethconf.h
* @brief:     Configuration file for the HK32F4xx Ethernet driver.
* @author:    AE Team
*******************************************************************************/


/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __HK32F4XX_ETHCONF_H
#define __HK32F4XX_ETHCONF_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "hk32f4xx.h"

/* Exported types ------------------------------------------------------------*/
/* Exported constants --------------------------------------------------------*/

/* Uncomment the line below when using time stamping and/or IPv4 checksum offload */
#define USE_ENHANCED_DMA_DESCRIPTORS

/* Uncomment the line below when don't use Auto negotiate */
#define USE_AUTO_NEGOTIATE
/* Set the Marco value to 1 if ethernet speed is 100M, Change it to 0 if ethernet speed is 10M*/
#define ETH_SPEED_SEL_100M  1
/* Set the Marco value to 1 if ethernet full-duplex, Change it to 0 if ethernet half-duplex*/
#define ETH_DUPLEX_SEL_FULL  1
/*
The HK32F4xx allows computing and verifying the IP, UDP, TCP and ICMP checksums by hardware:
 - To use this feature let the following define uncommented.
 - To disable it and process by CPU comment the  the checksum.
*/
#define CHECKSUM_BY_HARDWARE


/*This define allow to customize configuration of the Ethernet driver buffers */
#define CUSTOM_DRIVER_BUFFERS_CONFIG

#ifdef  CUSTOM_DRIVER_BUFFERS_CONFIG
/* Redefinition of the Ethernet driver buffers size and count */
#define ETH_RX_BUF_SIZE    ETH_MAX_PACKET_SIZE  /* buffer size for receive */
#define ETH_TX_BUF_SIZE    ETH_MAX_PACKET_SIZE  /* buffer size for transmit */
#define ETH_RXBUFNB        6                    /* 5 Rx buffers of size ETH_RX_BUF_SIZE */
#define ETH_TXBUFNB        6                    /* 5 Tx buffers of size ETH_TX_BUF_SIZE */
#endif

/* Uncomment the line below if you want to use user defined Delay function
   (for precise timing), otherwise default _eth_delay_ function defined within
   the Ethernet driver is used (less precise timing) */
//#define USE_Delay

#ifdef USE_Delay
#include "main.h"    /* Header file where the Delay function prototype is exported */
#define _eth_delay_    Delay   /* User can provide more timing precise _eth_delay_ function 
                                   in this example Systick is configured with an interrupt every 10 ms*/
#else
#define _eth_delay_    ETH_Delay /* Default _eth_delay_ function with less precise timing */
extern void ETH_Delay(__IO uint32_t nCount);
#endif


/* PHY configuration section **************************************************/
#ifdef USE_Delay
/* PHY Reset delay */
#define PHY_RESET_DELAY    ((uint32_t)0x00000005)
/* PHY Configuration delay */
#define PHY_CONFIG_DELAY   ((uint32_t)0x00000FFF)
/* Delay when writing to Ethernet registers*/
#define ETH_REG_WRITE_DELAY ((uint32_t)0x00000001)
#else
/* PHY Reset delay */
#define PHY_RESET_DELAY    ((uint32_t)0x0000FFFF)
/* PHY Configuration delay */
#define PHY_CONFIG_DELAY   ((uint32_t)0x00FFFFFF)
/* Delay when writing to Ethernet registers*/
#define ETH_REG_WRITE_DELAY ((uint32_t)0x00000FFF)
#endif

/*******************  PHY Extended Registers section : ************************/

/* These values are relatives to LAN8710A PHY and change from PHY to another,
   so the user have to update this value depending on the used external PHY */

/* The LAN8742A PHY status register  */
#define PHY_SR                 ((uint16_t)0x001F) /* PHY status register Offset */
#define PHY_SPEED_STATUS       ((uint16_t)0x0004) /* PHY Speed mask  1:10Mb/s       0:100Mb/s*/
#define PHY_DUPLEX_STATUS      ((uint16_t)0x0010) /* PHY Duplex mask 1:Full duplex  0:Half duplex*/

/* Exported macro ------------------------------------------------------------*/
/* Exported functions ------------------------------------------------------- */

#ifdef __cplusplus
}
#endif

#endif /*__HK32F4XX_ETHCONF_H */


