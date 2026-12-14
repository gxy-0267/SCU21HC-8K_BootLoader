
#include "bsp_TM1623.h"
#include "bsp_spi.h"
#include "stdarg.h"
static void TM1623_Write_Cmd(unsigned char cmd);

/***********************************************************************************************
*Function Name: Read_Key
*Purpose      : Read the key number which has been pressed
*params       : none
*return       : the number of the key. 0-8.  "return 0" represents no key has been pressed.
***********************************************************************************************/
static void TM1623_Read_Key(unsigned char *key_value)
{
   dvDeviceSPIBusRead(eSPIBusTM1623,0x42,5,key_value,FLG_SPI_NORMAL|FLG_SPI_LSB);
}
void  Read_Key(unsigned char *key_value)
{
  TM1623_Read_Key((unsigned char *)key_value);
}
TM1623_KEY_Value TM1623_Read_KeyValue()
{
    unsigned char key_value[5]={0,0,0,0,0};
    TM1623_Read_Key((unsigned char *)key_value);
    for(char i=0;i<5;i++){
        if(key_value[i]!=0){
            switch(i){
            case 0:{
            switch(key_value[i]){
                case 1:return key_K1_KS1;
                case 2:return key_K2_KS1;
                case 4:return key_K3_KS1;
                case 8:return key_K1_KS2;
                case 16:return key_K2_KS2;
                case 32:return key_K3_KS2;
            }
                break;
            }
            case 1:{
                switch(key_value[i]){
                    case 1:return key_K1_KS3;
                    case 2:return key_K2_KS3;
                    case 4:return key_K3_KS3;
                    case 8:return key_K1_KS4;
                    case 16:return key_K2_KS4;
                    case 32:return key_K3_KS4;
                }
                break;
            }
            case 2:{
                switch(key_value[i]){
                    case 1:return key_K1_KS5;
                    case 2:return key_K2_KS5;
                    case 4:return key_K3_KS5;
                    case 8:return key_K1_KS6;
                    case 16:return key_K2_KS6;
                    case 32:return key_K3_KS6;
                }
                break;
            }
            case 3:{
                switch(key_value[i]){
                    case 1:return key_K1_KS7;
                    case 2:return key_K2_KS7;
                    case 4:return key_K3_KS7;
                    case 8:return key_K1_KS8;
                    case 16:return key_K2_KS8;
                    case 32:return key_K3_KS8;
                }
                break;
            }
            case 4:{
                switch(key_value[i]){
                    case 1:return key_K1_KS9;
                    case 2:return key_K2_KS9;
                    case 4:return key_K3_KS9;
                    case 8:return key_K1_KS10;
                    case 16:return key_K2_KS10;
                    case 32:return key_K3_KS10;
                }
                break;
                }

            }
        }
    }
    return key_NO_KEY;
}

unsigned char TM1623_Get_KeyIndex(unsigned int key_value)
{
    if (key_value == 0)
    {
        return key_NO_KEY;
    }
    for (char i = 0; i < key_Max; i++)
    {
        if (key_value & (1 << i))
        {
            return i ;
        }
    }
}

/***********************************************************************************************
*Function Name: Write_Dat
*Purpose      : Write data to the location specified
*params       : addr  ------the address,0x00 to 0x0f
        dat   ------the data,segment code
*return       : none
***********************************************************************************************/
void TM1623_Write_Data( unsigned char addr,unsigned char dat)
{

  TM1623_Write_Cmd(0x44);
  dvDeviceSPIBusWrite(eSPIBusTM1623,0xc0|addr,1,&dat,FLG_SPI_NORMAL|FLG_SPI_LSB);
}

void TM1623_Write_Cmd(unsigned char cmd)
{
     dvDeviceSPIBusWrite(eSPIBusTM1623,cmd,0,&cmd,FLG_SPI_NORMAL|FLG_SPI_LSB);
}

static DWORD m_wLEDGPIO = 0;  // 1:ligth on  0：ligth off
static unsigned short m_wLedReg[14] = {0};
static u8 LED_INIT=0;

void dvLedOnControl(unsigned char len,...)
{
    unsigned int id=0;
    va_list         args;
    va_start(args,len);
    for(u8 i=0;i<len;i++){
        id=va_arg(args,unsigned int);
        if(id % 8){
            m_wLedReg[id / 8] |= (BIT(((id % 8) - 1)));
        }else{
            m_wLedReg[(id / 8) - 1] |= (BIT(7));
        }
    }
    va_end(args);
    dvLed_Update( );
}

void dvLedOffControl(unsigned char len,...)
{
    unsigned int id=0;
    va_list         args;
    va_start(args,len);
    for(u8 i=0;i<len;i++){
        id=va_arg(args,unsigned int);
        if(id % 8){
            m_wLedReg[id / 8] &= (~BIT(((id % 8) - 1)));
        }else{
            m_wLedReg[(id / 8) - 1] &= (~BIT(7));
        }
    }
    va_end(args);
    dvLed_Update( );
}

void dvLedOn_Input_Only(unsigned char len,...)
{
    unsigned int id=0;
    va_list         args;
    va_start(args,len);
    m_wLedReg[0] &= 0x90;
    m_wLedReg[2] &= 0xCF;
    for(u8 i=0;i<len;i++){
        id=va_arg(args,unsigned int);
        if(id % 8){
            m_wLedReg[id / 8] |= (BIT(((id % 8) - 1)));
        }else{
            m_wLedReg[(id / 8) - 1] |= (BIT(7));
        }
    }
    va_end(args);
    dvLed_Update( );
}

void dvLedOn_Output_Only(unsigned char len,...)
{
    unsigned int id=0;
    va_list         args;
    va_start(args,len);
    m_wLedReg[2] &= 0xB0;
    for(u8 i=0;i<len;i++){
        id=va_arg(args,unsigned int);
        if(id % 8){
            m_wLedReg[id / 8] |= (BIT(((id % 8) - 1)));
        }else{
            m_wLedReg[(id / 8) - 1] |= (BIT(7));
        }
    }
    va_end(args);
    dvLed_Update( );
}

// 翻转指定的灯,其他等不变
void dvLed_ToggleSet(unsigned char len,...)
{
    static u8 Toggle = 0;
    unsigned int id=0;
    va_list         args;
    va_start(args,len);
    m_wLedReg[2] &= 0xB0;
    Toggle = (Toggle + 1) % 2;
    for(u8 i=0;i<len;i++){
        id=va_arg(args,unsigned int);
        if(Toggle){
            if(id % 8){
                m_wLedReg[id / 8] |= (BIT(((id % 8) - 1)));
            }else{
                m_wLedReg[(id / 8) - 1] |= (BIT(7));
            }
        }else{
            if(id % 8){
                m_wLedReg[id / 8] &= (~BIT(((id % 8) - 1)));
            }else{
                m_wLedReg[(id / 8) - 1] &= (~BIT(7));
            }
        }
    }
    va_end(args);
    dvLed_Update( );
}

u8 Toggle_Led_Buff[11] = {0};

void dvLed_Many_ToggleSet(u8 Toggle){
    
    static u8 Toggle1 = 0, Last_Led_Status = 0;
    u8 i = 0;
    
    if(Toggle1 < Toggle){
        Last_Led_Status = 0;
        if(Toggle%2)
            Last_Led_Status = 1;
    }
    
    Toggle1 = Toggle;
    
    if(Last_Led_Status) 
    {
        Toggle = (Toggle + 1)% 2;
    }else{
        Toggle = Toggle % 2;
    }
    while(Toggle_Led_Buff[i]){
        //User_printf(("Toggle_Led_Buff[i] = %d", Toggle_Led_Buff[i]));
        if(!Toggle){
            if(Toggle_Led_Buff[i] % 8){
                m_wLedReg[Toggle_Led_Buff[i] / 8] |= (BIT(((Toggle_Led_Buff[i] % 8) - 1)));
            }else{
                m_wLedReg[(Toggle_Led_Buff[i] / 8) - 1] |= (BIT(7));
            }
        }else{
            if(Toggle_Led_Buff[i] % 8){
                m_wLedReg[Toggle_Led_Buff[i] / 8] &= (~BIT(((Toggle_Led_Buff[i] % 8) - 1)));
            }else{
                m_wLedReg[(Toggle_Led_Buff[i] / 8) - 1] &= (~BIT(7));
            }
        }
        i++;
    }
    dvLed_Update( );
}

// 翻转指定的灯,其他等不变
void dvLed_Toggle_Set(u8 Toggle)
{
    //static u8 Toggle = 1;
    static u8 LedReg[2] = {0};
    
    //Only seven bits after the reverse m_wLedReg[0] and m_wLedReg[2]       反转m_wLedReg[0]、m_wLedReg[2]后七位中置一的位 x1001010 -> x0110101
    Toggle = Toggle % 2;
    
    if(((m_wLedReg[0] & 0x7F) > 0) || ((m_wLedReg[2] & 0x7F) > 0)){
        LedReg[0] = (m_wLedReg[0] & 0x80) | (m_wLedReg[0] & 0x7F); //& 0x6F;
        LedReg[1] = (m_wLedReg[2] & 0x80) | (m_wLedReg[2] & 0x7F); //& 0x7F;
    }
    
    if(Toggle){
        m_wLedReg[0] = m_wLedReg[0] & 0x80;
        m_wLedReg[2] = m_wLedReg[2] & 0x80;
    }else{
        m_wLedReg[0] = LedReg[0];
        m_wLedReg[2] = LedReg[1];
    }
    //User_printf(("m_wLedReg[0] = %x, m_wLedReg[0] = %x", m_wLedReg[0], m_wLedReg[2]));
    dvLed_Update( );
}


void dvLed_Update(void){
    if(LED_INIT==0){
        TM1623_Write_Cmd(0x03);             //0x03设置为7位11段模式//0x00 4位14段
        TM1623_Write_Cmd(LEVEL_2);
        //TM1623_Write_Cmd((CurProduct->TM1623_LED_LEVEL&0x80)?CurProduct->TM1623_LED_LEVEL:LEVEL_14);         //调节亮度
        for(LED_INIT=0;LED_INIT<14;LED_INIT++)
        {
            TM1623_Write_Data(LED_INIT,0x00);
        }
    }
    
    TM1623_Write_Data(0x00,m_wLedReg[0]);//8
    TM1623_Write_Data(0x01,0xFF);//0
    TM1623_Write_Data(0x02,m_wLedReg[2]);//8
    TM1623_Write_Data(0x03,m_wLedReg[3]);//2
    TM1623_Write_Data(0x04,m_wLedReg[4]);//6
    TM1623_Write_Data(0x05,0xFF);//0
    TM1623_Write_Data(0x06,m_wLedReg[6]);//1
    TM1623_Write_Data(0x07,0xFF);//0
    TM1623_Write_Data(0x08,m_wLedReg[8]);//7
    TM1623_Write_Data(0x09,0xFF);//0
    TM1623_Write_Data(0x0A,m_wLedReg[10]);//3
    TM1623_Write_Data(0x0B,0xFF);//0
    TM1623_Write_Data(0x0C,m_wLedReg[12]);//1
    TM1623_Write_Data(0x0D,0xFF);//0
}
void dvLed_Control_Once(unsigned int RegGPIO, unsigned int on){
    u8 duan = 0,wei = 0;
    if(LED_INIT==0){
        TM1623_Write_Cmd(0x03);             //0x03设置为7位11段模式//0x00 4位14段
        TM1623_Write_Cmd(LEVEL_2);
        //TM1623_Write_Cmd((CurProduct->TM1623_LED_LEVEL&0x80)?CurProduct->TM1623_LED_LEVEL:LEVEL_14);         //调节亮度
        for(LED_INIT=0;LED_INIT<14;LED_INIT++)
        {
            TM1623_Write_Data(LED_INIT,0x00);
        }
    }
    
    duan = RegGPIO / 8;
    wei = RegGPIO  % 8;
    if(wei){
        wei -= 1;
    }else{
        duan -= 1;
        wei = 7;
    }
    
    //User_printf(("m_wLedReg[%d] = %d", duan, wei));
    
    if(on)
    {
        m_wLedReg[duan]|=(BIT(wei));
    }else
    {
        m_wLedReg[duan]&=(~BIT(wei));
    }
    //User_printf(("m_wLedReg[%d] = %x", duan, m_wLedReg[duan]));
    switch(duan){
        case 0 :TM1623_Write_Data(0x00,m_wLedReg[0]);break;
        case 2 :TM1623_Write_Data(0x02,m_wLedReg[2]);break;
        case 3 :TM1623_Write_Data(0x03,m_wLedReg[3]);break;
        case 4 :TM1623_Write_Data(0x04,m_wLedReg[4]);break;
        case 6 :TM1623_Write_Data(0x06,m_wLedReg[6]);break;
        case 8 :TM1623_Write_Data(0x08,m_wLedReg[8]);break;
        case 10 :TM1623_Write_Data(0x0A,m_wLedReg[10]);break;
        case 12:TM1623_Write_Data(0x0C,m_wLedReg[12]);break;
    }
    //8
//    TM1623_Write_Data(0x01,0xFF);//0
//    TM1623_Write_Data(0x02,m_wLedReg[2]);//8
//    TM1623_Write_Data(0x03,m_wLedReg[3]);//2
//    TM1623_Write_Data(0x04,m_wLedReg[4]);//6
//    TM1623_Write_Data(0x05,0xFF);//0
//    TM1623_Write_Data(0x06,m_wLedReg[6]);//1
//    TM1623_Write_Data(0x07,0xFF);//0
//    TM1623_Write_Data(0x08,m_wLedReg[8]);//7
//    TM1623_Write_Data(0x09,0xFF);//0
//    TM1623_Write_Data(0x0A,m_wLedReg[10]);//3
//    TM1623_Write_Data(0x0B,0xFF);//0
//    TM1623_Write_Data(0x0C,m_wLedReg[12]);//1
//    TM1623_Write_Data(0x0D,0xFF);//0
}

void dvLed_Vol_Control(unsigned int Vol){
    if(Vol>99){
        Vol = 0;
    }
    switch(Vol/6)
    {
        case 0:  m_wLedReg[8] = 0x00; m_wLedReg[10] = 0x00; break;
        case 1:  m_wLedReg[8] = 0x00; m_wLedReg[10] = 0x04; break;
        case 2:  m_wLedReg[8] = 0x00; m_wLedReg[10] = 0x06; break;
        case 3:  m_wLedReg[8] = 0x00; m_wLedReg[10] = 0x07; break;
        case 4:  m_wLedReg[8] = 0x40; m_wLedReg[10] = 0x07; break;
        case 5: m_wLedReg[8] = 0x60; m_wLedReg[10] = 0x07; break;
        case 6: m_wLedReg[8] = 0x70; m_wLedReg[10] = 0x07; break;
        case 7: m_wLedReg[8] = 0x78; m_wLedReg[10] = 0x07; break;
        case 8: m_wLedReg[8] = 0x7C; m_wLedReg[10] = 0x07; break;
        case 9: m_wLedReg[8] = 0x7E; m_wLedReg[10] = 0x07; break;
        case 10: m_wLedReg[8] = 0x7F; m_wLedReg[10] = 0x07; break;
    }
    TM1623_Write_Data(0x08,m_wLedReg[8]);//8
    TM1623_Write_Data(0x0A,m_wLedReg[10]);//3
}




DWORD* dvLedAllStaGet(){
return &m_wLEDGPIO;
}

// 设置指定的灯亮,其他未指定的不变
void dvLedOnSet(DWORD wLedGPIO)
{
    m_wLEDGPIO |= wLedGPIO;
    wLEDRegGPIO(m_wLEDGPIO);
}

void dvLedOffSet(DWORD wLedGPIO)
{
    m_wLEDGPIO &= (~wLedGPIO);
    wLEDRegGPIO(m_wLEDGPIO);
}

// 得到哪些灯亮,除了电源指示灯
// return - 为1 亮
DWORD dvLedOnGet(void)  //get 0:ligth On  1:  0:ligth Off
{
    // // 0: 亮,1 : 不亮
    DWORD  LedOnState;
    LedOnState=(~m_wLEDGPIO);  //  0:ligth On  1:  0:ligth Off
    return LedOnState;
}
DWORD dvLedOffGet(void)  //get 1:ligth On  0:  0:ligth Off
{
    // // 0: 亮,1 : 不亮
    DWORD  LedOnState;
    LedOnState=(~m_wLEDGPIO);  //  0:ligth On  1:  0:ligth Off
    return ~LedOnState;
}
// 翻转指定的灯,其他等不变
void dvLedToggleSet(DWORD wLedGPIO)
{
    m_wLEDGPIO=(m_wLEDGPIO^wLedGPIO);
    wLEDRegGPIO(m_wLEDGPIO);

}
// 设置指定的灯亮,未指定的都不亮 // not change the power led
void dvLedAllOnSet(DWORD wLedGPIO)
{
    DWORD wPowerLED;
    wPowerLED = (m_wLEDGPIO&((1<<	elnINPOWER))); // not change the power led
    m_wLEDGPIO &= wLedGPIO;     //先把其他位都清零，要指定的灯不变
    m_wLEDGPIO |=  wLedGPIO;        //把要指定的灯置1，因为置1表示灯亮
    m_wLEDGPIO |= wPowerLED;        //还原两位不变的电源灯
    wLEDRegGPIO(m_wLEDGPIO);
}
// 设置指定的灯亮,未指定的都不亮 // not change the power led
void dvLedAllOffSet(DWORD wLedGPIO)
{
    DWORD wPowerLED;
    wPowerLED = (m_wLEDGPIO&((1<<	elnINPOWER))); // not change the power led
    m_wLEDGPIO &=(~ wLedGPIO);      //先把其他位都清零，要指定的灯不变
    m_wLEDGPIO |= wPowerLED;        //还原两位不变的电源灯
    wLEDRegGPIO(m_wLEDGPIO);
}


void dvLedAllStaSet(DWORD wLedGPIO){
	m_wLEDGPIO=wLedGPIO;
	wLEDRegGPIO(m_wLEDGPIO);
}
void appLedSetStart(void)
{
}
void dvLedAllOFF()
{
	if(LED_INIT==0)
	{
		TM1623_Write_Cmd(0x03);             //0x03设置为7位11段模式//0x00 4位14段
		TM1623_Write_Cmd(LEVEL_14);
		//TM1623_Write_Cmd((CurProduct->TM1623_LED_LEVEL&0x80)?CurProduct->TM1623_LED_LEVEL:LEVEL_14);         //调节亮度
		for(LED_INIT=0;LED_INIT<14;LED_INIT++)
		{
			TM1623_Write_Data(LED_INIT,0x00);
		}
    }
	
	for(u8 i=0;i<=0x0D;i++)
	{
		for(u8 j=0;j<=8;j++)
		{
			m_wLedReg[i] &= (~BIT(j));
		}
	}
	
	TM1623_Write_Data(0x00,m_wLedReg[0]&0xFF);
	TM1623_Write_Data(0x01,m_wLedReg[0]>>8);
	TM1623_Write_Data(0x02,m_wLedReg[1]&0xFF);
	TM1623_Write_Data(0x03,m_wLedReg[1]>>8);
	TM1623_Write_Data(0x04,m_wLedReg[2]&0xFF);
	TM1623_Write_Data(0x05,m_wLedReg[2]>>8);
	TM1623_Write_Data(0x06,m_wLedReg[3]&0xFF);
	TM1623_Write_Data(0x07,m_wLedReg[3]>>8);
	TM1623_Write_Data(0x08,m_wLedReg[4]&0xFF);
	TM1623_Write_Data(0x09,m_wLedReg[4]>>8);
	TM1623_Write_Data(0x0A,m_wLedReg[5]&0xFF);
	TM1623_Write_Data(0x0B,m_wLedReg[5]>>8);
	TM1623_Write_Data(0x0C,m_wLedReg[6]&0xFF);
	TM1623_Write_Data(0x0D,m_wLedReg[6]>>8);
}

void wLEDRegGPIO( unsigned int RegGPIO)
{
//    return;
	if(LED_INIT==0)
	{
		TM1623_Write_Cmd(0x03);             //0x03设置为7位11段模式//0x00 4位14段
		TM1623_Write_Cmd(LEVEL_14);
		//TM1623_Write_Cmd((CurProduct->TM1623_LED_LEVEL&0x80)?CurProduct->TM1623_LED_LEVEL:LEVEL_14);         //调节亮度
		for(LED_INIT=0;LED_INIT<14;LED_INIT++)
		{
			TM1623_Write_Data(LED_INIT,0x00);
		}
    }

    unsigned char i = 0;
    for (i = 0; i < eLedInvalid ; i++)
    {
        if((RegGPIO&BIT(i)) == 0)               //根据m_wLEDGPIO这个变量的每位对应的是0来给T1623原理图中实际控制灯的引脚也写0
        {
            switch (i)
            {
            case elnIN1:
	            m_wLedReg[1]&=(~BIT(0));
 	            m_wLedReg[0]|=(BIT(0));
            	break;
            case elnIN2:
                m_wLedReg[1]&=(~BIT(2));
                m_wLedReg[0]|=(BIT(2));
            	break;
            case elnIN3:
            	m_wLedReg[1]&=(~BIT(4));
                m_wLedReg[0]|=(BIT(4));
            	break;
            case elnIN4:
            	m_wLedReg[1]&=(~BIT(1));
                m_wLedReg[0]|=(BIT(1));
            	break;
            case elnIN5:
            	m_wLedReg[1]&=(~BIT(3));
                m_wLedReg[0]|=(BIT(3));
            	break;
            case elnIN6:
            	m_wLedReg[1]&=(~BIT(5));
                m_wLedReg[0]|=(BIT(5));
            	break;
            case elnINMENU:
            	m_wLedReg[1]&=(~BIT(6));
                m_wLedReg[0]|=(BIT(6));
            	break;
            case elnINCORRECT:
            	m_wLedReg[1]&=(~BIT(7));
                m_wLedReg[0]|=(BIT(7));
            	break;

            case elnINERROR:
            	m_wLedReg[1]&=(~BIT(8));
                m_wLedReg[0]|=(BIT(8));
            	break;
            case elnINMUTE:
            	m_wLedReg[2]&=(~BIT(1));
                m_wLedReg[2]|=(BIT(0));
            	break;
            case elnINTIMING:
            	m_wLedReg[2]&=(~BIT(3));
                m_wLedReg[2]|=(BIT(2));
            	break;
			case elnINVOLUP:
            	m_wLedReg[2]&=(~BIT(5));
                m_wLedReg[2]|=(BIT(4));
            	break;
			case elnINVOLDN:
            	m_wLedReg[2]&=(~BIT(7));
                m_wLedReg[2]|=(BIT(6));
            	break;
            case elnINPOWER:
				BSP_Gpio_High(egpioPower_Led_SW);
                m_wLedReg[2]&=(~BIT(8));
            	break;
			default:
				break;
            }
        }
        else            //根据m_wLEDGPIO这个变量的每位对应的是1来给T1623原理图中实际控制灯的引脚也写1
        {
        	 switch (i)
            {
             case elnIN1:
 	            m_wLedReg[1]|=(BIT(0));
            	m_wLedReg[0]&=(~BIT(0));
             	break;
             case elnIN2:
                 m_wLedReg[1]|=(BIT(2));
                 m_wLedReg[0]&=(~BIT(2));
             	break;
             case elnIN3:
             	m_wLedReg[1]|=(BIT(4));
             	m_wLedReg[0]&=(~BIT(4));
             	break;
             case elnIN4:
             	m_wLedReg[1]|=(BIT(1));
             	m_wLedReg[0]&=(~BIT(1));
             	break;
             case elnIN5:
             	m_wLedReg[1]|=(BIT(3));
             	m_wLedReg[0]&=(~BIT(3));
             	break;
             case elnIN6:
             	m_wLedReg[1]|=(BIT(5));
             	m_wLedReg[0]&=(~BIT(5));
             	break;
             case elnINMENU:
             	m_wLedReg[1]|=(BIT(6));
             	m_wLedReg[0]&=(~BIT(6));
             	break;
             case elnINCORRECT:
             	m_wLedReg[1]|=(BIT(7));
             	m_wLedReg[0]&=(~BIT(7));
             	break;

             case elnINERROR:
             	m_wLedReg[1]|=(BIT(8));
             	m_wLedReg[0]&=(~BIT(8));
             	break;
             case elnINMUTE:
             	m_wLedReg[2]|=(BIT(1));
             	m_wLedReg[2]&=(~BIT(0));
             	break;
             case elnINTIMING:
             	m_wLedReg[2]|=(BIT(3));
             	m_wLedReg[2]&=(~BIT(2));
             	break;
			case elnINVOLUP:
            	m_wLedReg[2]|=(BIT(5));
                m_wLedReg[2]&=(~BIT(4));
            	break;
			case elnINVOLDN:
            	m_wLedReg[2]|=(BIT(7));
                m_wLedReg[2]&=(~BIT(6));
            	break;
             case elnINPOWER:
            	BSP_Gpio_Low(egpioPower_Led_SW);
                m_wLedReg[2]|=(BIT(8));
             	break;
			default:
				break;
			}
        }
		
    }

	TM1623_Write_Data(0x00,m_wLedReg[0]&0xFF);
	TM1623_Write_Data(0x01,m_wLedReg[0]>>8);
	TM1623_Write_Data(0x02,m_wLedReg[1]&0xFF);
	TM1623_Write_Data(0x03,m_wLedReg[1]>>8);
	TM1623_Write_Data(0x04,m_wLedReg[2]&0xFF);
	TM1623_Write_Data(0x05,m_wLedReg[2]>>8);
	TM1623_Write_Data(0x06,m_wLedReg[3]&0xFF);
	TM1623_Write_Data(0x07,m_wLedReg[3]>>8);
	TM1623_Write_Data(0x08,m_wLedReg[4]&0xFF);
	TM1623_Write_Data(0x09,m_wLedReg[4]>>8);
	TM1623_Write_Data(0x0A,m_wLedReg[5]&0xFF);
	TM1623_Write_Data(0x0B,m_wLedReg[5]>>8);
	TM1623_Write_Data(0x0C,m_wLedReg[6]&0xFF);
	TM1623_Write_Data(0x0D,m_wLedReg[6]>>8);
}


void dvLedpowerON(){
	
    return;
	if(LED_INIT==0){
    TM1623_Write_Cmd(0x00);             //0x03设置为7位11段模式//0x00 4位14段
    TM1623_Write_Cmd(LEVEL_14);
    //TM1623_Write_Cmd((CurProduct->TM1623_LED_LEVEL&0x80)?CurProduct->TM1623_LED_LEVEL:LEVEL_14);         //调节亮度
    for(LED_INIT=0;LED_INIT<14;LED_INIT++)
    {
        TM1623_Write_Data(LED_INIT,0x00);
    }
    }

	  m_wLedReg[0]=0;
  	  m_wLedReg[1]=0;
      TM1623_Write_Data(0x00,m_wLedReg[0]&0xFF);
      TM1623_Write_Data(0x01,m_wLedReg[0]>>8);
      TM1623_Write_Data(0x02,m_wLedReg[1]&0xFF);
      TM1623_Write_Data(0x03,m_wLedReg[1]>>8);
      TM1623_Write_Data(0x04,m_wLedReg[2]&0xFF);
      TM1623_Write_Data(0x05,m_wLedReg[2]>>8);
      TM1623_Write_Data(0x06,m_wLedReg[3]&0xFF);
      TM1623_Write_Data(0x07,m_wLedReg[3]>>8);
      TM1623_Write_Data(0x08,m_wLedReg[4]&0xFF);
      TM1623_Write_Data(0x09,m_wLedReg[4]>>8);
      TM1623_Write_Data(0x0A,m_wLedReg[5]&0xFF);
      TM1623_Write_Data(0x0B,m_wLedReg[5]>>8);
      TM1623_Write_Data(0x0C,m_wLedReg[6]&0xFF);
      TM1623_Write_Data(0x0D,m_wLedReg[6]>>8);   
}

void dvLedpowerOFF(){
	
    return;
	if(LED_INIT==0){
    TM1623_Write_Cmd(0x00);             //0x03设置为7位11段模式//0x00 4位14段
    TM1623_Write_Cmd(LEVEL_14);//TM1623_Write_Cmd((CurProduct->TM1623_LED_LEVEL&0x80)?CurProduct->TM1623_LED_LEVEL:LEVEL_14);         //调节亮度
    for(LED_INIT=0;LED_INIT<14;LED_INIT++)
    {
        TM1623_Write_Data(LED_INIT,0x00);
    }
    }
	
	m_wLedReg[0]=BIT(11);
    m_wLedReg[1]=0;
    TM1623_Write_Data(0x00,m_wLedReg[0]&0xFF);
    TM1623_Write_Data(0x01,m_wLedReg[0]>>8);
    TM1623_Write_Data(0x02,m_wLedReg[1]&0xFF);
    TM1623_Write_Data(0x03,m_wLedReg[1]>>8);
    TM1623_Write_Data(0x04,m_wLedReg[2]&0xFF);
    TM1623_Write_Data(0x05,m_wLedReg[2]>>8);
    TM1623_Write_Data(0x06,m_wLedReg[3]&0xFF);
    TM1623_Write_Data(0x07,m_wLedReg[3]>>8);
    TM1623_Write_Data(0x08,m_wLedReg[4]&0xFF);
    TM1623_Write_Data(0x09,m_wLedReg[4]>>8);
    TM1623_Write_Data(0x0A,m_wLedReg[5]&0xFF);
    TM1623_Write_Data(0x0B,m_wLedReg[5]>>8);
    TM1623_Write_Data(0x0C,m_wLedReg[6]&0xFF);
    TM1623_Write_Data(0x0D,m_wLedReg[6]>>8);   
}

void dvLedOLEDON(){
	
    return;
	if(LED_INIT==0){
    TM1623_Write_Cmd(0x00);             //0x03设置为7位11段模式//0x00 4位14段
    TM1623_Write_Cmd(LEVEL_14);//TM1623_Write_Cmd((CurProduct->TM1623_LED_LEVEL&0x80)?CurProduct->TM1623_LED_LEVEL:LEVEL_14);         //调节亮度
    for(LED_INIT=0;LED_INIT<14;LED_INIT++)
    {
        TM1623_Write_Data(LED_INIT,0x00);
    }
    }
	
      if(CurProduct->IsPowOn){
	    m_wLedReg[0]&=(~BIT(11));
      } 
	    m_wLedReg[0]|=0x03FF;
    	m_wLedReg[1]|=(BIT(10));
        TM1623_Write_Data(0x00,m_wLedReg[0]&0xFF);
        TM1623_Write_Data(0x01,m_wLedReg[0]>>8);
        TM1623_Write_Data(0x02,m_wLedReg[1]&0xFF);
        TM1623_Write_Data(0x03,m_wLedReg[1]>>8);
        TM1623_Write_Data(0x04,m_wLedReg[2]&0xFF);
        TM1623_Write_Data(0x05,m_wLedReg[2]>>8);
        TM1623_Write_Data(0x06,m_wLedReg[3]&0xFF);
        TM1623_Write_Data(0x07,m_wLedReg[3]>>8);
        TM1623_Write_Data(0x08,m_wLedReg[4]&0xFF);
        TM1623_Write_Data(0x09,m_wLedReg[4]>>8);
        TM1623_Write_Data(0x0A,m_wLedReg[5]&0xFF);
        TM1623_Write_Data(0x0B,m_wLedReg[5]>>8);
        TM1623_Write_Data(0x0C,m_wLedReg[6]&0xFF);
        TM1623_Write_Data(0x0D,m_wLedReg[6]>>8);   
        
}

void dvLedOLEDOFF(){
    
    for(LED_INIT=0;LED_INIT<14;LED_INIT++)
    {
        TM1623_Write_Data(LED_INIT,0x00);
    }
}




