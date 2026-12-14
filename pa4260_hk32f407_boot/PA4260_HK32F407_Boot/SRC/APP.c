#include "App.h"
#include "usbd_msc_mem.h"
#include "fatfs.h"
#include "p25q40h.h"
#include "drv_usart3.h"
#include "drv_usart.h"

#ifdef USB_OTG_HS_INTERNAL_DMA_ENABLED
    #if defined ( __ICCARM__ )      /* !< IAR Compiler */
        #pragma data_alignment=4
    #endif
#endif                          /* USB_OTG_HS_INTERNAL_DMA_ENABLED */

__ALIGN_BEGIN USB_OTG_CORE_HANDLE USB_OTG_dev __ALIGN_END;

const u32 APP_ADDR_TEMP __attribute__((at(FLASH_STORE_APPRUN_ADDR)))=0xFFFFFFFF;
const u32 UART_BAUDRATE_TEMP __attribute__((at(FLASH_STORE_UART_BAUDRATE_ADDR)))=0xFFFFFFFF;

//#define OB_RDP_Level_0             ((uint8_t)0xAA)
//#define OB_RDP_Level_1             ((uint8_t)0x55)
//#define OB_RDP_Level_2             ((uint8_t)0xCC) /*!< Warning: When enabling read protection level 2  */
volatile uint32_t system_info   = 0;
#define Xuwj_Printf(x)  do{printf x; printf("\r\n");} while(0)

u8 Uartboot=0;
u8 Remote_Uartboot=0;
u8 flash_success=0;

//�޸�GUI�����ֶη���
u16  flashtemp_timeout=0;
u16  flashtemp[FLASH_PAGE_SIZE/2]={0};
u32  flashtemp_addr=0;
u32  flashtemp_len=0;

u32                     APP_ADDR            = 0x08010000;
volatile uint32_t       FLASH_START_ADDR    = 0x8010000;                 // Flash start address
volatile uint32_t       FLASH_UART_BAUDRATE = 115200;                    // Uart baudrate

extern USBD_STORAGE_cb_TypeDef *USBD_STORAGE_fops;

/****************************************************************
* Function:    Flash_EnableReadProtection
* Description: Enable the read protection of user flash area.
* Input:        NONE
* Output:        NONE
* Return:  NONE
*****************************************************************/

void Flash_EnableReadProtection(void)
{   
    // ��ȡ��ǰ����
    u8 FlagStatus = FLASH_OBGetRDP();         //FLASH RDP level
    //Xuwj_Printf(("Current BOR level %d", FlagStatus));
    
    if(FlagStatus == 0)
    {
        FLASH_PrefetchBufferCmd(DISABLE);
        
        // ����ѡ���ֽ�
        u8 RDPLevel = (uint8_t)0x55;
        
        // ����FLASH��ѡ���ֽ�
        FLASH_Unlock();
        FLASH_OBUnlock();
        
        FLASH_Status status = FLASH_WaitForLastOperation();
        //Xuwj_Printf(("Current RDP level %d", RDPLevel));
        
        FLASH_OBRDPConfig(RDPLevel);
        
        // ���ö�����
        FLASH_OBLaunch();
        
        FLASH_PrefetchBufferCmd(ENABLE);     
        FLASH_WaitForLastOperation();
        
        // ����ѡ���ֽں�FLASH
        FLASH_OBLock();
        FLASH_Lock();
        
        // ϵͳ��λ
        NVIC_SystemReset();
    }
}

uint32_t BL_Init(void)
{
    uint32_t value = 0;
    Fun_t pFun;

    if((0xFFFFFFFF == GetFlashValue(APP_ADDR)) && (0xFFFFFFFF == GetFlashValue(APP_ADDR+4)))
    {//���˵�ַ�Ƿ�������           APP_ADDR 0x08010000;
        return SYS_EVENT_ERR_NOAPP;
    }
	// printf("%#x %#x\r\n", GetFlashValue(APP_ADDR), GetFlashValue(APP_ADDR+4));
    // Check Stack Pointer
    value = GetFlashValue(APP_ADDR);
    if(value < 0x20000000)
    {
        printf("APP_ADDR return\r\n");
        return SYS_EVENT_ERR_APP;
    }

    // Check Reset Handler
    value = GetFlashValue(APP_ADDR+4);
    if(0 == (value&0x01))
    {
        printf("APP_ADDR+4 return\r\n");
        return SYS_EVENT_ERR_APP;
    }
    //printf("value %#x\r\n", value);

	USBD_DeInit(&USB_OTG_dev);
    bsp_uart1_deinit();
    

    for(int i=SysTick_IRQn;i<=HASH_RNG_IRQn ;i++)
    {
        /* Check the parameters */
        assert_param(IS_NVIC_DEVICE_IRQ(i));

        /* Disable interrupt */
        NVIC_DisableIRQ(i);
    }
    
    //__disable_irq();         // �ر�ȫ���ж�
    //SysTick->CTRL = 0;       // �ر�SysTick
    //SCB->VTOR = APP_ADDR; // ������������ַ

   __set_MSP(*(__IO uint32_t*)APP_ADDR);
   pFun = (Fun_t)value;
    (void)(pFun)();

    // Never Return
    return SYS_EVENT_ERR_IDLE;
}

void usb_reset()
{
	Delay(500);
	addr_write_aps=0;
    Remote_Uartboot=0;
	USB_Reconnect_Simulation();
	USBD_Init(&USB_OTG_dev, USB_OTG_HS_CORE_ID, &USR_desc, &USBD_MSC_cb, &USR_cb);
}

void EventDispatch(void)
{
	// printf("%d\r\n", system_info);
    switch(system_info)
    {
        case SYS_EVENT_ERR_IDLE:
            {
                // Do Nothing
            }
            break;

        case SYS_EVENT_ERR_READY:
            {
                system_info = SYS_EVENT_ERR_IDLE;
                FATSetStatusFileName("READY");
            }
            break;
        case SYS_EVENT_ERR_SUCCESS:
            {
                system_info = 0;
                FATSetStatusFileName("SUCCESS");

                // Reset USB
                  usb_reset();

            }
            break;
        case SYS_EVENT_ERR_UNKOWN:
            {
                system_info = 0;
                FATSetStatusFileName("UNKOWN");

                // Reset USB
                  usb_reset();
            }
            break;
        case SYS_EVENT_ERR_ADDRERR:
            {
                system_info = 0;
                FATSetStatusFileName("ADDRERR");

                // Reset USB
                  usb_reset();
            }
            break;
        case SYS_EVENT_ERR_NOREMOTE:
            {
                system_info = 0;
                FATSetStatusFileName("NOREMOTE");

                // Reset USB
                  usb_reset();
            }
            break;
        case SYS_EVENT_ERR_LARGE:
            {
                system_info = 0;
                FATSetStatusFileName("LARGE");

                // Reset USB
                  usb_reset();
            }
            break;
        case SYS_EVENT_ERR_FLASH:
            {
                system_info = 0;
                FATSetStatusFileName("FLASH");

                // Reset USB
                  usb_reset();
            }
            break;
        case SYS_EVENT_ERR_APP:
            {
                system_info = 0;
                FATSetStatusFileName("ERRAPP");
                // Reset USB
                  usb_reset();
            }
            break;
        case SYS_EVENT_ERR_NOAPP:
            {
                system_info = 0;
                FATSetStatusFileName("NOAPP");

                // Reset USB
                  //usb_reset();
            }
            break;
        case SYS_EVENT_RUN_APP:
            {
                system_info = 0;
                FATSetStatusFileName("APPRUN");
                // Jump To App
                system_info = BL_Init();
            }
            break;
        default:
            {
                system_info = SYS_EVENT_ERR_READY;
                FATSetStatusFileName("READY");

                // Reset USB
                  usb_reset();
            }
            break;
    }
}

void app_process()
{
	static int time_tick = 15; // 2000MS delay
#if  PROTECTUUID_BOOT==TRUE
	PROTECTUUID2;
#endif
    //if((time_tick > 0) && (hUsbDeviceFS.dev_state!=USBD_STATE_CONFIGURED )&&(Uartboot==0))
    if((time_tick > 0) &&(Uartboot==0))
    {
        if(--time_tick <= 0)
        {
            time_tick = 0;
 //.           HAL_UART_Transmit(&huart1,"UnConnect.",10,2000);
 //.           HAL_UART_Transmit(&huart6,"UnConnect.",10,2000);
            system_info = SYS_EVENT_RUN_APP;
        }
    }
//    else if(hUsbDeviceFS.dev_state==USBD_STATE_CONFIGURED)
//    {
//    	  if(Remote_Uartboot==0){
//    	  HAL_UART_Transmit(&huart1,"Connect.",8,2000);
//    	  HAL_UART_Transmit(&huart6,"Connect.",8,2000);
//    	  }
//    }
    EventDispatch();
}


#define USB_OTG_FS_BASE 0x50000000

void App_Init(void)
{
    BSP_Gpio_Init();
    // bsp_uart1_init(115200);
    USART3_Init();
    USART1_Init();
    // USART1_Printf("Bootload run\r\n");
    bsp_MX_SPIBusInit();
    sFLASH_Init();
    #if PROTECTREAD_BOOT==TRUE
        //Flash_EnableReadProtection();
    #endif
	MX_FATFS_Init();
	Delay(1000);
	*(uint32_t*)0x40023894 |= (uint32_t)0x01<<31; //RCC PHY clock 
    *(uint32_t*)0x40017c0c &= ~(0x03<<0); 
	
	/* �ͷ�VBUS���ţ�Ҳ����ST�ġ�Ӳ����֧��VBUS��Ӧ������ */
	
	*(uint32_t*)0x40017c08 |= 0x01<<1; 
	*(uint32_t*)0x40017c0c |= 0x01<<4;
	
	USBD_Init(&USB_OTG_dev, USB_OTG_HS_CORE_ID, &USR_desc, &USBD_MSC_cb, &USR_cb);
	
	*(uint32_t*)0x40023894 |= (uint32_t)0x01<<31; 
    *(uint32_t*)0x40017c0c &= ~(0x03<<0); 
	
	/* �ͷ�VBUS���ţ�Ҳ����ST�ġ�Ӳ����֧��VBUS��Ӧ������ */
	
	*(uint32_t*)0x40017c08 |= 0x01<<1; 
	*(uint32_t*)0x40017c0c |= 0x01<<4;

    u32 addr=(u32)(READ_REG(*((u32*)(FLASH_STORE_APPRUN_ADDR))));
    if(addr!=0xFFFFFFFF)
    {
        APP_ADDR=addr;
        FLASH_START_ADDR=APP_ADDR;
//        printf("addr %#x", APP_ADDR);
    }

//    USBD_STORAGE_fops->GetCapacity=app_STORAGE_GetCapacity_FS;  //����ģ��upan��д����
//    USBD_STORAGE_fops->Read=app_STORAGE_Read_FS;                //����ģ��upan��д����
//    USBD_Storage_Interface_fops_FS.Write=app_STORAGE_Write_FS;

    void Web_Upgrade(void);
    Web_Upgrade();

//    __enable_irq();
//    MX_USB_DEVICE_Init();

    // printf("Bootload HK32F407RGT7 v1.0.1 Init Success!!!\r\n");

    for(u8 i=0;i<100;i++)
    {
        Delay(15);
        CmdParseProcess();
    }
    Web_Upgrade();
    while(1)
    {
		// printf("Bootload HK32F407RGT7 v1.0.1 Init Success!!!\r\n");
        app_process();
        if(flashtemp_timeout&&((--flashtemp_timeout)==0))
        {
            if(flashtemp_len&&(flashtemp_addr>=APP_ADDR))
            {
                STMFLASH_Write(flashtemp_addr,flashtemp,flashtemp_len);
                flashtemp_len=0;
            }
        }
        for(u8 i=0;i<10;i++)
        {
            Delay(10);
            CmdParseProcess();
        }
    }
}

u8  MessageBuff[MessageBuffLen]={0};        //����ָ���,���ڽ���
u8  MessageBuff_Temp[MessageBuffLen]={0};   //��������ָ��

void CmdParseProcess(void)
{
    for(u8 i=0;i<MESSBOXLEN;i++)
    {     
        if(myMessageBox[i].Len)
        {
            memset(&MessageBuff[0],0,MessageBuffLen);
            if((myMessageBox[i].Start+myMessageBox[i].Len)<=myMessageBox[i].Last+1)
            {
                memcpy(&MessageBuff[0],myMessageBox[i].Start,myMessageBox[i].Len);
            }else 
            {
                memcpy(&MessageBuff[0],myMessageBox[i].Start,myMessageBox[i].Last-myMessageBox[i].Start+1);
                memcpy(&MessageBuff[myMessageBox[i].Last-myMessageBox[i].Start+1],(myMessageBox[i].Last-(MessageBuffLen-1)),(myMessageBox[i].Len-(myMessageBox[i].Last-myMessageBox[i].Start+1)));
            }

            bsp_message_process(&MessageBuff[0],myMessageBox[i].Len); 
            myMessageBox[i].Len=0;
        } 
    }
}

void bsp_message_process(u8 *pData, u16 pLen) 
{
	u8 *cmdStr;

	CmdUartRx_t *cmd_ptr;
	if ((*(pData + pLen - 1) == '.')||(*(pData + pLen - 1) == '\r')||(*(pData + pLen - 1) == '\n'))
    {
		cmdStr = pData;
		//	*(cmdStr + pLen - 1) = '\0';
		cmd_ptr = cmdMessageRx_find(cmdStr);
		if (cmd_ptr != NULL) {
			//cmd_feed = cmd_ptr->func(&pData[0], pLen-1);//set attribute.
			unsigned char *Cmd_pData = StrCmp((unsigned char *) pData, cmd_ptr->cmdStr, (unsigned char *)&pData[pLen - 1]);
			pLen = pLen - strlen((const char *)cmd_ptr->cmdStr) - 1;
            
//            for(int i = 0; i < pLen; i++)
//                printf("%c ", Cmd_pData[i]);
//            printf("\r\n234\r\n");
			u8 cmd_feed=cmd_ptr->func(Cmd_pData, pLen); //set attribute.
			if (cmd_feed == CMD_FEEDBACK_OK) 
            {
				/* ����������Ҫ�����ź��� */
			} 
            else if (cmd_feed == CMD_FEEDBACK_NO_ACTION) 
            {

			} else 
            {
			//.	User_printf(("Unknown Command!"));
			}
		} else 
        {

		}
	}
    else  if((*(pData + pLen -1) == ';'))
    {
		pData=StrCmp((unsigned char *)pData,"IP:",(unsigned char *)pData[pLen-1]);
        if(pData!=NULL)
        {
        	u8 iptemp[15]={0};
        	if(pLen>19)pLen=19;
            memcpy(iptemp,pData,pLen-4);
            for(u8 i=0;i<pLen-4;i++){
            	if(iptemp[i]=='.'||iptemp[i]==' '||(iptemp[i]<='9'&&iptemp[i]>='0'))
                {
            		continue;
            	}
                else 
                    return;
            }

        }
	}
}

unsigned char* StrCmp(unsigned char *str1, unsigned char *str2,
		unsigned char *EndPoint) //USART1_rxprocesspoint ��βָ��
{
	unsigned int strlength, i;
	strlength = strlen((char *) str2);
	while (str1 <= EndPoint) 
    {
		if (*str1 == *str2) 
        {
			for (i = 0; i < strlength; i++) 
            {
				if (*str1 == *str2) 
                {
					str1++;
					str2++;
				}
                else 
                {
					return NULL;
				}
			}
			return str1;
		} 
        else 
        {
			return NULL;//ƥ�����ַ���ʼ
			str1++;
		}
	}
	return NULL;
}

u8 u8HEXAsiToDEC(u8 *x, u8 *temp) {
	*temp = 0;
	if (((*x >= '0') && (*x <= '9'))) {
		*temp = (*x - '0') * 16;
	} else if ((*x >= 'A') &&( *x <= 'F')) {
		*temp = (*x - 'A' + 10) * 16;
	} else
		return 1;

	if (((*(x + 1) >= '0') &&( *(x + 1) <= '9'))) {
		*temp += (*(x + 1) - '0');
	} else if ((*(x + 1) >= 'A' )&& (*(x + 1) <= 'F')) {
		*temp += (*(x + 1) - 'A' + 10);
	} else
		return 1;

	return 0;
}

u8 u16HEXAsiToDEC(u8 *posasi, u16 *value) 
{
	*value=0;
	u8 *pos=(u8*)posasi;
	for(;pos<(posasi+4);pos+=2)
    {
		u8 temp=0;
		if(u8HEXAsiToDEC(pos,&temp))
        {
			return 1;
		}
        else
        {
			(*value)|=(temp<<((posasi+4-2-pos)*4));
		}
	}
	return 0;
}
u8 u32HEXAsiToDEC(u8 *posasi, u32 *value) 
{
	*value=0;
	u8 *pos=(u8*)posasi;
	for(;pos<(posasi+8);pos+=2)
    {
		u8 temp=0;
		if(u8HEXAsiToDEC(pos,&temp))
        {
			return 1;
		}
        else
        {
			(*value)|=(temp<<((posasi+8-2-pos)*4));
		}
	}
	return 0;
}

u8 Decode_Bin(u8 *data,u32 len)
{
    #if DECODE_ON==TRUE
    {
        //�����ݽ��м���
        //u32 key = 28461819;
        u8 k0 = 19;
        u8 k1 = 18;
        u8 k2 = 46;
        u8 k3 = 28;
        u32 x=0;
        u8 sum=0;
        for(x=0;x<len;x++)
        {
            sum+=data[x];
            switch (x % 4) 
            {
                case 0:
                    data[x] = (u8)((data[x] - k3) ^ k0);
                    break;
                case 1:
                    data[x] = (u8)((data[x] - k2) ^ k1);
                    break;
                case 2:
                    data[x] = (u8)((data[x] - k1) ^ k2);
                    break;
                case 3:
                    data[x] = (u8)((data[x] - k0) ^ k3);
                    break;
            }
        }
    return sum;
    }
    #endif
}

static u8 cmd_write_flash(u8 *pData, u16 pLen) 
{
    u8 cmd_feed=CMD_FEEDBACK_FAIL;
    if(*(pData+8)!=':')
    {
//        for(int i = 0; i < pLen; i++)
//            printf("%c ", pData[i]);
        //return cmd_feed;
    }
    u32 addr=0;
    u8 *pos=(u8*)pData;
    for(;pos<(pData+8);pos+=2)
    {
        u8 temp=0;
        if(u8HEXAsiToDEC(pos,&temp))
        {
            return cmd_feed;
        }else
        {
            addr|=(temp<<((pData+8-2-pos)*4));
        }
    }
    Uartboot=1;

    if(addr<APP_ADDR)
    {
        return cmd_feed;
    }
    u8 *data=(u8 *)(pData+9);
    u32 len=pLen-9;
    if(len>FLASH_PAGE_SIZE)
    {
        printf("Over FLASH_PAGE_SIZE\r\n");
        return cmd_feed;
    }
    u8 sum=0;
    #if DECODE_ON==TRUE
    sum = Decode_Bin(data,len);
    #endif

    if(len%2){
        len=(len>>1)+1;
    }else{
        len=(len>>1);
    }

    if(flashtemp_len&&(flashtemp_addr>=APP_ADDR)&&(addr>flashtemp_addr))
    {
        //Xuwj_Printf(("flashtemp_addr : %#x", flashtemp_addr));
        STMFLASH_Write(flashtemp_addr,flashtemp,flashtemp_len);
        flashtemp_len=0;
    }else
    {
        Delay(10);
    }

    flashtemp_len=len;
    flashtemp_addr=addr;
    memcpy(flashtemp,data,len*2);
    flashtemp_timeout=20;

    char temp[25]={0};
    sprintf(&temp[0],"Flash_Ok:%08X%02X.",addr,sum);
    printf("%s", &temp[0]);
    void power_led_red_turn(void);
    power_led_red_turn();
    return CMD_FEEDBACK_NO_ACTION;
}

static u8 cmd_write_flash_ok(const u8 *pData, u16 pLen) 
{
	 Delay(10);
     printf("Flash_Success!");
     flash_success=1;
    return CMD_FEEDBACK_NO_ACTION;
}

static u8 cmd_run_app(const u8 *pData, u16 pLen) 
{
	u8 cmd_feed=CMD_FEEDBACK_FAIL;
	if(*(pData+8)!='.')
    {
        for(int i = 0; i < pLen; i++)
            printf("%d ", pData[i]);
		return cmd_feed;
	}
	u32 addr=0;
	u8 *pos=(u8*)pData;
	for(;pos<(pData+8);pos+=2)
    {
		u8 temp=0;
		if(u8HEXAsiToDEC(pos,&temp))
        {
			return cmd_feed;
		}else{
			addr|=(temp<<((pData+8-2-pos)*4));
		}
	}
    if(flashtemp_len&&(flashtemp_addr>=APP_ADDR))
    {
        STMFLASH_Write(flashtemp_addr,flashtemp,flashtemp_len);
        flashtemp_len=0;
    }

    char temp[25]={0};
    sprintf(&temp[0],"Run_App:%08X!",addr);
    printf("%s\r\n", temp);

    FLASH_START_ADDR=addr;
    APP_ADDR=addr;
    if((u32)(READ_REG(*((u32*)(FLASH_STORE_APPRUN_ADDR	))))==0xFFFFFFFF)
    {
        FLASH_Unlock();
        FLASH_WaitForLastOperation();
        FLASH_ProgramWord((FLASH_STORE_APPRUN_ADDR),addr);
        FLASH_Lock();
    }
    return CMD_FEEDBACK_NO_ACTION;
}

static u8 cmd_rst(const u8 *pData, u16 pLen) 
{
    Delay(10);
    if(flashtemp_len&&(flashtemp_addr>=APP_ADDR))
    {
      STMFLASH_Write(flashtemp_addr,flashtemp,flashtemp_len);
      flashtemp_len=0;
    }
    printf("Rebooted.");
    Delay(1000);
    NVIC_SystemReset();
    return CMD_FEEDBACK_NO_ACTION;
}

static u8 cmd_remote_unconnect(const u8 *pData, u16 pLen) 
{
	Delay(10);
    Remote_Uartboot=0;
	if(flashtemp_len&&(flashtemp_addr>=APP_ADDR))
    {
        STMFLASH_Write(flashtemp_addr,flashtemp,flashtemp_len);
        flashtemp_len=0;
	}
    printf("Remote UnConnected!");
    return CMD_FEEDBACK_NO_ACTION;
}

static u8 cmd_remote_connect(const u8 *pData, u16 pLen) 
{
    Delay(10);
    printf("Remote Connected!");
    Remote_Uartboot=1;
    return CMD_FEEDBACK_NO_ACTION;
}

static u8 cmd_unconnect(const u8 *pData, u16 pLen) 
{
	Delay(10);
	if(flashtemp_len&&(flashtemp_addr>=APP_ADDR))
    {
        STMFLASH_Write(flashtemp_addr,flashtemp,flashtemp_len);
        flashtemp_len=0;
	}
    printf("UnConnected.");
    Uartboot=0;
    return CMD_FEEDBACK_NO_ACTION;
}

static u8 cmd_connect(const u8 *pData, u16 pLen) 
{
	Delay(10);
    printf("Connected.");
    Uartboot=1;
    return CMD_FEEDBACK_NO_ACTION;
}

static u8 cmd_set_baud9600(const u8 *pData, u16 pLen) 
{
	Delay(10);
	if(flashtemp_len&&(flashtemp_addr>=APP_ADDR)){
	  STMFLASH_Write(flashtemp_addr,flashtemp,flashtemp_len);
	  flashtemp_len=0;
	}
    printf("SetBaud9600.");
	Delay(20);

    if(FLASH_UART_BAUDRATE!=9600)
    {
        FLASH_UART_BAUDRATE=9600;
        if((u32)(READ_REG(*((u32*)(FLASH_STORE_UART_BAUDRATE_ADDR	))))==0xFFFFFFFF){
         FLASH_Unlock();
         FLASH_WaitForLastOperation();
         FLASH_ProgramWord((FLASH_STORE_UART_BAUDRATE_ADDR),FLASH_UART_BAUDRATE);
         FLASH_Lock();
         printf("Save Baud 9600!");
         Delay(200);
        }
    }
    printf("Baud is 9600!");
	Delay(200);
    bsp_uart1_init(9600);
    Uartboot=1;
    return CMD_FEEDBACK_NO_ACTION;
}

static u8 cmd_set_baud19200(const u8 *pData, u16 pLen) 
{
	Delay(10);
	if(flashtemp_len&&(flashtemp_addr>=APP_ADDR)){
	  STMFLASH_Write(flashtemp_addr,flashtemp,flashtemp_len);
	  flashtemp_len=0;
	}
    printf("SetBaud19200.");
	Delay(20);

    if(FLASH_UART_BAUDRATE!=19200)
    {
        FLASH_UART_BAUDRATE=19200;
        if((u32)(READ_REG(*((u32*)(FLASH_STORE_UART_BAUDRATE_ADDR	))))==0xFFFFFFFF){
         FLASH_Unlock();
         FLASH_WaitForLastOperation();
         FLASH_ProgramWord((FLASH_STORE_UART_BAUDRATE_ADDR),FLASH_UART_BAUDRATE);
         FLASH_Lock();
         printf("Save Baud 19200!");
         Delay(200);
        }
    }
    printf("Baud is 19200!");
	Delay(200);
    bsp_uart1_init(19200);
    Uartboot=1;
    return CMD_FEEDBACK_NO_ACTION;
}

static u8 cmd_set_baud38400(const u8 *pData, u16 pLen) 
{
	Delay(10);
	if(flashtemp_len&&(flashtemp_addr>=APP_ADDR)){
	  STMFLASH_Write(flashtemp_addr,flashtemp,flashtemp_len);
	  flashtemp_len=0;
	}
    printf("SetBaud38400.");
	Delay(20);

    if(FLASH_UART_BAUDRATE!=38400)
    {
        FLASH_UART_BAUDRATE=38400;
        if((u32)(READ_REG(*((u32*)(FLASH_STORE_UART_BAUDRATE_ADDR	))))==0xFFFFFFFF){
         FLASH_Unlock();
         FLASH_WaitForLastOperation();
         FLASH_ProgramWord((FLASH_STORE_UART_BAUDRATE_ADDR),FLASH_UART_BAUDRATE);
         FLASH_Lock();
         printf("Save Baud 38400!");
         Delay(200);
        }
    }
    printf("Baud is 38400!");
	Delay(200);
    bsp_uart1_init(38400);
    Uartboot=1;
    return CMD_FEEDBACK_NO_ACTION;
}

static u8 cmd_set_baud57600(const u8 *pData, u16 pLen) 
{
	Delay(10);
	if(flashtemp_len&&(flashtemp_addr>=APP_ADDR)){
	  STMFLASH_Write(flashtemp_addr,flashtemp,flashtemp_len);
	  flashtemp_len=0;
	}
    printf("SetBaud57600.");
	Delay(20);

    if(FLASH_UART_BAUDRATE!=57600)
    {
        FLASH_UART_BAUDRATE=57600;
        if((u32)(READ_REG(*((u32*)(FLASH_STORE_UART_BAUDRATE_ADDR	))))==0xFFFFFFFF){
         FLASH_Unlock();
         FLASH_WaitForLastOperation();
         FLASH_ProgramWord((FLASH_STORE_UART_BAUDRATE_ADDR),FLASH_UART_BAUDRATE);
         FLASH_Lock();
         printf("Save Baud 57600!");
         Delay(200);
        }
    }
    printf("Baud is 57600!");
	Delay(200);
    bsp_uart1_init(57600);
    Uartboot=1;
    return CMD_FEEDBACK_NO_ACTION;
}

static u8 cmd_set_baud115200(const u8 *pData, u16 pLen) 
{
	Delay(10);
	if(flashtemp_len&&(flashtemp_addr>=APP_ADDR)){
	  STMFLASH_Write(flashtemp_addr,flashtemp,flashtemp_len);
	  flashtemp_len=0;
	}
    printf("SetBaud115200.");
	Delay(20);

    if(FLASH_UART_BAUDRATE!=115200)
    {
        FLASH_UART_BAUDRATE=115200;
        if((u32)(READ_REG(*((u32*)(FLASH_STORE_UART_BAUDRATE_ADDR	))))==0xFFFFFFFF){
         FLASH_Unlock();
         FLASH_WaitForLastOperation();
         FLASH_ProgramWord((FLASH_STORE_UART_BAUDRATE_ADDR),FLASH_UART_BAUDRATE);
         FLASH_Lock();
         printf("Save Baud 115200!");
         Delay(200);
        }
    }
    printf("Baud is 115200!");
	Delay(200);
    bsp_uart1_init(115200);
    Uartboot=1;
    return CMD_FEEDBACK_NO_ACTION;
}

static u8 cmd_test(const u8 *pData, u16 pLen) 
{
    //STMFLASH_Write_NoCheck(0x8010000,(u16 *)"hello\r\n",7);//д����������
    printf("%s\r\n", Uart1_Rx);
}

CmdUartRx_t  cmdMessageRx_tbl[] = 
{
    { "FlashW:",            cmd_write_flash },
    { "Flash_Ok:",          cmd_write_flash_ok },
    { "RunApp:",            cmd_run_app },
    { "Reboot",             cmd_rst },
    { "UnConnected",        cmd_remote_unconnect },
    { "Connected",          cmd_remote_connect },
    { "UnConnect",          cmd_unconnect },
    { "Connect",            cmd_connect },
    { "SetBaud9600",        cmd_set_baud9600 },
    { "SetBaud19200",       cmd_set_baud19200 },
    { "SetBaud38400",       cmd_set_baud38400 },
    { "SetBaud57600",       cmd_set_baud57600 },
    { "SetBaud115200",      cmd_set_baud115200 },
    { "Test",               cmd_test},
};

CmdUartRx_t* cmdMessageRx_find(u8 *cmdStr)
{
	int i;
	for (i = 0; i < (sizeof(cmdMessageRx_tbl) / sizeof(cmdMessageRx_tbl[0])); i++) 
    {
		if (StrCmp((unsigned char *) &cmdStr[0],
				(unsigned char *) cmdMessageRx_tbl[i].cmdStr,
				(unsigned char *) &cmdStr[strlen(
						 (const char *)cmdMessageRx_tbl[i].cmdStr) - 1])
				!= NULL) 
        {
			return &cmdMessageRx_tbl[i];
		}
	}
	return NULL;
}
