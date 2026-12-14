/*************************************************************************************
# Released under MIT License

Copyright (c) 2020 SF Yip (yipxxx@gmail.com)

Permission is hereby granted, free of charge, to any person obtaining a copy of this software and associated documentation files (the "Software"), to deal in the Software without restriction, including without limitation the rights to use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies of the Software, and to permit persons to whom the Software is furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
**************************************************************************************/

#include <stdint.h>
#include <string.h>

#include "APP.h"
//#include "btldr_config.h"
#include "fat32.h"
#include "stmflash.h"

//-------------------------------------------------------

#ifndef MIN
  #define MIN(a,b) (((a)<(b))?(a):(b))
#endif

//-------------------------------------------------------

#define FAT32_SECTOR_SIZE           512

#define FAT32_ATTR_READ_ONLY        0x01
#define FAT32_ATTR_HIDDEN           0x02
#define FAT32_ATTR_SYSTEM           0x04
#define FAT32_ATTR_VOLUME_ID        0x08
#define FAT32_ATTR_DIRECTORY        0x10
#define FAT32_ATTR_ARCHIVE          0x20
#define FAT32_ATTR_LONG_NAME        (FAT32_ATTR_READ_ONLY | FAT32_ATTR_HIDDEN | FAT32_ATTR_SYSTEM | FAT32_ATTR_VOLUME_ID)

#define FAT32_MAKE_DATE(dd, mm, yyyy)   (uint16_t)( ( (((yyyy)-1980) & 0x7F)  << 9) | (((mm) & 0x0F) << 5) | ((dd) & 0x1F) )
#define FAT32_MAKE_TIME(hh,mm)          (uint16_t)(( ((hh) & 0x1F)<< 11) | (((mm) & 0x3F) << 5))

//-------------------------------------------------------

typedef __packed struct 
{
    uint8_t BS_jmpBoot[3];			//跳转指令
    uint8_t BS_OEMName[8];			//OEM名称
    uint16_t BPB_BytsPerSec;		//每扇区字数
    uint8_t BPB_SecPerClus;			//每簇扇区数
    uint16_t BPB_RsvdSecCnt;		//保留扇区数
    uint8_t BPB_NumFATs;			//FAT个数
    uint16_t BPB_RootEntCnt;		//根目录项数（FAT32已无该限制）
    uint16_t BPB_TotSec16;			//扇区总数（小于32M使用）
    uint8_t BPB_Media;				//存储介质描述
    uint16_t BPB_FATSz16;			//每FAT表占用扇区数 （小于32M使用）
    uint16_t BPB_SecPerTrk;			//逻辑每磁道扇区数
    uint16_t BPB_NumHeads;			//逻辑磁头数
    uint32_t BPB_HiddSec;			//系统隐含扇区数
    uint32_t BPB_TotSec32;			//扇区总数（大于32M使用）
    
    // FAT32 Structure
    uint32_t BPB_FATSz32;			//每FAT表扇区数（大于32M使用）
    uint16_t BPB_ExtFlags;			//标记
    uint16_t BPB_FSVer;				//版本（通常为0）
    uint32_t BPB_RootClus;			//根目录起始簇
    uint16_t BPB_FSInfo;			//Boot占用扇区数
    uint16_t BPB_BkBootSec;			//备份引导扇区位置
    uint8_t BS_Reserved[12];		//保留
    uint8_t BS_DrvNum;				//
    uint8_t BS_Reserved1;			//保留
    uint8_t BS_BootSig;				//扩展引导标记
    uint32_t BS_VolID;				//序列号
    uint8_t BS_VolLab[11];			//卷标
    uint8_t BS_FilSysType[8];		//文件系统
}fat32_bpb_t;

typedef __packed struct 
{
    uint32_t FSI_LeadSig;			//值为0x41615252，这个标记用来表示该扇区为FSInfo扇区
    uint8_t FSI_Reserved1[480];		//保留，FAT32格式化时应将此区域全部设置为0
    uint32_t FSI_StrucSig;			//值为0x61417272，这个标记用来表明扇区已被使用
    uint32_t FSI_Free_Count;		//保存最新的剩余簇数量，如果为0xFFFFFFFF表示剩余簇未知，需要重新计算
    uint32_t FSI_Nxt_Free;			//该值指示从哪里开始寻找剩余簇，通常设定为驱动程序最后分配出去的簇号
    uint8_t FSI_Reserved2[12];		//保留
    uint32_t FSI_TrailSig;			//值为0xAA550000，标记扇区结束
}fat32_fsinfo_t;

typedef __packed struct 
{
    uint8_t DIR_Name[11];			//短文件名
    uint8_t DIR_Attr;				//文件属性 
									/*0x01：ATTR_READ_ONLY（只读）
									  0x02：ATTR_HIDDEN（隐藏）
									  0x04：ATTR_SYSTEM（系统）
									  0x08：ATTR_VOLUME_ID（卷标）
									  0x10：ATTR_DIRECTORY（目录）
									  0x20：ATTR_ARCHIVE（存档*/
    uint8_t DIR_NTRes;				//SFN信息
									/*0x18，文件名和扩展名都小写
									  0x10，文件名大写而扩展名小写
									  0x08，文件名小写而扩展名大写
									  0x00，文件名和扩展名都大写*/
									  
    uint8_t DIR_CrtTimeTenth;		//文件创建时间，精确到10ms的值，默认0x00
    
    uint16_t DIR_CrtTime;			//文件创建时间 FAT32_MAKE_TIME(hh,mm)
    uint16_t DIR_CrtDate;			//文件创建日期 FAT32_MAKE_DATE(dd, mm, yyyy)
    uint16_t DIR_LstAccDate;		//最后访问日期 FAT32_MAKE_DATE(dd, mm, yyyy)
    uint16_t DIR_FstClusHI;			//文件起始簇号的高16位
    uint16_t DIR_WrtTime;			//文件最近修改时间 FAT32_MAKE_TIME(hh,mm)
    uint16_t DIR_WrtDate;			//文件最近修改日期 FAT32_MAKE_DATE(dd, mm, yyyy)
    uint16_t DIR_FstClusLO;			//文件起始簇号的低16位
    uint32_t DIR_FileSize;			//文件大小（单位：字节）
}fat32_dir_entry_t;

//-------------------------------------------------------
uint8_t FAT32_ReadyFileName[FATFileNameSize]=
{
    'R','E','A','D','Y',' ',' ',' ','T','X','T'    /*00-10 - Short File Name */
};
//
typedef struct
{
    uint32_t begin;
    uint32_t end;
}fat32_range_t;

#define FAT32_DIR_ENTRY_ADDR         0x00400000

static fat32_range_t fw_addr_range = {0x00400600, (0x00400600 + APP_SIZE32)};

//-------------------------------------------------------
uint32_t Addroffset;
#define FAT32_MBR_HARDCODE  1u

#if (FAT32_MBR_HARDCODE > 0u)
static const uint8_t FAT32_MBR_DATA0[] = {
    0xEB, 0xFE, 0x90, 0x4D, 0x53, 0x44, 0x4F, 0x53, 0x35, 0x2E, 0x30, 0x00, 0x02, 0x01, 0x7C, 0x11,
    0x02, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x3F, 0x00, 0xFF, 0x00, 0x3F, 0x00, 0x00, 0x00,
    0xC1, 0xC0, 0x03, 0x00, 0x42, 0x07, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00,
    0x01, 0x00, 0x06, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x80, 0x00, 0x29, 0xB0, 0x49, 0x90, 0x02, 0x4E, 0x4F, 0x20, 0x4E, 0x41, 0x4D, 0x45, 0x20, 0x20,
    0x20, 0x20, 0x46, 0x41, 0x54, 0x33, 0x32, 0x20, 0x20, 0x20};
#endif
  
// Addr: 0x0000 and 0x0C00
static void _fat32_read_bpb(uint8_t *b)
{
#if (FAT32_MBR_HARDCODE > 0u)
    memcpy(b, FAT32_MBR_DATA0, sizeof(FAT32_MBR_DATA0));
    memset(b + sizeof(FAT32_MBR_DATA0), 0x00, FAT32_SECTOR_SIZE - sizeof(FAT32_MBR_DATA0) - 2);
    b[510] = 0x55;
    b[511] = 0xAA;
#else
    fat32_bpb_t *bpb = (fat32_bpb_t*)b;
    memset(b, 0, FAT32_SECTOR_SIZE);
    
    bpb->BS_jmpBoot[0] = 0xEB; bpb->BS_jmpBoot[1] = 0xFE; bpb->BS_jmpBoot[2] = 0x90;
    memcpy(bpb->BS_OEMName, "MSDOS5.0", 8);
    bpb->BPB_BytsPerSec = 512;  // 00 02
    bpb->BPB_SecPerClus = 1;
    bpb->BPB_RsvdSecCnt = 0x117C;   //2238KB
    bpb->BPB_NumFATs = 2;
    //bpb->BPB_RootEntCnt = 0x0000;
    //bpb->BPB_TotSec16 = 0x0000;
    bpb->BPB_Media = 0xF8;
    //bpb->BPB_FATSz16 = 0x0000;
    bpb->BPB_SecPerTrk = 0x003F;
    bpb->BPB_NumHeads = 0x00FF;
    bpb->BPB_HiddSec = 0x0000003F;
    bpb->BPB_TotSec32 = 0x0003C0C1;     //120MB
    
    // FAT32 Structure
    bpb->BPB_FATSz32 = 0x00000742;
    bpb->BPB_ExtFlags = 0x0000;
    bpb->BPB_FSVer = 0x0000;
    bpb->BPB_RootClus = 0x00000002;
    bpb->BPB_FSInfo = 0x0001;
    bpb->BPB_BkBootSec = 0x0006;
    //bpb->BS_Reserved[12];
    bpb->BS_DrvNum = 0x80;
    //bpb->BS_Reserved1;
    bpb->BS_BootSig = 0x29;
    bpb->BS_VolID = 0x94B11E23;
    memcpy(bpb->BS_VolLab, "NO NAME    ", 11);
    memcpy(bpb->BS_FilSysType, "FAT32   ", 8);
    
    b[510] = 0x55;
    b[511] = 0xAA;
#endif
}

// Addr: 0x0000_0200 and 0x0000_0E00
static void _fat32_read_fsinfo(uint8_t *b)
{
    fat32_fsinfo_t *fsinfo = (fat32_fsinfo_t*)b;
    memset(b, 0, FAT32_SECTOR_SIZE);
    fsinfo->FSI_LeadSig = 0x41615252;
    fsinfo->FSI_StrucSig = 0x61417272;
    fsinfo->FSI_Free_Count = 0x000398BE; //0xFFFFFFFF;
    fsinfo->FSI_Nxt_Free = 0x00000805;
    b[510] = 0x55;
    b[511] = 0xAA;
}

// Addr: 0x0000_0400 and 0x0000_1000
static void _fat32_read_fsinfo2(uint8_t *b)
{
    memset(b, 0, FAT32_SECTOR_SIZE);
    b[510] = 0x55;
    b[511] = 0xAA;
}

// Addr: 0x0000_1800
// An operating system is missing.... BS_jmpBoot[1] = 0xFE (jmp $)
// No need to gen bootcode

// FAT32 table
// Addr: 0x0022_F800 - 0x0023_1814
// Addr: 0x0031_7C00 - 0x0031_9C14
static void _fat32_read_fat_table(uint8_t *b, uint32_t addr)
{
    uint32_t s_offset = (addr - 0x22F800) >> 2;
    uint32_t *b32 = (uint32_t*)b;
    uint32_t i;
    
    if(addr == 0x22F800)    // FAT table start
    {
        // 1MB
        b32[0] = 0x0FFFFFF8;
        b32[1] = 0xFFFFFFFF;
        b32[2] = 0x0FFFFFFF;
        b32[3] = 0x0FFFFFFF;
        b32[4] = 0x0FFFFFFF;
        
        for(i=5; i<128; i++)
        {
            b32[i] = s_offset + i +1;
        }
    }
    else if(addr == 0x231800)    // FAT table end
    {
        for(i=0; i<4; i++)
        {
            b32[i] = s_offset + i +1;
        }
        b32[4] = 0x0FFFFFFF;
        for(i=5; i<128; i++)
        {
            b32[i] = 0x00000000;
        }
    }
    else
    {
        for(i=0; i<128; i++)
        {
            b32[i] = s_offset + i +1;
        }
    }
}

// Addr: 0x0040_0000
static void _fat32_read_dir_entry(uint8_t *b)
{

    fat32_dir_entry_t *dir = (fat32_dir_entry_t*)b;
    memset(b, 0, FAT32_SECTOR_SIZE);
    
    memcpy(dir->DIR_Name, "BOOTLOADER ", 11);
    dir->DIR_Attr = FAT32_ATTR_VOLUME_ID;
    dir->DIR_NTRes = 0x00;
    dir->DIR_CrtTimeTenth = 0x00;
    dir->DIR_CrtTime = 0x0000;
    dir->DIR_CrtDate = 0x0000;
    dir->DIR_LstAccDate = 0x0000;
    dir->DIR_FstClusHI = 0x0000;
    dir->DIR_WrtTime = FAT32_MAKE_TIME(0,0);
    dir->DIR_WrtDate = FAT32_MAKE_DATE(28,04,2020);
    dir->DIR_FstClusLO = 0x0000;
    dir->DIR_FileSize = 0x00000000;
    
    ++dir;
    
////    memcpy(dir->DIR_Name, "FIRMWAREBIN", 11);
//	memcpy(dir->DIR_Name, "READY   TXT", 11);
//    dir->DIR_Attr = FAT32_ATTR_ARCHIVE;
////    dir->DIR_NTRes = 0x18;
//	dir->DIR_NTRes = 0x10;
//    dir->DIR_CrtTimeTenth = 0x00;
//    dir->DIR_CrtTime = FAT32_MAKE_TIME(0,0);
//    dir->DIR_CrtDate = FAT32_MAKE_DATE(28,04,2020);
//    dir->DIR_LstAccDate = FAT32_MAKE_DATE(28,04,2020);
//    dir->DIR_FstClusHI = 0x0000;
//    dir->DIR_WrtTime = FAT32_MAKE_TIME(0,0);
//    dir->DIR_WrtDate = FAT32_MAKE_DATE(28,04,2020);
//    dir->DIR_FstClusLO = 0x0005;
//    dir->DIR_FileSize = APP_SIZE32;
	
	memcpy(dir->DIR_Name, FAT32_ReadyFileName, 11);
    dir->DIR_Attr = FAT32_ATTR_ARCHIVE;
//    dir->DIR_NTRes = 0x18;
	dir->DIR_NTRes = 0x10;
    dir->DIR_CrtTimeTenth = 0x00;
    dir->DIR_CrtTime = FAT32_MAKE_TIME(0,0);
    dir->DIR_CrtDate = FAT32_MAKE_DATE(28,04,2020);
    dir->DIR_LstAccDate = FAT32_MAKE_DATE(28,04,2020);
    dir->DIR_FstClusHI = 0x0000;
    dir->DIR_WrtTime = FAT32_MAKE_TIME(0,0);
    dir->DIR_WrtDate = FAT32_MAKE_DATE(28,04,2020);
    dir->DIR_FstClusLO = 0x0005;
    dir->DIR_FileSize = APP_SIZE32;
}

// Addr : 0x0040_0600
static void _fat32_read_firmware(uint8_t *b, uint32_t addr)
{
#if (CONFIG_READ_FLASH > 0u)
    uint32_t offset = addr - fw_addr_range.begin;
    uint32_t addr_end = MIN(offset + FAT32_SECTOR_SIZE, APP_SIZE32);
    int32_t total_size = addr_end - offset;
    
    memcpy(b, (void*)(APP_ADDR32 + offset), total_size);
#else
    memset(b, 0x00, FAT32_SECTOR_SIZE);
#endif
}
uint32_t Block_Cnt;
u8 Clear_Flag;
uint16_t RAddrCnt=0;
uint8_t ErrData_Flag,WComplete_Flag;
uint32_t AddrData[2048];
static bool _fat32_write_firmware(const uint8_t *b, uint32_t addr)
{
    bool return_status = true;
  
    HAL_StatusTypeDef status;
    
    HAL_FLASH_Unlock();
    
    uint32_t offset = addr - fw_addr_range.begin;
    uint32_t phy_addr = APP_ADDR32 + offset+Addroffset;
    uint32_t prog_size = MIN(FAT32_SECTOR_SIZE, fw_addr_range.end - fw_addr_range.begin);
  
    if(prog_size & 0x03)
    {
        prog_size += 4;
    }
  
    if((addr == fw_addr_range.begin) && (!Clear_Flag))
    {
        // Erase the APPCODE area
        uint32_t PageError = 0;
        FLASH_EraseInitTypeDef eraseinitstruct;
        
        eraseinitstruct.TypeErase = FLASH_TYPEERASE_PAGES;
        eraseinitstruct.PageAddress = APP_ADDR32+Addroffset;
        eraseinitstruct.NbPages = (APP_SIZE32-Addroffset) / DEV_ERASE_PAGE_SIZE;
        status = HAL_FLASHEx_Erase(&eraseinitstruct, &PageError);
        Clear_Flag = 1;
        if(status != HAL_OK)
        {
            return_status = false;
            goto EXIT;
        }
    }
    
    
    if((phy_addr >= APP_ADDR32+Addroffset) && (phy_addr < (APP_ADDR32 + APP_SIZE32)) )
    {
        uint32_t i = 0,k = 0;
		      
		for(k=0;k<prog_size;k++)
		{
			if(*((u32*)b+k) == 0xF1C0C0F7)
			{
				Block_Cnt++;
			}
		}
		WComplete_Flag =1;
        for(i=0; i<prog_size; i+=4)
        {
            const uint8_t *wbuf = b + i;			
			if((Block_Cnt >= prog_size/4)&&(phy_addr==APP_ADDR32))
			{
//				if( ((*(u32*)wbuf ==0xF1C0C0F7) && (*((u32*)wbuf+4) ==0xF1C0C0F7) && (*((u32*)wbuf+8) ==0xF1C0C0F7)) || ((*((u32*)wbuf-4) ==0xF1C0C0F7) && (*((u32*)wbuf) ==0xF1C0C0F7) && (*((u32*)wbuf+4) ==0xF1C0C0F7))
//				|| ((*((u32*)wbuf-8) ==0xF1C0C0F7) && (*((u32*)wbuf-4) ==0xF1C0C0F7) && (*((u32*)wbuf) ==0xF1C0C0F7)) )
//				{
//					i+=8;
//				}
//				else
//				{
//					Block_Cnt = 0;
//					status = HAL_FLASH_Program(FLASH_TYPEPROGRAM_WORD, phy_addr + i, *((uint32_t*)wbuf));
//				}
				ErrData_Flag++;
				Block_Cnt = 0;
				if(RAddrCnt == sizeof(AddrData)/4)
				{
					RAddrCnt = 0;
					goto EXIT;
				}
				if(AddrData[RAddrCnt] != phy_addr)
				{
					AddrData[RAddrCnt] = phy_addr;
					RAddrCnt++;
				}
				goto EXIT;
			}
			else
			{
				if(WComplete_Flag)
				{
					for(k=0;k<RAddrCnt;k++)
					{
						if(AddrData[k] == phy_addr)
						{
							AddrData[k] = 0;
							WComplete_Flag = 0;
							ErrData_Flag--;
						}
					}
				}
				Block_Cnt = 0;
				status = HAL_FLASH_Program(FLASH_TYPEPROGRAM_WORD, phy_addr + i, *((uint32_t*)wbuf));				
			}
			if(status != HAL_OK)
			{
				return_status = false;
				goto EXIT;
			}
        }
    }
    
    //if(addr == (fw_addr_range.end - FAT32_SECTOR_SIZE))
    //{
      // DownloadComplete();
    //  return_status = true;
    //}
EXIT:
    HAL_FLASH_Lock();
    return return_status;
}

//-------------------------------------------------------

// sector size should be 512 byte

bool fat32_read(uint8_t *b, uint32_t addr)
{
    if(addr & (FAT32_SECTOR_SIZE - 1))      // if not align ?
    {
        return false;
    }
    
    if(addr == 0x0000 || addr == 0x0C00)
    {
        _fat32_read_bpb(b);
    }
    else if(addr == 0x0200 || addr == 0x0E00)
    {
        _fat32_read_fsinfo(b);
    }
    else if(addr == 0x0400 || addr == 0x1000)
    {
        _fat32_read_fsinfo2(b);
    }
    else if((addr >= 0x22F800 && addr < 0x231A00) || (addr >= 0x317C00 && addr < 0x319E00))
    {
        _fat32_read_fat_table(b, addr);
    }
    else if(addr == FAT32_DIR_ENTRY_ADDR)
    {
        _fat32_read_dir_entry(b);
    }
    else if(addr >= fw_addr_range.begin && addr < fw_addr_range.end)
    {
        _fat32_read_firmware(b, addr);
    }
    else
    {
        memset(b, 0x00, FAT32_SECTOR_SIZE);
    }
    
    return true;
}
uint8_t Delay_Flag;
uint32_t FAT32_DataSectorWriteRequest(uint32_t addr,uint8_t* b)
{
	#if ENABLE_FIX_WIN10_COMPATIBILITY
	static uint32_t write_addr = 0x0,FileSize;
	#endif
	uint16_t Writecnt;
	int32_t filesize_total = (int32_t)FileAttr.DIR_FileSize;
	int32_t* filesize_write = (int32_t*)&(FileAttr.DIR_WriteTime);
	if(!memcmp(&FileAttr.DIR_Name[8], "BIN", 3))
	{
		addr = APP_ADDR;
		if(!memcmp(&(FileAttr.DIR_Name[0]), FW_UPDATE_FILE_NAME2, 8))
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

				u32 cnt=STORAGE_BLK_SIZ32/DATALEN;
				u32 lastbuflen=STORAGE_BLK_SIZ32%DATALEN;
				for(u32 i=0;i<cnt;i++)
				{
					buf[BUFLEN-1]='.';
					sprintf(&bufadd[0],"%08X",addr_write_aps+APP_ADDR);
					memcpy(&buf[7],&bufadd[0],8);
					memcpy(&temp[0],&b[DATALEN*i],DATALEN);
					HAL_UART_Transmit(&huart1,&buf[0],BUFLEN,2000);
					//.  HAL_UART_Transmit(&huart6,&buf[0],BUFLEN,2000);

					u8 recnt=100;
					flash_success=0;
					while(--recnt)
					{
					   //.  User_printf(("%d%d%d%d%d%d%d%d%d%d%d%d%d%d%d",recnt,recnt,recnt,recnt,recnt,recnt,recnt,recnt,recnt,recnt,recnt,recnt,recnt,recnt,recnt));
						delay_ms(100);
						CmdParseProcess();
						if(flash_success==1)break;
						if(recnt==50)
						{
							HAL_UART_Transmit(&huart1,&buf[0],BUFLEN,2000);
						//.     HAL_UART_Transmit(&huart6,&buf[0],BUFLEN,2000);
						}
					}

					//  User_printf(("%d%d%d%d%d%d%d%d%d%d%d%d%d%d%d",recnt,recnt,recnt,recnt,recnt,recnt,recnt,recnt,recnt,recnt,recnt,recnt,recnt,recnt,recnt));
					if(recnt==0)
					{
						system_info = SYS_EVENT_ERR_NOREMOTE;
						return 0;
					}
					else
					{
						addr_write_aps+=DATALEN;
					}
				}
				
				if(lastbuflen>0)
				{
					temp[lastbuflen]='.';
					memcpy(&temp[0],&b[DATALEN*cnt],lastbuflen);
					sprintf(&bufadd[0],"%08X",addr_write_aps+APP_ADDR);
					memcpy(&buf[7],&bufadd[0],8);
					HAL_UART_Transmit(&huart1,&buf[0],lastbuflen+17,2000);
					//.  HAL_UART_Transmit(&huart6,&buf[0],lastbuflen+17,2000);
					u8 recnt=100;
					flash_success=0;
					while(--recnt)
					{
						delay_ms(100);
						CmdParseProcess();
						if(flash_success==1)break;
						if(recnt==50)
						{
							HAL_UART_Transmit(&huart1,&buf[0],lastbuflen+17,2000);
								  //.   HAL_UART_Transmit(&huart6,&buf[0],lastbuflen+17,2000);
						}
					}
					if(recnt==0)
					{
						system_info = SYS_EVENT_ERR_NOREMOTE;
						return 0;
					}
					else
					{
						addr_write_aps+=lastbuflen;
					}
				}

				//.			STMFLASH_Write(FLASH_START_ADDR + write_addr,(u16*)b, len%2?((len>>1)+1):(len>>1
//					_fat32_write_firmware(b, addr);
				Writecnt++;
				write_addr += STORAGE_BLK_SIZ32;

				*filesize_write += STORAGE_BLK_SIZ32;
				if(*filesize_write >= filesize_total)
				{
					if((Writecnt-1)*STORAGE_BLK_SIZ32 <=  FileAttr.DIR_FileSize)
					{
						Delay_Flag = 0;
					}
					else
					{
						Delay_Flag = 1;
					}
					Writecnt = 0;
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
				Decode_Bin(b,STORAGE_BLK_SIZ32);
				#endif

				// Flash MCU
				#if ENABLE_FIX_WIN10_COMPATIBILITY
//					STMFLASH_Write(FLASH_START_ADDR + write_addr,(u16*)b, STORAGE_BLK_SIZ32%2?((STORAGE_BLK_SIZ32>>1)+1):(STORAGE_BLK_SIZ32>>1));
				_fat32_write_firmware(b, addr);
				Writecnt++;
				write_addr += STORAGE_BLK_SIZ32;
				#else
				STMFLASH_Write(FLASH_START_ADDR + FAT_LBA - 0x12000,(u16*)b, len/2);
				#endif
				*filesize_write += STORAGE_BLK_SIZ32;
				if(*filesize_write >= filesize_total)
				{
					if((Writecnt-1)*STORAGE_BLK_SIZ32 <=  FileAttr.DIR_FileSize)
					{
						Delay_Flag = 0;
					}
					else
					{
						Delay_Flag = 1;
					}
					Writecnt = 0;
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
	else if((!memcmp(&FileAttr.DIR_Name[8], "APP", 3)))
	{
		u32 fataddr=0;
		if(u32HEXAsiToDEC(&FileAttr.DIR_Name[0],&fataddr))
		{
			system_info = SYS_EVENT_ERR_UNKOWN;
		}
		else
		{
			if(fataddr<APP_ADDR)
			{
				system_info = SYS_EVENT_ERR_ADDRERR;
				return 0;
			}
			FLASH_START_ADDR=fataddr;
			APP_ADDR=fataddr;
			if((u32)(READ_REG(*((u32*)(FLASH_STORE_APPRUN_ADDR	))))==0xFFFFFFFF)
			{
				HAL_FLASH_Unlock();
				FLASH_WaitForLastOperation((uint32_t)50000);
				HAL_FLASH_Program(FLASH_TYPEPROGRAM_WORD,(FLASH_STORE_APPRUN_ADDR),fataddr);
				HAL_FLASH_Lock();
			}
			{
				uint16_t flash_cnt = *(volatile uint16_t *) 0x1FFFF7E0;
				uint32_t freeflash	=	flash_cnt * FLASH_PAGE_SIZE;

				//printf("APP BIN\r\n");
				if(freeflash >= FileAttr.DIR_FileSize)
				{
					#if DECODE_ON==TRUE
					Decode_Bin(b,STORAGE_BLK_SIZ32);
					#endif

					// Flash MCU
					#if ENABLE_FIX_WIN10_COMPATIBILITY
//						STMFLASH_Write(FLASH_START_ADDR + write_addr,(u16*)STORAGE_BLK_SIZ32, STORAGE_BLK_SIZ32%2?((STORAGE_BLK_SIZ32>>1)+1):(STORAGE_BLK_SIZ32>>1));
					_fat32_write_firmware(b, addr);
					write_addr += STORAGE_BLK_SIZ32;
					Writecnt++;
					#else
					STMFLASH_Write(FLASH_START_ADDR + FAT_LBA - 0x12000,(u16*)b, len/2);
					#endif
					*filesize_write += STORAGE_BLK_SIZ32;
					if(*filesize_write >= filesize_total)
					{
						if((Writecnt-1)*STORAGE_BLK_SIZ32 <=  FileAttr.DIR_FileSize)
						{
							Delay_Flag = 0;
						}
						else
						{
							Delay_Flag = 1;
						}
						Writecnt = 0;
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
	else if((!memcmp(&FileAttr.DIR_Name[8], "DAT", 3)))
	{
		u32 fataddr=0;
		if(u32HEXAsiToDEC(&FileAttr.DIR_Name[0],&fataddr))
		{
			system_info = SYS_EVENT_ERR_UNKOWN;
		}
		else
		{
			if(fataddr<APP_ADDR)
			{
				system_info = SYS_EVENT_ERR_ADDRERR;
				return 0;
			}
			FLASH_START_ADDR=fataddr;
			{
				uint16_t flash_cnt = *(volatile uint16_t *) 0x1FFFF7E0;
				uint32_t freeflash	=	flash_cnt * FLASH_PAGE_SIZE;

				//printf("APP BIN\r\n");
				if(freeflash >= FileAttr.DIR_FileSize)
				{

					#if DECODE_ON==TRUE
					Decode_Bin(b,STORAGE_BLK_SIZ32);
					#endif

					// Flash MCU
					#if ENABLE_FIX_WIN10_COMPATIBILITY
//						STMFLASH_Write(FLASH_START_ADDR + write_addr,(u16*)b, STORAGE_BLK_SIZ32%2?((STORAGE_BLK_SIZ32>>1)+1):(STORAGE_BLK_SIZ32>>1));
					_fat32_write_firmware(b, addr);
					Writecnt++;
					write_addr += STORAGE_BLK_SIZ32;
					#else
					STMFLASH_Write(FLASH_START_ADDR + FAT_LBA - 0x12000,(u16*)b, len/2);
					#endif
					*filesize_write += STORAGE_BLK_SIZ32;
					if(*filesize_write >= filesize_total)
					{
						if((Writecnt-1)*STORAGE_BLK_SIZ32 <=  FileAttr.DIR_FileSize)
						{
							Delay_Flag = 0;
						}
						else
						{
							Delay_Flag = 1;
						}
						Writecnt = 0;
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
	else if((!memcmp(&FileAttr.DIR_Name[8], "APS", 3)))
	{
		//.User_printf(("lba=%08x,len=%d!!!",FAT_LBA,len));
		u32 fataddr=0;
		if(u32HEXAsiToDEC(&FileAttr.DIR_Name[0],&fataddr))
		{
			system_info = SYS_EVENT_ERR_UNKOWN;
		}
		else
		{
			if(fataddr<APP_ADDR)
			{
				system_info = SYS_EVENT_ERR_ADDRERR;
				return 0;
			}
			FLASH_START_ADDR=fataddr;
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

					u32 cnt=STORAGE_BLK_SIZ32/DATALEN;
					u32 lastbuflen=STORAGE_BLK_SIZ32%DATALEN;
					for(u32 i=0;i<cnt;i++)
					{
						buf[BUFLEN-1]='.';
						sprintf(&bufadd[0],"%08X",addr_write_aps+fataddr);
						memcpy(&buf[7],&bufadd[0],8);
						memcpy(&temp[0],&b[DATALEN*i],DATALEN);
						HAL_UART_Transmit(&huart1,&buf[0],BUFLEN,2000);
						//.  HAL_UART_Transmit(&huart6,&buf[0],BUFLEN,2000);

						u8 recnt=100;
						flash_success=0;
						while(--recnt)
						{
							//.  User_printf(("%d%d%d%d%d%d%d%d%d%d%d%d%d%d%d",recnt,recnt,recnt,recnt,recnt,recnt,recnt,recnt,recnt,recnt,recnt,recnt,recnt,recnt,recnt));
							delay_ms(100);
							CmdParseProcess();
							if(flash_success==1)break;
							if(recnt==50)
							{
								HAL_UART_Transmit(&huart1,&buf[0],BUFLEN,2000);
								//.     HAL_UART_Transmit(&huart6,&buf[0],BUFLEN,2000);
							}
						}

						//  User_printf(("%d%d%d%d%d%d%d%d%d%d%d%d%d%d%d",recnt,recnt,recnt,recnt,recnt,recnt,recnt,recnt,recnt,recnt,recnt,recnt,recnt,recnt,recnt));
						if(recnt==0)
						{
							system_info = SYS_EVENT_ERR_NOREMOTE;
							return 0;
						}
						else
						{
							addr_write_aps+=DATALEN;
						}
					}
					if(lastbuflen>0)
					{
						temp[lastbuflen]='.';
						memcpy(&temp[0],&b[DATALEN*cnt],lastbuflen);
						sprintf(&bufadd[0],"%08X",addr_write_aps+fataddr);
						memcpy(&buf[7],&bufadd[0],8);
						HAL_UART_Transmit(&huart1,&buf[0],lastbuflen+17,2000);
						//.  HAL_UART_Transmit(&huart6,&buf[0],lastbuflen+17,2000);
						u8 recnt=100;
						flash_success=0;
						while(--recnt)
						{
							delay_ms(100);
							CmdParseProcess();
							if(flash_success==1)break;
							if(recnt==50)
							{
								HAL_UART_Transmit(&huart1,&buf[0],lastbuflen+17,2000);
								//.   HAL_UART_Transmit(&huart6,&buf[0],lastbuflen+17,2000);
							}
						}
						if(recnt==0)
						{
							system_info = SYS_EVENT_ERR_NOREMOTE;
							return 0;
						}
						else
						{
							addr_write_aps+=lastbuflen;
						}
					}

		//.			STMFLASH_Write(FLASH_START_ADDR + write_addr,(u16*)b, len%2?((len>>1)+1):(len>>1));
//						_fat32_write_firmware(b, addr);
					Writecnt++;
					write_addr += STORAGE_BLK_SIZ32;

					*filesize_write += STORAGE_BLK_SIZ32;
					if(*filesize_write >= filesize_total)
					{
						if((Writecnt-1)*STORAGE_BLK_SIZ32 <=  FileAttr.DIR_FileSize)
						{
							Delay_Flag = 0;
						}
						else
						{
							Delay_Flag = 1;
						}
						Writecnt = 0;
						*filesize_write = 0;
						write_addr = 0;
						system_info = SYS_EVENT_ERR_SUCCESS;
						{
							memcpy(&buf[0],"RunApp:",7);
							memcpy(&buf[7],&FileAttr.DIR_Name[0],8);
							buf[15]='.';
							HAL_UART_Transmit(&huart1,&buf[0],16,2000);
							HAL_UART_Transmit(&huart2,&buf[0],16,2000);
							delay_ms(50);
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
	else if((!memcmp(&FileAttr.DIR_Name[8], "DAS", 3)))
	{
		//.User_printf(("lba=%08x,len=%d!!!",FAT_LBA,len));
		u32 fataddr=0;
		if(u32HEXAsiToDEC(&FileAttr.DIR_Name[0],&fataddr))
		{
			system_info = SYS_EVENT_ERR_UNKOWN;
		}
		else
		{
			if(fataddr<APP_ADDR)
			{
				system_info = SYS_EVENT_ERR_ADDRERR;
				return 0;
			}
			FLASH_START_ADDR=fataddr;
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

					u32 cnt=STORAGE_BLK_SIZ32/DATALEN;
					u32 lastbuflen=STORAGE_BLK_SIZ32%DATALEN;
					for(u32 i=0;i<cnt;i++)
					{
						buf[BUFLEN-1]='.';
						sprintf(&bufadd[0],"%08X",addr_write_aps+fataddr);
						memcpy(&buf[7],&bufadd[0],8);
						memcpy(&temp[0],&b[DATALEN*i],DATALEN);
						HAL_UART_Transmit(&huart1,&buf[0],BUFLEN,2000);
						//.  HAL_UART_Transmit(&huart6,&buf[0],BUFLEN,2000);

						u8 recnt=100;
						flash_success=0;
						while(--recnt)
						{
							//.  User_printf(("%d%d%d%d%d%d%d%d%d%d%d%d%d%d%d",recnt,recnt,recnt,recnt,recnt,recnt,recnt,recnt,recnt,recnt,recnt,recnt,recnt,recnt,recnt));
							delay_ms(100);
							CmdParseProcess();
							if(flash_success==1)break;
							if(recnt==50)
							{
								HAL_UART_Transmit(&huart1,&buf[0],BUFLEN,2000);
								//.     HAL_UART_Transmit(&huart6,&buf[0],BUFLEN,2000);
							}
						}

						//  User_printf(("%d%d%d%d%d%d%d%d%d%d%d%d%d%d%d",recnt,recnt,recnt,recnt,recnt,recnt,recnt,recnt,recnt,recnt,recnt,recnt,recnt,recnt,recnt));
						if(recnt==0)
						{
							system_info = SYS_EVENT_ERR_NOREMOTE;
							return 0;
						}
						else
						{
							addr_write_aps+=DATALEN;
						}
					}
					if(lastbuflen>0)
					{
						temp[lastbuflen]='.';
						memcpy(&temp[0],&b[DATALEN*cnt],lastbuflen);
						sprintf(&bufadd[0],"%08X",addr_write_aps+fataddr);
						memcpy(&buf[7],&bufadd[0],8);
						HAL_UART_Transmit(&huart1,&buf[0],lastbuflen+17,2000);
						//.  HAL_UART_Transmit(&huart6,&buf[0],lastbuflen+17,2000);
						u8 recnt=100;
						flash_success=0;
						while(--recnt)
						{
							delay_ms(100);
							CmdParseProcess();
							if(flash_success==1)break;
							if(recnt==50)
							{
								HAL_UART_Transmit(&huart1,&buf[0],lastbuflen+17,2000);
								//.   HAL_UART_Transmit(&huart6,&buf[0],lastbuflen+17,2000);
							}
						}
						if(recnt==0)
						{
							system_info = SYS_EVENT_ERR_NOREMOTE;
							return 0;
						}
						else
						{
							addr_write_aps+=lastbuflen;
						}
					}
					//.			STMFLASH_Write(FLASH_START_ADDR + write_addr,(u16*)b, len%2?((len>>1)+1):(len>>1));
//						_fat32_write_firmware(b, addr);
					Writecnt++;
					write_addr += STORAGE_BLK_SIZ32;

					*filesize_write += STORAGE_BLK_SIZ32;
					if(*filesize_write >= filesize_total)
					{
						if((Writecnt-1)*STORAGE_BLK_SIZ32 <=  FileAttr.DIR_FileSize)
						{
							Delay_Flag = 0;
						}
						else
						{
							Delay_Flag = 1;
						}
						Writecnt = 0;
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
}

bool fat32_write(uint8_t *b, uint32_t addr)
{	
    if(addr & (FAT32_SECTOR_SIZE - 1))      // if not align ?
    {
        return false;
    }
    
    uint32_t align_addr_end = (fw_addr_range.end & ~(FAT32_SECTOR_SIZE-1)) + ((fw_addr_range.end & (FAT32_SECTOR_SIZE-1)) ? FAT32_SECTOR_SIZE : 0);
    
    if(addr < FAT32_DIR_ENTRY_ADDR)
    {
      // No operation
    }
    else if(addr == FAT32_DIR_ENTRY_ADDR)
    {
		FAT_RootDirWriteRequest(addr, b, STORAGE_BLK_SIZ32);
				
		
        uint32_t i,fataddr;
		u32HEXAsiToDEC(&FileAttr.DIR_Name[0],&fataddr);
		Addroffset = fataddr-APP_ADDR32;
        for(i=0; i<FAT32_SECTOR_SIZE; i+= sizeof(fat32_dir_entry_t))
        {
            const uint8_t *b_offset = (const uint8_t *)(b + i);
            fat32_dir_entry_t* entry = (fat32_dir_entry_t*)b_offset;
			
            if(memcmp((void*) &entry->DIR_Name[8], "BIN", 3) == 0)
            {
                uint32_t clus = (((uint32_t)(entry->DIR_FstClusHI)) << 16) | entry->DIR_FstClusLO;
              
                fw_addr_range.begin = ((clus-2) + 0x2000 ) * FAT32_SECTOR_SIZE;
                fw_addr_range.end = fw_addr_range.begin + MIN(entry->DIR_FileSize, APP_SIZE32-Addroffset);
            }
			else if(memcmp((void*) &entry->DIR_Name[8], "APP", 3) == 0)
			{
				uint32_t clus = (((uint32_t)(entry->DIR_FstClusHI)) << 16) | entry->DIR_FstClusLO;
				
				fw_addr_range.begin = ((clus-2) + 0x2000 ) * FAT32_SECTOR_SIZE;
				fw_addr_range.end = fw_addr_range.begin + MIN(entry->DIR_FileSize, APP_SIZE32-Addroffset);
			}
			else if(memcmp((void*) &entry->DIR_Name[8], "DAT", 3) == 0)
			{
				uint32_t clus = (((uint32_t)(entry->DIR_FstClusHI)) << 16) | entry->DIR_FstClusLO;
				
				fw_addr_range.begin = ((clus-2) + 0x2000 ) * FAT32_SECTOR_SIZE;
				fw_addr_range.end = fw_addr_range.begin + MIN(entry->DIR_FileSize, APP_SIZE32-Addroffset);
			}
			else if(memcmp((void*) &entry->DIR_Name[8], "APS", 3) == 0)
			{
				uint32_t clus = (((uint32_t)(entry->DIR_FstClusHI)) << 16) | entry->DIR_FstClusLO;
              
                fw_addr_range.begin = ((clus-2) + 0x2000 ) * FAT32_SECTOR_SIZE;
                fw_addr_range.end = fw_addr_range.begin + MIN(entry->DIR_FileSize, APP_SIZE32-Addroffset);
			}
			else if(memcmp((void*) &entry->DIR_Name[8], "DAS", 3) == 0)
			{
				uint32_t clus = (((uint32_t)(entry->DIR_FstClusHI)) << 16) | entry->DIR_FstClusLO;
              
                fw_addr_range.begin = ((clus-2) + 0x2000 ) * FAT32_SECTOR_SIZE;
                fw_addr_range.end = fw_addr_range.begin + MIN(entry->DIR_FileSize, APP_SIZE32-Addroffset);
			}
        }
		
	}
    else if(addr >= fw_addr_range.begin && addr < align_addr_end)
    {
		FAT32_DataSectorWriteRequest(addr,b);
    }
    else
    {
        volatile uint8_t halt = 1;
    }    
    return true;
}
uint32_t FAT32SetStatusFileName(const char * name)
{
    uint8_t i;
    uint8_t len = (uint8_t)strlen(name);

    for(i=0; i<8 && i<len; i++)
    {
        FAT32_ReadyFileName[i] = name[i];
    }

    for(; i < 8; i++)
    {
        FAT32_ReadyFileName[i] = ' ';
    }

    return i;
}
