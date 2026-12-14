#ifndef _bsp_TM1623_H_
#define _bsp_TM1623_H_
#include "Product.h"

//显示亮度级别
#define LEVEL_OFF    0x80
#define LEVEL_1        0x88
#define LEVEL_2        0x89
#define LEVEL_4        0x8a
#define LEVEL_10      0x8b
#define LEVEL_11      0x8c
#define LEVEL_12      0x8d
#define LEVEL_13      0x8e
#define LEVEL_14      0x8f

typedef enum _TM1623_KEY_Value
{
	key_NO_KEY=0,
    key_K1_KS1=11,
	key_K1_KS2=12,
	key_K1_KS3=13,
	key_K1_KS4=14,
	key_K1_KS5=15,
	key_K1_KS6=16,
	key_K1_KS7=17,
	key_K1_KS8=18,
	key_K1_KS9=19,
	key_K1_KS10=10,
	key_K2_KS1=21,
	key_K2_KS2=22,
	key_K2_KS3=23,
	key_K2_KS4=24,
	key_K2_KS5=25,
	key_K2_KS6=26,
	key_K2_KS7=27,
	key_K2_KS8=28,
	key_K2_KS9=29,
	key_K2_KS10=20,
	key_K3_KS1=31,
	key_K3_KS2=32,
	key_K3_KS3=33,
	key_K3_KS4=34,
	key_K3_KS5=35,
	key_K3_KS6=36,
	key_K3_KS7=37,
	key_K3_KS8=38,
	key_K3_KS9=39,
	key_K3_KS10=30,
	key_Max=41,
} TM1623_KEY_Value;
#define TM1623_INSTANCES   1
unsigned char dvTM1623PwonSelfTest(void);
void Read_Key(unsigned char *key_value);
TM1623_KEY_Value TM1623_Read_KeyValue();
unsigned char TM1623_Get_KeyIndex(unsigned int key_value);

typedef enum _TM1623_LED_Value
{
	led_NO_LED=0,

    led_GRD1_SEG1=11,
    led_GRD1_SEG2=12,
    led_GRD1_SEG3=13,
    led_GRD1_SEG4=14,
    led_GRD1_SEG5=15,
    led_GRD1_SEG6=16,
    led_GRD1_SEG7=17,
    led_GRD1_SEG8=18,
    led_GRD1_SEG9=19,
    led_GRD1_SEG10=10,
    led_GRD1_SEG11=1,

    led_GRD2_SEG1=21,
    led_GRD2_SEG2=22,
    led_GRD2_SEG3=23,
    led_GRD2_SEG4=24,
    led_GRD2_SEG5=25,
    led_GRD2_SEG6=26,
    led_GRD2_SEG7=27,
    led_GRD2_SEG8=28,
    led_GRD2_SEG9=29,
    led_GRD2_SEG10=20,
    led_GRD2_SEG11=2,

    led_GRD3_SEG1=31,
    led_GRD3_SEG2=32,
    led_GRD3_SEG3=33,
    led_GRD3_SEG4=34,
    led_GRD3_SEG5=35,
    led_GRD3_SEG6=36,
    led_GRD3_SEG7=37,
    led_GRD3_SEG8=38,
    led_GRD3_SEG9=39,
    led_GRD3_SEG10=30,
    led_GRD3_SEG11=3,

    led_GRD4_SEG1=41,
    led_GRD4_SEG2=42,
    led_GRD4_SEG3=43,
    led_GRD4_SEG4=44,
    led_GRD4_SEG5=45,
    led_GRD4_SEG6=46,
    led_GRD4_SEG7=47,
    led_GRD4_SEG8=48,
    led_GRD4_SEG9=49,
    led_GRD4_SEG10=40,
    led_GRD4_SEG11=4,

    led_GRD5_SEG1=51,
    led_GRD5_SEG2=52,
    led_GRD5_SEG3=53,
    led_GRD5_SEG4=54,
    led_GRD5_SEG5=55,
    led_GRD5_SEG6=56,
    led_GRD5_SEG7=57,
    led_GRD5_SEG8=58,
    led_GRD5_SEG9=59,
    led_GRD5_SEG10=50,
    led_GRD5_SEG11=5,

    led_GRD6_SEG1=61,
    led_GRD6_SEG2=62,
    led_GRD6_SEG3=63,
    led_GRD6_SEG4=64,
    led_GRD6_SEG5=65,
    led_GRD6_SEG6=66,
    led_GRD6_SEG7=67,
    led_GRD6_SEG8=68,
    led_GRD6_SEG9=69,
    led_GRD6_SEG10=60,
    led_GRD6_SEG11=6,

    led_GRD7_SEG1=71,
    led_GRD7_SEG2=72,
    led_GRD7_SEG3=73,
    led_GRD7_SEG4=74,
    led_GRD7_SEG5=75,
    led_GRD7_SEG6=76,
    led_GRD7_SEG7=77,
    led_GRD7_SEG8=78,
    led_GRD7_SEG9=79,
    led_GRD7_SEG10=70,
    led_GRD7_SEG11=7,

	led_Max=80,
} TM1623_LED_Value;

extern u8 Toggle_Led_Buff[11];

void wLEDRegGPIO(DWORD RegGPIO);
void dvLedOnSet(DWORD wLedGPIO);
void dvLedOffSet(DWORD wLedGPIO);

// 得到哪些灯亮,除了电源指示灯
DWORD dvLedOnGet(void); //get 0:ligth On  1:  0:ligth Off
DWORD dvLedOffGet(void) ; //get 1:ligth On  0:  0:ligth Off
void dvLedToggleSet(DWORD wLedGPIO);
void dvLedAllOnSet(DWORD wLedGPIO);
void dvLedAllOffSet(DWORD wLedGPIO);
DWORD* dvLedAllStaGet();
void dvLed_Update(void);
void dvLed_Control_Once(unsigned int RegGPIO, unsigned int on);
void dvLed_Vol_Control(unsigned int Vol);
void dvLedOLEDOFF();
void dvLedpowerON();
void dvLedAllON();
void dvLedpowerOFF();
void dvLedAllOFF();
void dvLed_Toggle_Set(u8 Toggle);
void dvLed_Many_ToggleSet(u8 Toggle);
void dvLedOnControl(unsigned char len,...);
void dvLedOffControl(unsigned char len,...);
void dvLed_ToggleSet(unsigned char len,...);
void dvLedOn_Input_Only(unsigned char len,...);
void dvLedOn_Output_Only(unsigned char len,...);

#endif
