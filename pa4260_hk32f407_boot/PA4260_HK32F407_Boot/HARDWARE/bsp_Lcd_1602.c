#include "bsp_Lcd_1602.h"
#include "bsp_74ls595.h"
#include "bsp_Gpio.h"
#include <stdarg.h>
static const char *const g_pcHex        = "0123456789abcdef";
static const char *const g_pcHexCapital = "0123456789ABCDEF";
char LCD1[17]={0};
char LCD2[17]={0};
char tempLCD1[17]={0};
char tempLCD2[17]={0};
u32 lcd_1602_temptimecnt=0;
u32 lcd_1602_timecnt=0;
u32 lcd_1602_timeuntil=0;
typedef struct
{
    GPIO_TypeDef *Enable_PORT;
   u16      Enable_PIN;
    GPIO_TypeDef *CMDDAT_PORT;
   u16       CMDDAT_PIN;
    GPIO_TypeDef *Backlight_PORT;
   u16      Backlight_PIN;
} LCD_GPIO_ConfigTypeDef;

const LCD_GPIO_ConfigTypeDef m_acLcdGpio=
{

    //LCD_Enable
	GPIOD,
	GPIO_PIN_4,

  //LCD_CMD_DAT	
	GPIOD,
	GPIO_PIN_5,

  //BackLight
	GPIOD,
	GPIO_PIN_3,

};

void delay_nus(u16 time)
{
    u8 j;
    while ((time-- )!= 0)
    {
        for (j = 0; j < 8; j++)
        {
            ;
        }
    }
}

void delay_nms(unsigned short count)
{
    HAL_Delay(count);
}
/*************************************************************************************************************************************************************/

//液晶定义
#define BL_ON                       (m_acLcdGpio.Backlight_PORT)->BSRR = m_acLcdGpio.Backlight_PIN;delay_nus(10)     // Back Light on
#define BL_OFF                      (m_acLcdGpio.Backlight_PORT)->BSRR  = (m_acLcdGpio.Backlight_PIN<<16);delay_nus(10)

//LCD Enable:PD4一个高脉冲作为LCD使能，将并行数据口上的数据在这个高脉冲的到来  再真正的写进LCD里
#define LCD_Enable                (m_acLcdGpio.Enable_PORT)->BSRR = m_acLcdGpio.Enable_PIN; ;delay_nus(80) ;(m_acLcdGpio.Enable_PORT)->BSRR = (m_acLcdGpio.Enable_PIN<<16)

// LCD RS Register: PD5
#define LCD_RS_DAT                (m_acLcdGpio.CMDDAT_PORT)->BSRR = (m_acLcdGpio.CMDDAT_PIN);delay_nus(10)    // PB5 set 1: LCD数据寄存器
#define LCD_RS_CMD                (m_acLcdGpio.CMDDAT_PORT)->BSRR  = (m_acLcdGpio.CMDDAT_PIN<<16);delay_nus(10)    // PB5 set 0: LCD指令寄存器


static void dvLCDBusInit(void)
{
   //BYTE cBusId = 0;
       //LCD_Enable
        GPIO_InitTypeDef  GPIO_InitStructure;
        GPIO_InitStructure.Pin =  m_acLcdGpio.Enable_PIN;
        GPIO_InitStructure.Speed = GPIO_SPEED_FAST;
        GPIO_InitStructure.Mode = GPIO_MODE_OUTPUT_PP;
        HAL_GPIO_Init(m_acLcdGpio.Enable_PORT, &GPIO_InitStructure);

      //LCD_CMD_DAT
        GPIO_InitStructure.Pin = m_acLcdGpio.CMDDAT_PIN;
        GPIO_InitStructure.Speed = GPIO_SPEED_FAST;
        GPIO_InitStructure.Mode = GPIO_MODE_OUTPUT_PP;
        HAL_GPIO_Init(m_acLcdGpio.CMDDAT_PORT, &GPIO_InitStructure);

	 //BackLight
        GPIO_InitStructure.Pin =   m_acLcdGpio.Backlight_PIN;
        GPIO_InitStructure.Speed = GPIO_SPEED_FAST;
        GPIO_InitStructure.Mode = GPIO_MODE_OUTPUT_PP;
        HAL_GPIO_Init(m_acLcdGpio.Backlight_PORT, &GPIO_InitStructure);

}



void dvLCDLineDraw(BYTE  cLine, BYTE cPostion, PBYTE string)
{

    BYTE cAddr = (cLine == 0) ? (0x80+cPostion) : (0xc0+cPostion);
    u8 temp=0;
    unsigned char i = 0;
    LCD_RS_CMD;
    temp=cAddr;
    dvDevicels595BusWrite(eBus74LS595LCD,&temp,1,FLG_595_LSB);        // data register address
    delay_nus(100);
    LCD_Enable;
    delay_nus(100);
    LCD_RS_DAT;
    while (*string && (i+cPostion < 16))
    {
    	  temp=*string;
        dvDevicels595BusWrite(eBus74LS595LCD,&temp,1,FLG_595_LSB);
        delay_nus(100);
        LCD_Enable;
        string++;
        i++;
    }

//    while (i < 16)
//    {
//    	temp=0x20;
//        dvDevicels595BusWrite(eBus74LS595LCD,&temp,1,FLG_595_LSB);
//        delay_nus(100);
//        LCD_Enable;
//        i++;
//    }
    
}

void dvLCDLineClear(BYTE  cLine, BYTE cPostion)
{
	BYTE cAddr = (cLine == 0) ? (0x80+cPostion) : (0xc0+cPostion);
    u8 temp=0;
    unsigned char i = 0;
    LCD_RS_CMD;
    temp=cAddr;
    dvDevicels595BusWrite(eBus74LS595LCD,&temp,1,FLG_595_LSB);        // data register address
    delay_nus(100);
    LCD_Enable;
    delay_nus(100);
    LCD_RS_DAT;
	
	while (i < 16)
    {
    	temp=0x20;
        dvDevicels595BusWrite(eBus74LS595LCD,&temp,1,FLG_595_LSB);
        delay_nus(100);
        LCD_Enable;
        i++;
    }
}

void BSP_LCD_1602_Init(void)
{

   //BSP_Gpio_High(egpioLCD_SW);
   delay_nms(50);

   BSP_595BusInit();
   dvLCDBusInit();
   u8 temp=0;
// the gpio is inited in GPIO_Configuration()
    LCD_RS_CMD;
    delay_nus(60);
    temp=0x38;
    dvDevicels595BusWrite(eBus74LS595LCD,&temp,1,FLG_595_LSB);        // display mode setting
    delay_nus(60);
    LCD_Enable;
    temp=0x0C;
    dvDevicels595BusWrite(eBus74LS595LCD,&temp,1,FLG_595_LSB);
    delay_nus(60);
    LCD_Enable;
    temp=0x06;
    dvDevicels595BusWrite(eBus74LS595LCD,&temp,1,FLG_595_LSB);
    delay_nus(60);
    LCD_Enable;
    temp=0x01;
    dvDevicels595BusWrite(eBus74LS595LCD,&temp,1,FLG_595_LSB);       // clearn the display
    delay_nus(60);
    LCD_Enable;
    temp=0x38;
    dvDevicels595BusWrite(eBus74LS595LCD,&temp,1,FLG_595_LSB);
    delay_nus(60);

 	dvLCDLineDraw(0,0,"                ");
	dvLCDLineDraw(1,0,"                ");
	
	LCD_Enable;
    delay_nms(60);      //delay. it will take  a moment time

}

void BSP_LCD_1602_LineTXTDraw(BYTE  cLine,BYTE cPostion,...)
{
    unsigned long   ulCount = 0;
    const char      *pcString;
    char m_acDrawString[16];
    va_list         args;
    char           i;
    // Start the varargs processing.
    va_start(args, cPostion);
    // Write message prefix as necessary...
    ulCount = 0;
    pcString = va_arg( args, const char *);
    //ulCount += sprintf( &m_acDrawString[ulCount], pcString,  args ); // kyq  (void *)
    ulCount += sprintf( &m_acDrawString[ulCount], pcString,  args ); // kyq  (void *)
    //SiiPlatformUartWrite( outString, ulCount );
    dvLCDLineDraw(cLine,cPostion,m_acDrawString);
    //va_end(vaArgP);
    va_end(args);
}



void BSP_LCD_1602_Draw(char* str1,char *str2,u32 timeuntil,u32 timecnt)
{
	if(timeuntil){

		if(str1!=NULL){
			memset(tempLCD1,0,16);
			memcpy(tempLCD1,str1,strlen(str1)>16?16:strlen(str1));
		}else
		{
			memset(tempLCD1,0,16);
		}
		if(str2!=NULL)
		{
			memset(tempLCD2,0,16);
			memcpy(tempLCD2,str2,strlen(str2)>16?16:strlen(str2));
		}else
		{
			memset(tempLCD2,0,16);
		}
		lcd_1602_temptimecnt=timecnt;
	}else
	{
		if(str1!=NULL)
		{
			memset(LCD1,0,16);
			memcpy(LCD1,str1,strlen(str1)>16?16:strlen(str1));
		}
		if(str2!=NULL)
		{
			memset(LCD2,0,16);//不知为啥清不掉之前数据
			memcpy(LCD2,str2,strlen(str2)>16?16:strlen(str2));
		}
		lcd_1602_timecnt=timecnt;
	}
	lcd_1602_timeuntil=timeuntil;
	BSP_LCD_1602_PROCESS();
}

u32 * BSP_GET_LCD_1602_Timecnt(){
	return &lcd_1602_timecnt;
}
u32 * BSP_GET_LCD_1602_Timeuntil(){
	return &lcd_1602_timeuntil;
}
char * BSP_GET_LCD_1602_LCD1(){
	return LCD1;
}
char * BSP_GET_LCD_1602_LCD2(){
	return LCD2;
}
void dvLCD_On(u8 bEn)
{
    if (bEn)
    {
      BL_ON;		
//	  dvLedOnSet(1<<elnBack_light);	
    }
    else
    {
        BL_OFF;
//		dvLedOffSet(1<<elnBack_light);//2020璺熼殢LCD涓�璧风伃銆傘�傘�?
    }
}
u8 powcnt=0;
void BSP_LCD_1602_PROCESS(){//单位100MS,需要放到100MS执行一次的循环里面

	dvLCDLineDraw(0,0,LCD1);
	dvLCDLineDraw(1,0,LCD2);
//	User_printf(("lcd_1602_timeuntil=%d",lcd_1602_timeuntil));

	if(lcd_1602_timeuntil==0){

		if((lcd_1602_timecnt>1)&&(lcd_1602_timecnt--)){//lcd_1602_timecnt:
		dvLCD_On(TRUE);
		//BSP_Gpio_High(egpioLCD_SW);//2021
	}else if((lcd_1602_timecnt>0)&&(lcd_1602_timecnt--))
	{
		dvLedAllOffSet(0xFFFFFFFF);//不包含电源灯,键盘锁
		CurProduct->LCDSTA=0;
	}
		else
	{
		if((CurProduct->Auto_StandBy_Time[0]==0)&&(CurProduct->IsPowOn[0]==1)){
			if(!HAL_GPIO_ReadPin(GPIOB,m_acLcdGpio.Backlight_PIN)){

			dvLCD_On(TRUE);
			//BSP_Gpio_High(egpioLCD_SW);//2021
			//User_printf(("lcd_1602_timeuntil=%d",lcd_1602_timeuntil));
			}
		}
//		else{
//			memset(LCD1,0,strlen(LCD1));
//			memset(LCD2,0,strlen(LCD2));
//			dvLCD_On(FALSE);
//			//BSP_Gpio_Low(egpioLCD_SW);//2021
//		}
	}

	}else{
//	User_printf(("timeuntil=%d",lcd_1602_timeuntil));//璋冭瘯鐢?
//	User_printf((LCD1));
//	User_printf((LCD2));
//	User_printf((tempLCD1));
//	User_printf((tempLCD2));
	if(lcd_1602_timeuntil==1){

        u8 temp=0;
        for(u8 i=0;i<16;i++){
        	temp|=tempLCD1[i];
        }
	//	User_printf(("tempLCD1=%s",&tempLCD1));
		if(temp){
	    memset(LCD1,0,16);
	    memcpy(LCD1,tempLCD1,16);
		}
		temp=0;
        for(u8 i=0;i<16;i++){
        	temp|=tempLCD2[i];
        }
		if(temp){
			memset(LCD2,0,16);
			memcpy(LCD2,tempLCD2,16);
		}
		lcd_1602_timecnt=lcd_1602_temptimecnt;
		lcd_1602_temptimecnt=0;
		{
			u8 temp1[18];
			u8 temp2[18];
			
			#if PRODUCT__ == PRODUCT_MFP62_V2
					u8 tx_edid_detail[50]={0};
					bsp_get_edid_audio_string(CurProduct->VideoInput[CurProduct->VideoOutput[0].OutVideoSrc].Edid,tx_edid_detail);
					sprintf(temp1,"IN:HDMI%d %s",CurProduct->VideoOutput[0].OutVideoSrc+1,tx_edid_detail);
					
					const char * resolution = Mdin620_Vid_To_String(CurProduct->VideoOutput[0].HActive);
					sprintf(temp2,"%s%s Vol:%d",CurProduct->VideoOutput[0].ForceDownScaleSet?"A":"S",resolution,CurProduct->VideoOutput[0].OutAudioVolume);
					
			#endif
		   if((memcmp(LCD1,temp1,strlen(LCD1))|memcmp(LCD2,temp2,strlen(LCD2)))==0){
			   CurProduct->LCDSTA=0;
		   }
		}
		}
	   lcd_1602_timeuntil--;
}
}


