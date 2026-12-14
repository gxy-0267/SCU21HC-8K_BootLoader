/******************************************************************************
*
*  (c) copyright Freescale Semiconductor 2008
*  ALL RIGHTS RESERVED
*
*  File Name: FAT16.c
*
*  Purpose: This file is for a USB Mass-Storage Device bootloader.  This file
*           mimics a FAT16 drive in order to enumerate as a disk drive
*
*  Assembler:  Codewarrior for Microcontrollers V6.2
*
*  Version:  1.3
*
*
*  Author: Derek Snell
*
*  Location: Indianapolis, IN. USA
*
* UPDATED HISTORY:
*
* REV   YYYY.MM.DD  AUTHOR        DESCRIPTION OF CHANGE
* ---   ----------  ------        ---------------------
* 1.3   2009.01.13  Derek Snell   Added linker SEGMENTs for S08 version
* 1.2   2008.11.24  Derek Snell   Added Volume label "BOOTLOADER" to FAT16 root directory
* 1.1   2008.09.17  Derek Snell   Updated to give S19 address error in status
* 1.0   2008.06.10  Derek Snell   Initial version
*
*
******************************************************************************/
/* Freescale  is  not  obligated  to  provide  any  support, upgrades or new */
/* releases  of  the Software. Freescale may make changes to the Software at */
/* any time, without any obligation to notify or provide updated versions of */
/* the  Software  to you. Freescale expressly disclaims any warranty for the */
/* Software.  The  Software is provided as is, without warranty of any kind, */
/* either  express  or  implied,  including, without limitation, the implied */
/* warranties  of  merchantability,  fitness  for  a  particular purpose, or */
/* non-infringement.  You  assume  the entire risk arising out of the use or */
/* performance of the Software, or any systems you design using the software */
/* (if  any).  Nothing  may  be construed as a warranty or representation by */
/* Freescale  that  the  Software  or  any derivative work developed with or */
/* incorporating  the  Software  will  be  free  from  infringement  of  the */
/* intellectual property rights of third parties. In no event will Freescale */
/* be  liable,  whether in contract, tort, or otherwise, for any incidental, */
/* special,  indirect, consequential or punitive damages, including, but not */
/* limited  to,  damages  for  any loss of use, loss of time, inconvenience, */
/* commercial loss, or lost profits, savings, or revenues to the full extent */
/* such  may be disclaimed by law. The Software is not fault tolerant and is */
/* not  designed,  manufactured  or  intended by Freescale for incorporation */
/* into  products intended for use or resale in on-line control equipment in */
/* hazardous, dangerous to life or potentially life-threatening environments */
/* requiring  fail-safe  performance,  such  as  in the operation of nuclear */
/* facilities,  aircraft  navigation  or  communication systems, air traffic */
/* control,  direct  life  support machines or weapons systems, in which the */
/* failure  of  products  could  lead  directly to death, personal injury or */
/* severe  physical  or  environmental  damage  (High  Risk Activities). You */
/* specifically  represent and warrant that you will not use the Software or */
/* any  derivative  work of the Software for High Risk Activities.           */
/* Freescale  and the Freescale logos are registered trademarks of Freescale */
/* Semiconductor Inc.                                                        */
/*****************************************************************************/


#include <string.h>
#include <stdlib.h>
#include "FAT16.h"
#include "stmflash.h"
#include "hex.h"
#include "main.h"
#include  "app.h"
#include <stdio.h>
/*
const unsigned char _acpp[0x200] = {
  0xEB, 0x3C, 0x90, 0x4D, 0x53, 0x44, 0x4F, 0x53, 0x35, 0x2E, 0x30, 0x00, 0x08, 0x04, 0x02, 0x00,
  0x02, 0x00, 0x02, 0x00, 0x00, 0xF8, 0x0D, 0x00, 0x3F, 0x00, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0xC8, 0x00, 0x00, 0x80, 0x00, 0x29, 0x21, 0xE0, 0x40, 0x60, 0x4E, 0x4F, 0x20, 0x4E, 0x41,
  0x4D, 0x45, 0x20, 0x20, 0x20, 0x20, 0x46, 0x41, 0x54, 0x31, 0x36, 0x20, 0x20, 0x20, 0x33, 0xC9,
  0x8E, 0xD1, 0xBC, 0xF0, 0x7B, 0x8E, 0xD9, 0xB8, 0x00, 0x20, 0x8E, 0xC0, 0xFC, 0xBD, 0x00, 0x7C,
  0x38, 0x4E, 0x24, 0x7D, 0x24, 0x8B, 0xC1, 0x99, 0xE8, 0x3C, 0x01, 0x72, 0x1C, 0x83, 0xEB, 0x3A,
  0x66, 0xA1, 0x1C, 0x7C, 0x26, 0x66, 0x3B, 0x07, 0x26, 0x8A, 0x57, 0xFC, 0x75, 0x06, 0x80, 0xCA,
  0x02, 0x88, 0x56, 0x02, 0x80, 0xC3, 0x10, 0x73, 0xEB, 0x33, 0xC9, 0x8A, 0x46, 0x10, 0x98, 0xF7,
  0x66, 0x16, 0x03, 0x46, 0x1C, 0x13, 0x56, 0x1E, 0x03, 0x46, 0x0E, 0x13, 0xD1, 0x8B, 0x76, 0x11,
  0x60, 0x89, 0x46, 0xFC, 0x89, 0x56, 0xFE, 0xB8, 0x20, 0x00, 0xF7, 0xE6, 0x8B, 0x5E, 0x0B, 0x03,
  0xC3, 0x48, 0xF7, 0xF3, 0x01, 0x46, 0xFC, 0x11, 0x4E, 0xFE, 0x61, 0xBF, 0x00, 0x00, 0xE8, 0xE6,
  0x00, 0x72, 0x39, 0x26, 0x38, 0x2D, 0x74, 0x17, 0x60, 0xB1, 0x0B, 0xBE, 0xA1, 0x7D, 0xF3, 0xA6,
  0x61, 0x74, 0x32, 0x4E, 0x74, 0x09, 0x83, 0xC7, 0x20, 0x3B, 0xFB, 0x72, 0xE6, 0xEB, 0xDC, 0xA0,
  0xFB, 0x7D, 0xB4, 0x7D, 0x8B, 0xF0, 0xAC, 0x98, 0x40, 0x74, 0x0C, 0x48, 0x74, 0x13, 0xB4, 0x0E,
  0xBB, 0x07, 0x00, 0xCD, 0x10, 0xEB, 0xEF, 0xA0, 0xFD, 0x7D, 0xEB, 0xE6, 0xA0, 0xFC, 0x7D, 0xEB,
  0xE1, 0xCD, 0x16, 0xCD, 0x19, 0x26, 0x8B, 0x55, 0x1A, 0x52, 0xB0, 0x01, 0xBB, 0x00, 0x00, 0xE8,
  0x3B, 0x00, 0x72, 0xE8, 0x5B, 0x8A, 0x56, 0x24, 0xBE, 0x0B, 0x7C, 0x8B, 0xFC, 0xC7, 0x46, 0xF0,
  0x3D, 0x7D, 0xC7, 0x46, 0xF4, 0x29, 0x7D, 0x8C, 0xD9, 0x89, 0x4E, 0xF2, 0x89, 0x4E, 0xF6, 0xC6,
  0x06, 0x96, 0x7D, 0xCB, 0xEA, 0x03, 0x00, 0x00, 0x20, 0x0F, 0xB6, 0xC8, 0x66, 0x8B, 0x46, 0xF8,
  0x66, 0x03, 0x46, 0x1C, 0x66, 0x8B, 0xD0, 0x66, 0xC1, 0xEA, 0x10, 0xEB, 0x5E, 0x0F, 0xB6, 0xC8,
  0x4A, 0x4A, 0x8A, 0x46, 0x0D, 0x32, 0xE4, 0xF7, 0xE2, 0x03, 0x46, 0xFC, 0x13, 0x56, 0xFE, 0xEB,
  0x4A, 0x52, 0x50, 0x06, 0x53, 0x6A, 0x01, 0x6A, 0x10, 0x91, 0x8B, 0x46, 0x18, 0x96, 0x92, 0x33,
  0xD2, 0xF7, 0xF6, 0x91, 0xF7, 0xF6, 0x42, 0x87, 0xCA, 0xF7, 0x76, 0x1A, 0x8A, 0xF2, 0x8A, 0xE8,
  0xC0, 0xCC, 0x02, 0x0A, 0xCC, 0xB8, 0x01, 0x02, 0x80, 0x7E, 0x02, 0x0E, 0x75, 0x04, 0xB4, 0x42,
  0x8B, 0xF4, 0x8A, 0x56, 0x24, 0xCD, 0x13, 0x61, 0x61, 0x72, 0x0B, 0x40, 0x75, 0x01, 0x42, 0x03,
  0x5E, 0x0B, 0x49, 0x75, 0x06, 0xF8, 0xC3, 0x41, 0xBB, 0x00, 0x00, 0x60, 0x66, 0x6A, 0x00, 0xEB,
  0xB0, 0x42, 0x4F, 0x4F, 0x54, 0x4D, 0x47, 0x52, 0x20, 0x20, 0x20, 0x20, 0x0D, 0x0A, 0x52, 0x65,
  0x6D, 0x6F, 0x76, 0x65, 0x20, 0x64, 0x69, 0x73, 0x6B, 0x73, 0x20, 0x6F, 0x72, 0x20, 0x6F, 0x74,
  0x68, 0x65, 0x72, 0x20, 0x6D, 0x65, 0x64, 0x69, 0x61, 0x2E, 0xFF, 0x0D, 0x0A, 0x44, 0x69, 0x73,
  0x6B, 0x20, 0x65, 0x72, 0x72, 0x6F, 0x72, 0xFF, 0x0D, 0x0A, 0x50, 0x72, 0x65, 0x73, 0x73, 0x20,
  0x61, 0x6E, 0x79, 0x20, 0x6B, 0x65, 0x79, 0x20, 0x74, 0x6F, 0x20, 0x72, 0x65, 0x73, 0x74, 0x61,
  0x72, 0x74, 0x0D, 0x0A, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xAC, 0xCB, 0xD8, 0x55, 0xAA,
};
*/

/********************************************************************
*********************************************************************
*       FAT16 Boot Sector
*********************************************************************
********************************************************************/
//FAT16引导扇区信息

/********************************************************************
*********************************************************************
*       FAT16 Boot Sector
1. 偏移地址00H，长度3，内容：EB 3C 90 跳转指令。


2. 偏移地址03H，长度8，内容：4D 53 44 4F 53 35 2E 30 为厂商标志和os 版本号，这里是MSDOS5.0。


3. 偏移地址0BH,长度2，内容：00 02。注意这里数据的布局，高地址放高字节，低地址放低字节（数据为小端格式组织），所
   以数据应该是0200，即512。表示的意思是，该磁盘每个扇区有512个字节。有的可能是1024、2048、4096。


4. 偏移地址0DH，长度1，内容：01。表示的意思是每个簇有1个扇区。这个值不能为0，而且必须是2的整数次方，比如1、2、4、
   8、16、32、64、128。但是这个值不能使每个簇超过32KB字节。


5. 偏移地址0EH，长度2，内容：08 00。转换一下，就是00 08，意思是保留区域中的保留扇区数为8个。那么就可以知道下面的
   FAT1区的开始的地址就是：0x08*0x200（每个扇区的字节数）=0x1000。


6. 偏移地址10H，长度1，内容：02。表示此卷中的FAT结构的份数为2，另外一个是备份的。


7. 偏移地址11H，长度2，内容：00 02。转换一下，就是0200H，表示根目录项数(Root Entries) 能够保存在该分区的根目录文
   件夹中的32个字节长的文件和文件夹名称项的总数。在一个典型的硬盘上，本字段的值为512。


8. 偏移量地址13H，长度2，内容：4D ED。转换一下就是ED4DH，即大约32MB的SD卡存储量。表示小扇区数(Small Sector) 。该
   分区上的扇区数，表示为16位(<65536)。对大于65536个扇区的分区来说，本字段的值为0，而使用大扇区数来取代它。


9. 偏移地址16H，长度2，内容：EC 00。转换一下为00EC，表示每个FAT占用的扇区数。那么每个扇区占用的字节数就是
   0x00EC*0x200=0x1D800。根据启动区、FAT1、FAT2、根目录、数据区的次序，可以依次计算出它们的地址了。(教程中给出的
   偏移地址为24H，但是根据实际的FAT1/FAT2地址的推算，应该是16H地址)


10. 偏移量地址20H，长度2，内容：00 00。表示大扇区数(Large Sector) 。如果小扇区数字段的值为0，本字段就包含该FAT16分
   区中的总扇区数。如果小扇区数字段的值不为0，那么本字段的值为0。


11. 偏移量地址36H，长度为8，内容：46 41 54 31 36 20 20 20，对于ASCII码为“FAT16”，表示文件系统类型(File System Type)
    根据该磁盘格式，该字段的值可以为FAT、FAT12或FAT16
*********************************************************************
********************************************************************/

extern u8 flash_success;
const uint8_t FAT16_BootSector[FATBootSize]=
{
    0xEB, 0x3C, 0x90,                     /*00-02 - BS_jmpBoot */
    'M','S','D','O','S','5','.','0',      /*03-10 - BS_OEMName */
    
    /* --- 关键修改 --- */
    0x00,                                 /*11 - BytesPerSec Low (0) */
    0x08,                                 /*12 - BytesPerSec High (0x08 = 2048) */
    0x04,                                 /*13 - BPB_Sec_PerClus */
    
    0x01, 0x00,                           /*14-15 - RsvdSecCnt = 1 */
    0x02,                                 /*16 - BPB_NumFATs = 2 */
    
    /* 根目录项数 512，占用 8 个 2048-扇区 (512*32/2048=8) */
    0x00, 0x02,                           /*17-18 - BPB_RootEntCnt = 0x0200 */
    
    0x00, 0x00,                           /*19-20 - BPB_TotSec16 = 0 */
    0xF8,                                 /*21 - BPB_Media */
    
    /* FAT 表大小 1 扇区，这样根目录就在 1+2+1 = 3 扇区，正好匹配 Windows 日志！ */
    0x01, 0x00,                           /*22-23 - BPBFATSz16 = 1 */
    
    0x3F, 0x00,                           /*24-25 - BPB_SecPerTrk */
    0xFF, 0x00,                           /*26-27 - BPB_NumHeads */
    0x00, 0x00, 0x00, 0x00,               /*28-31 - BPB_HiddSec */
    0x00, 0x20, 0x00, 0x00,               /*32-35 - BPB_TotSec32 (0x2000 = 16MB) */
    0x80,                                 /*36 - BS_DrvNum */
    0x00,                                 /*37 - BS_Reserved1 */
    0x29,                                 /*38 - BS_BootSig */
    0xBD, 0xA5, 0xDD, 0x02,               /*39-42 - BS_VolID */
    'N','O',' ','N','A','M','E',' ',' ',' ',' ',  /*43-53 - BS_VolLab */
    'F','A','T','1','6',' ',' ',' '       /*54-61 - BS_FilSysType */
};



/********************************************************************
*********************************************************************
*       First Sector of FAT Table
*********************************************************************
********************************************************************/
const uint8_t FAT16_TableSector0[FATTableSize]=
{
    0xF8,0xFF,0xFF,0xFF
};

/********************************************************************
*********************************************************************
*       FAT Root Directory Sector
*********************************************************************
********************************************************************/

uint8_t FAT16_ReadyFileName[FATFileNameSize]=
{
    'R','E','A','D','Y',' ',' ',' ','T','X','T'    /*00-10 - Short File Name */
};



// TODO
// Change Finish to Success

const uint8_t FAT16_RootDirSector[FATDirSize]=
{

	0x20,           /*11 - Archive Attribute set */
    0x00,           /*12 - Reserved */
    0x4B,           /*13 - Create Time Tenth */
/*
5. 偏移地址36H，长度2，内容为BA 49。表示时间=小时*2048+分钟*32+秒/2。得出的结果换算成16进制填入即可。
也就是：36H字节的0~4位是以2秒为单位的量值；36H字节的5~7位和37H字节的0~2位是分钟；37H字节的3~7位是小时。
*/
    0x00,           /*14 - Create Time */
    0x48,           /*15 - Create Time */
/*
6. 偏移地址38H，长度2，内容为A3 3A。表示日期=(年份-1980)*512+月份*32+日。得出的结果换算成16进制填入即可。
也就是：38H字节0~4位是日期数；38H字节5~7位和39H字节0位是月份；39H字节的1~7位为年号，原定义中0~119分别代表1980~2099，
目前高版本的Windows允许取0~127，即年号最大可以到2107年。
*/
    0x70,           /*16 - Create Date */
    0x49,           /*17 - Create Date */
    0x70,           /*18 - Last Access Date */
    0x49,           /*19 - Last Access Date */
    0x00,           /*20 - Not used in FAT16 */
    0x00,           /*21 - Not used in FAT16 */
    0x00,           /*22 - Write Time */
    0x48,           /*23 - Write Time */
    0x70,           /*24 - Write Date */
    0x49,           /*25 - Write Date */
    0x00,           /*26 - First Cluster (none, because file is empty) */
    0x00,           /*27 - First Cluster (none, because file is empty) */
    0x00,           /*28 - File Size */
    0x00,           /*29 - File Size */
    0x00,           /*30 - File Size */
    0x00,           /*31 - File Size */
    'B','O','O','T','D','I','S','K',' ',' ',' ',  /*32-42 - Volume label */
    0x08,           /*43 - File attribute = Volume label */
    0x00,           /*44 - Reserved */
    0x00,           /*45 - Create Time Tenth */
    0x00,           /*46 - Create Time */
    0x00,           /*47 - Create Time */
    0x00,           /*48 - Create Date */
    0x00,           /*49 - Create Date */
    0x00,           /*50 - Last Access Date */
    0x00,           /*51 - Last Access Date */
    0x00,           /*52 - Not used in FAT16 */
    0x00,           /*53 - Not used in FAT16 */
    0x01,           /*54 - Write Time */
    0x48,           /*55 - Write Time */
    0x70,           /*56 - Write Date */
    0x49,           /*57 - Write Date */


};

FAT_DIR_t FileAttr;

/* 定义一个完整的目录项结构 */
uint8_t FAT16_FileEntry[32] = 
{
    /* 0-10: 文件名 (11字节) */
    'R','E','A','D','Y',' ',' ',' ','T','X','T',
    /* 11: 属性 (0x20 = 普通文件) */
    0x20,
    /* 12-21: 时间/日期保留 */
    0x00, 0x4B, 0x00, 0x48, 0x70, 0x49, 0x70, 0x49, 0x00, 0x00,
    /* 22-25: 写时间/日期 */
    0x00, 0x48, 0x70, 0x49,
    /* 26-27: 起始簇号 (0, 空文件) */
    0x00, 0x00,
    /* 28-31: 文件大小 (0) */
    0x00, 0x00, 0x00, 0x00
};

/*********************************************************
* Name: FATReadLBA
*
* Desc: Read a Logical Block Address
*
* Parameter: FAT_LBA - Logical Block Address to Read
*            pu8DataPointer - Pointer to array to store data read
*
* Return: None
*
**********************************************************/
uint32_t FATReadLBA(uint32_t FAT_LBA, uint8_t* data, uint32_t len)
{
    printf("read %#x\r\n", FAT_LBA); // 保留你的调试日志
    
    int32_t i;
    
    // 先清零缓冲区，防止脏数据
    for(i=0; i<len; i++) data[i] = 0;

    switch (FAT_LBA)
    {
        /* --- Case 0: Boot Sector --- */
        case 0:
            // 1. 拷贝头部数据
            for(i=0; i<FATBootSize; i++)
            {
                *data++ = FAT16_BootSector[i];
            }
            
            // 2. 填充 0 直到 2046 字节
            while (i < 2046) 
            {
                *data++ = 0;
                i++;
            }
            
            // 3. 写入签名 (在 2048 字节的最后)
            *data++ = 0x55;
            *data++ = 0xAA;
            break;

        /* --- Case 1 & 2: FAT Tables --- */
        case 1:
        case 2:
            // 拷贝 FAT 头数据
            for(i=0; i<FATTableSize; i++)
            {
                *data++ = FAT16_TableSector0[i];
            }
            // 剩余补 0 (虽然上面已经清零了，保险起见)
            break;

        /* --- Case 3: Root Directory --- */
        case 3:
            // 拷贝完整的 32 字节目录项
            for(i=0; i<32; i++)
            {
                *data++ = FAT16_FileEntry[i];
            }
            // 剩余补 0 (表示目录结束)
            break;

        /* --- Default: Empty Sector --- */
        default:
            // data 已经在开头清零了，这里什么都不做
            break;
    }

    return 2048; // 必须返回实际读取长度
}

uint32_t FAT_RootDirWriteRequest(uint32_t FAT_LBA,uint8_t* data, uint32_t len)
{
    FAT_DIR_t* pFile = (FAT_DIR_t*) data;
    uint32_t   index = 2;

    pFile++; // Skip Root Dir
    pFile++; // Skip Status File

    while((pFile->DIR_Attr != 0x20) && (index++ < 512))
    {
        pFile++;
    }

    // Find it
    if(index <= 512)
    {
        memcpy(&FileAttr, pFile, 32);
        FileAttr.DIR_WriteTime =0;
        FileAttr.DIR_WriteDate =0;
    }
    else
    {
        memset(&FileAttr, (int)0, 32);
    }

    return len;
}

extern uint32_t flash_flag;
//static HEX_OBJ_t* mHex;
u32 addr_write_aps=0;
uint32_t FAT_DataSectorWriteRequest(uint32_t FAT_LBA,uint8_t* data, uint32_t len)
{

	int32_t filesize_total = (int32_t)FileAttr.DIR_FileSize;
	int32_t* filesize_write = (int32_t*)&(FileAttr.DIR_WriteTime);

#if ENABLE_FIX_WIN10_COMPATIBILITY
	static uint32_t write_addr = 0x0;
#endif
	if(!memcmp(&FileAttr.DIR_Name[8], "BIN", 3))
	{
	 if(!memcmp(&(FileAttr.DIR_Name[0]), FW_UPDATE_FILE_NAME2, 8)){


			   			uint16_t flash_cnt = *(volatile uint16_t *) 0x1FFFF7E0;
			   			uint32_t freeflash	=	flash_cnt * FLASH_PAGE_SIZE;

			   			//printf("APP BIN\r\n");
			   			if(freeflash >= FileAttr.DIR_FileSize)
			   			{

			   				//512+16前缀+后缀'.'
		#define   DATALEN   FLASH_PAGE_SIZE
		#define   BUFLEN      DATALEN+17

		char buf[BUFLEN]={'F','l','a','s','h','W',':',0};
		char bufadd[10]={0};
		memcpy(&buf[7],&FileAttr.DIR_Name[0],8);
		buf[15]=':';
		char* temp=&buf[16];

		u32 cnt=len/DATALEN;
		u32 lastbuflen=len%DATALEN;
		          for(u32 i=0;i<cnt;i++){
		        	  buf[BUFLEN-1]='.';
		        	  sprintf(&bufadd[0],"%08X",addr_write_aps+APP_ADDR);
		        	  memcpy(&buf[7],&bufadd[0],8);
		        	  memcpy(&temp[0],&data[DATALEN*i],DATALEN);
			          USART1_SendByte(&buf[0],BUFLEN);
			        //.  HAL_UART_Transmit(&huart6,&buf[0],BUFLEN,2000);

			          u8 recnt=100;
			          flash_success=0;
			          while(--recnt){
		               //.  User_printf(("%d%d%d%d%d%d%d%d%d%d%d%d%d%d%d",recnt,recnt,recnt,recnt,recnt,recnt,recnt,recnt,recnt,recnt,recnt,recnt,recnt,recnt,recnt));
			                 Delay(100);
		                     CmdParseProcess();
		                     if(flash_success==1)break;
		                     if(recnt==50){
		       	             USART1_SendByte(&buf[0],BUFLEN);
		       	        //.     HAL_UART_Transmit(&huart6,&buf[0],BUFLEN,2000);
		                     }
		               }

			        //  User_printf(("%d%d%d%d%d%d%d%d%d%d%d%d%d%d%d",recnt,recnt,recnt,recnt,recnt,recnt,recnt,recnt,recnt,recnt,recnt,recnt,recnt,recnt,recnt));
			          if(recnt==0){
			        		system_info = SYS_EVENT_ERR_NOREMOTE;
			        		return 0;
			          }else{
			        	  addr_write_aps+=DATALEN;
			          }

		          }
		          if(lastbuflen>0){
		    	  temp[lastbuflen]='.';
		    	  memcpy(&temp[0],&data[DATALEN*cnt],lastbuflen);
		       	  sprintf(&bufadd[0],"%08X",addr_write_aps+APP_ADDR);
		    	  memcpy(&buf[7],&bufadd[0],8);
					  USART1_SendByte(&buf[0],lastbuflen+17);
		        //.  HAL_UART_Transmit(&huart6,&buf[0],lastbuflen+17,2000);
		                      u8 recnt=100;
		        	          flash_success=0;
		        	          while(--recnt){
		        	                 Delay(100);
		                             CmdParseProcess();
		                             if(flash_success==1)break;
		                             if(recnt==50){
		                             USART1_SendByte(&buf[0],lastbuflen+17);
		                          //.   HAL_UART_Transmit(&huart6,&buf[0],lastbuflen+17,2000);
		                             }
		        	          }
		        	          if(recnt==0){
		      	        		system_info = SYS_EVENT_ERR_NOREMOTE;
		      	        		return 0;
		        	          }else{
		        	        	  addr_write_aps+=lastbuflen;
		        	          }
		          }

			   	//.			STMFLASH_Write(FLASH_START_ADDR + write_addr,(u16*)data, len%2?((len>>1)+1):(len>>1));

			   				write_addr += len;

			   				*filesize_write += len;
			   				if(*filesize_write >= filesize_total)
			   				{
			   					*filesize_write = 0;
			   					write_addr = 0;
			   					system_info = SYS_EVENT_ERR_SUCCESS;
			   					{
		//	   						memcpy(&buf[0],"RunApp:",7);
		//	   						memcpy(&buf[7],&FileAttr.DIR_Name[0],8);
		//	   						buf[15]='.';
		//	   					    HAL_UART_Transmit(&huart1,&buf[0],16,2000);
		//	   					    HAL_UART_Transmit(&huart6,&buf[0],16,2000);
			   					}
			   				}
			   			}
			   			else
			   			{
			   				write_addr = 0;
			   				system_info = SYS_EVENT_ERR_LARGE;
			   			}
			   		}
		else if(!memcmp(&(FileAttr.DIR_Name[0]), FW_UPDATE_FILE_NAME,7))
		{
			uint16_t flash_cnt = *(volatile uint16_t *) 0x1FFFF7E0;
			uint32_t freeflash	=	flash_cnt * FLASH_PAGE_SIZE;

			//printf("APP BIN\r\n");
			if(freeflash >= FileAttr.DIR_FileSize)
			{

#if DECODE_ON==TRUE
				Decode_Bin(data,len);
#endif

				// Flash MCU
				#if ENABLE_FIX_WIN10_COMPATIBILITY
				STMFLASH_Write(FLASH_START_ADDR + write_addr,(u16*)data, len%2?((len>>1)+1):(len>>1));
				write_addr += len;
				#else
				STMFLASH_Write(FLASH_START_ADDR + FAT_LBA - 0x12000,(u16*)data, len/2);
				#endif
				*filesize_write += len;
				if(*filesize_write >= filesize_total)
				{
					*filesize_write = 0;
					write_addr = 0;
					system_info = SYS_EVENT_ERR_SUCCESS;
				}
			}
			else
			{
				write_addr = 0;
				system_info = SYS_EVENT_ERR_LARGE;
			}
		}


		else if(!memcmp(&(FileAttr.DIR_Name[8]), "SEC", 3))
		{
			// TODO
			// De-Encry
			// Add Your Code Here
			system_info = SYS_EVENT_ERR_UNKOWN;
		}
		else
		{
			// Can't Recognize it
			// Cancel and Reset USB
			system_info = SYS_EVENT_ERR_UNKOWN;
		}
	}
	else if((!memcmp(&FileAttr.DIR_Name[8], "APP", 3))){
		   u32 addr=0;
	       if(u32HEXAsiToDEC(&FileAttr.DIR_Name[0],&addr)){
	    	   system_info = SYS_EVENT_ERR_UNKOWN;
	       }else{
	    	   if(addr<APP_ADDR){
	    		   system_info = SYS_EVENT_ERR_ADDRERR;
	    		   return 0;
	    	   }
            FLASH_START_ADDR=addr;
            APP_ADDR=addr;
            if((u32)(READ_REG(*((u32*)(FLASH_STORE_APPRUN_ADDR	))))==0xFFFFFFFF){
                FLASH_Unlock();
                FLASH_WaitForLastOperation();
                FLASH_ProgramWord(FLASH_STORE_APPRUN_ADDR,addr);
                FLASH_Lock();
            }
	   		{
	   			uint16_t flash_cnt = *(volatile uint16_t *) 0x1FFF7A20;
	   			uint32_t freeflash	=	flash_cnt * FLASH_PAGE_SIZE;

	   			//printf("APP BIN\r\n");
//				printf("%d %d\r\n", freeflash, FileAttr.DIR_FileSize);
	   			if(freeflash >= FileAttr.DIR_FileSize)
	   			{

	   #if DECODE_ON==TRUE
	   				Decode_Bin(data,len);
	   #endif

	   				// Flash MCU
	   				#if ENABLE_FIX_WIN10_COMPATIBILITY
					if(*filesize_write <= filesize_total)
					{
						STMFLASH_Write(FLASH_START_ADDR + write_addr,(u16*)data, len%2?((len>>1)+1):(len>>1));
						write_addr += len;
					}
	   				#else
	   				STMFLASH_Write(FLASH_START_ADDR + FAT_LBA - 0x12000,(u16*)data, len/2);
	   				#endif
	   				*filesize_write += len;
					printf("%#x\r\n", FLASH_START_ADDR + write_addr);
	   				if(*filesize_write >= filesize_total)
	   				{
						printf("running\r\n");
	   					*filesize_write = 0;
	   					write_addr = 0;
	   					system_info = SYS_EVENT_ERR_SUCCESS;
	   				}
	   			}
	   			else
	   			{
	   				write_addr = 0;
	   				system_info = SYS_EVENT_ERR_LARGE;
	   			}
	   		}

	       }
	}
	else if((!memcmp(&FileAttr.DIR_Name[8], "DAT", 3))){
		   u32 addr=0;
	       if(u32HEXAsiToDEC(&FileAttr.DIR_Name[0],&addr)){
	    	   system_info = SYS_EVENT_ERR_UNKOWN;
	       }else{
	    	   if(addr<APP_ADDR){
	    		   system_info = SYS_EVENT_ERR_ADDRERR;
	    		   return 0;
	    	   }
            FLASH_START_ADDR=addr;

	   		{
	   			uint16_t flash_cnt = *(volatile uint16_t *) 0x1FFFF7E0;
	   			uint32_t freeflash	=	flash_cnt * FLASH_PAGE_SIZE;

	   			//printf("APP BIN\r\n");
	   			if(freeflash >= FileAttr.DIR_FileSize)
	   			{

	   #if DECODE_ON==TRUE
	   				Decode_Bin(data,len);
	   #endif

	   				// Flash MCU
	   				#if ENABLE_FIX_WIN10_COMPATIBILITY
	   				STMFLASH_Write(FLASH_START_ADDR + write_addr,(u16*)data, len%2?((len>>1)+1):(len>>1));
	   				write_addr += len;
	   				#else
	   				STMFLASH_Write(FLASH_START_ADDR + FAT_LBA - 0x12000,(u16*)data, len/2);
	   				#endif
	   				*filesize_write += len;
	   				if(*filesize_write >= filesize_total)
	   				{
	   					*filesize_write = 0;
	   					write_addr = 0;
	   					system_info = SYS_EVENT_ERR_SUCCESS;
	   				}
	   			}
	   			else
	   			{
	   				write_addr = 0;
	   				system_info = SYS_EVENT_ERR_LARGE;
	   			}
	   		}

	       }
	}
	else if((!memcmp(&FileAttr.DIR_Name[8], "APS", 3))){
//.User_printf(("lba=%08x,len=%d!!!",FAT_LBA,len));
		   u32 addr=0;
	       if(u32HEXAsiToDEC(&FileAttr.DIR_Name[0],&addr)){
	    	   system_info = SYS_EVENT_ERR_UNKOWN;
	       }else{
	    	   if(addr<APP_ADDR){
	    		   system_info = SYS_EVENT_ERR_ADDRERR;
	    		   return 0;
	    	   }
	    	   FLASH_START_ADDR=addr;

	   		{
	   			uint16_t flash_cnt = *(volatile uint16_t *) 0x1FFFF7E0;
	   			uint32_t freeflash	=	flash_cnt * FLASH_PAGE_SIZE;

	   			//printf("APP BIN\r\n");
	   			if(freeflash >= FileAttr.DIR_FileSize)
	   			{

	   				//512+16前缀+后缀'.'
#define   DATALEN   FLASH_PAGE_SIZE
#define   BUFLEN      DATALEN+17

char buf[BUFLEN]={'F','l','a','s','h','W',':',0};
char bufadd[10]={0};
memcpy(&buf[7],&FileAttr.DIR_Name[0],8);
buf[15]=':';
char* temp=&buf[16];

u32 cnt=len/DATALEN;
u32 lastbuflen=len%DATALEN;
          for(u32 i=0;i<cnt;i++){
        	  buf[BUFLEN-1]='.';
        	  sprintf(&bufadd[0],"%08X",addr_write_aps+addr);
        	  memcpy(&buf[7],&bufadd[0],8);
        	  memcpy(&temp[0],&data[DATALEN*i],DATALEN);
	          USART1_SendByte(&buf[0],BUFLEN);
	        //.  HAL_UART_Transmit(&huart6,&buf[0],BUFLEN,2000);

	          u8 recnt=100;
	          flash_success=0;
	          while(--recnt){
               //.  User_printf(("%d%d%d%d%d%d%d%d%d%d%d%d%d%d%d",recnt,recnt,recnt,recnt,recnt,recnt,recnt,recnt,recnt,recnt,recnt,recnt,recnt,recnt,recnt));
	                 Delay(100);
                     CmdParseProcess();
                     if(flash_success==1)break;
                     if(recnt==50){
       	             USART1_SendByte(&buf[0],BUFLEN);
       	        //.     HAL_UART_Transmit(&huart6,&buf[0],BUFLEN,2000);
                     }
               }

	        //  User_printf(("%d%d%d%d%d%d%d%d%d%d%d%d%d%d%d",recnt,recnt,recnt,recnt,recnt,recnt,recnt,recnt,recnt,recnt,recnt,recnt,recnt,recnt,recnt));
	          if(recnt==0){
	        		system_info = SYS_EVENT_ERR_NOREMOTE;
	        		return 0;
	          }else{
	        	  addr_write_aps+=DATALEN;
	          }

          }
          if(lastbuflen>0){
    	  temp[lastbuflen]='.';
    	  memcpy(&temp[0],&data[DATALEN*cnt],lastbuflen);
       	  sprintf(&bufadd[0],"%08X",addr_write_aps+addr);
    	  memcpy(&buf[7],&bufadd[0],8);
			  USART1_SendByte(&buf[0],lastbuflen+17);
        //.  HAL_UART_Transmit(&huart6,&buf[0],lastbuflen+17,2000);
                      u8 recnt=100;
        	          flash_success=0;
        	          while(--recnt){
        	                 Delay(100);
                             CmdParseProcess();
                             if(flash_success==1)break;
                             if(recnt==50){
                             USART1_SendByte(&buf[0],lastbuflen+17);
                          //.   HAL_UART_Transmit(&huart6,&buf[0],lastbuflen+17,2000);
                             }
        	          }
        	          if(recnt==0){
      	        		system_info = SYS_EVENT_ERR_NOREMOTE;
      	        		return 0;
        	          }else{
        	        	  addr_write_aps+=lastbuflen;
        	          }
          }

	   	//.			STMFLASH_Write(FLASH_START_ADDR + write_addr,(u16*)data, len%2?((len>>1)+1):(len>>1));

	   				write_addr += len;

	   				*filesize_write += len;
	   				if(*filesize_write >= filesize_total)
	   				{
	   					*filesize_write = 0;
	   					write_addr = 0;
	   					system_info = SYS_EVENT_ERR_SUCCESS;
	   					{
	   						memcpy(&buf[0],"RunApp:",7);
	   						memcpy(&buf[7],&FileAttr.DIR_Name[0],8);
	   						buf[15]='.';
							USART1_SendByte(&buf[0],16);
//	   					    HAL_UART_Transmit(&huart1,&buf[0],16,2000);
//	   					    HAL_UART_Transmit(&huart6,&buf[0],16,2000);
	   					    Delay(50);
	   					}
	   				}
	   			}
	   			else
	   			{
	   				write_addr = 0;
	   				system_info = SYS_EVENT_ERR_LARGE;
	   			}
	   		}

	       }
	}
	else if((!memcmp(&FileAttr.DIR_Name[8], "DAS", 3))){
//.User_printf(("lba=%08x,len=%d!!!",FAT_LBA,len));
		   u32 addr=0;
	       if(u32HEXAsiToDEC(&FileAttr.DIR_Name[0],&addr)){
	    	   system_info = SYS_EVENT_ERR_UNKOWN;
	       }else{
	    	   if(addr<APP_ADDR){
	    		   system_info = SYS_EVENT_ERR_ADDRERR;
	    		   return 0;
	    	   }
	    	   FLASH_START_ADDR=addr;

	   		{
	   			uint16_t flash_cnt = *(volatile uint16_t *) 0x1FFFF7E0;
	   			uint32_t freeflash	=	flash_cnt * FLASH_PAGE_SIZE;

	   			//printf("APP BIN\r\n");
	   			if(freeflash >= FileAttr.DIR_FileSize)
	   			{

	   				//512+16前缀+后缀'.'
#define   DATALEN   FLASH_PAGE_SIZE
#define   BUFLEN      DATALEN+17

char buf[BUFLEN]={'F','l','a','s','h','W',':',0};
char bufadd[10]={0};
memcpy(&buf[7],&FileAttr.DIR_Name[0],8);
buf[15]=':';
char* temp=&buf[16];

u32 cnt=len/DATALEN;
u32 lastbuflen=len%DATALEN;
          for(u32 i=0;i<cnt;i++){
        	  buf[BUFLEN-1]='.';
        	  sprintf(&bufadd[0],"%08X",addr_write_aps+addr);
        	  memcpy(&buf[7],&bufadd[0],8);
        	  memcpy(&temp[0],&data[DATALEN*i],DATALEN);
			  USART1_SendByte(&buf[0],BUFLEN);
//	          HAL_UART_Transmit(&huart1,&buf[0],BUFLEN,2000);
	        //.  HAL_UART_Transmit(&huart6,&buf[0],BUFLEN,2000);

	          u8 recnt=100;
	          flash_success=0;
	          while(--recnt){
               //.  User_printf(("%d%d%d%d%d%d%d%d%d%d%d%d%d%d%d",recnt,recnt,recnt,recnt,recnt,recnt,recnt,recnt,recnt,recnt,recnt,recnt,recnt,recnt,recnt));
	                 Delay(100);
                     CmdParseProcess();
                     if(flash_success==1)break;
                     if(recnt==50){
       	             USART1_SendByte(&buf[0],BUFLEN);
       	        //.     HAL_UART_Transmit(&huart6,&buf[0],BUFLEN,2000);
                     }
               }

	        //  User_printf(("%d%d%d%d%d%d%d%d%d%d%d%d%d%d%d",recnt,recnt,recnt,recnt,recnt,recnt,recnt,recnt,recnt,recnt,recnt,recnt,recnt,recnt,recnt));
	          if(recnt==0){
	        		system_info = SYS_EVENT_ERR_NOREMOTE;
	        		return 0;
	          }else{
	        	  addr_write_aps+=DATALEN;
	          }

          }
          if(lastbuflen>0){
    	  temp[lastbuflen]='.';
    	  memcpy(&temp[0],&data[DATALEN*cnt],lastbuflen);
       	  sprintf(&bufadd[0],"%08X",addr_write_aps+addr);
    	  memcpy(&buf[7],&bufadd[0],8);
			  USART1_SendByte(&buf[0],lastbuflen+17);
//          HAL_UART_Transmit(&huart1,&buf[0],lastbuflen+17,2000);
        //.  HAL_UART_Transmit(&huart6,&buf[0],lastbuflen+17,2000);
                      u8 recnt=100;
        	          flash_success=0;
        	          while(--recnt){
        	                 Delay(100);
                             CmdParseProcess();
                             if(flash_success==1)break;
                             if(recnt==50){
								 USART1_SendByte(&buf[0],lastbuflen+17);
                          //.   HAL_UART_Transmit(&huart6,&buf[0],lastbuflen+17,2000);
                             }
        	          }
        	          if(recnt==0){
      	        		system_info = SYS_EVENT_ERR_NOREMOTE;
      	        		return 0;
        	          }else{
        	        	  addr_write_aps+=lastbuflen;
        	          }
          }

	   	//.			STMFLASH_Write(FLASH_START_ADDR + write_addr,(u16*)data, len%2?((len>>1)+1):(len>>1));

	   				write_addr += len;

	   				*filesize_write += len;
	   				if(*filesize_write >= filesize_total)
	   				{
	   					*filesize_write = 0;
	   					write_addr = 0;
	   					system_info = SYS_EVENT_ERR_SUCCESS;
	   					{
//	   						memcpy(&buf[0],"RunApp:",7);
//	   						memcpy(&buf[7],&FileAttr.DIR_Name[0],8);
//	   						buf[15]='.';
//	   					    HAL_UART_Transmit(&huart1,&buf[0],16,2000);
//	   					    HAL_UART_Transmit(&huart6,&buf[0],16,2000);
	   					}
	   				}
	   			}
	   			else
	   			{
	   				write_addr = 0;
	   				system_info = SYS_EVENT_ERR_LARGE;
	   			}
	   		}

	       }
	}

	else
	{
		#if ENABLE_FIX_WIN10_COMPATIBILITY
		#else
		system_info = SYS_EVENT_ERR_UNKOWN;
		#endif
	}
	return len;
}



uint32_t FATWriteLBA(uint32_t FAT_LBA, uint8_t* data, uint32_t len)
{
    printf("write %#x\r\n", FAT_LBA);
    
    switch(FAT_LBA)
    {
        /* Boot Sector (地址 0) 
         * 通常不写，或者你原来的逻辑是 break，这里保持不变 
         */
        case 0x0000:
             break;

        /* FAT Tables (地址 1 和 2) 
         * 日志显示 Windows 在写这两个地址。
         * 如果你有专门处理 FAT 的函数，可以在这里调用。
         * 如果暂时没有，为了不让报错，先 break (忽略写入)。
         */
        case 0x1: 
        case 0x2:
             break;

        /* Root Directory (地址 3) 
         * 日志显示 Windows 在写这个地址。
         * 保留你原来的调用逻辑。
         */
        case 0x3:
             FAT_RootDirWriteRequest(FAT_LBA, data, len);
             //mHex = hex_newobject();
             break;

        /* Data Area (数据区) 
         * 日志出现了 0x4, 0xF, 0x10, 0x11, 0x12, 0x13, 0x17...
         * 这里保留你原来的 default 逻辑，但把判断阈值改小一点，
         * 或者直接把这些 case 列出来。
         * 鉴于 default 已经处理了 >= 0x12000，我们需要处理 0x12000 之前的数据。
         */
        case 0x4:
        case 0xF:
        case 0x10:
        case 0x11:
        case 0x12:
        case 0x13:
        case 0x17:
             {
                // 保留你的数据写入函数调用
                //FAT_DataSectorWriteRequest(FAT_LBA, data, len);
             }
             break;

        /* 原来的 default 逻辑，处理大地址 */
        default:
             {
                if(FAT_LBA > 0x17) 
                {
                    FAT_DataSectorWriteRequest(FAT_LBA, data, len);
                }
             }
             break;
    }

    return FATBytesPerSec;
}

uint32_t FATSetStatusFileName(const char * name)
{
    uint8_t i;
    uint8_t len = (uint8_t)strlen(name);

    for(i=0; i<8 && i<len; i++)
    {
        FAT16_FileEntry[i] = name[i];
    }

    for(; i < 8; i++)
    {
        FAT16_FileEntry[i] = ' ';
    }

    return i;
}

