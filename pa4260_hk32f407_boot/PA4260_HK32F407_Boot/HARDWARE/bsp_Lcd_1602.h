//
// FILE: dvLcd.h
//
//
//
//
//
#ifndef _BSP_LCD_1602_H_
#define _BSP_LCD_1602_H_
#include "Product.h"

void BSP_LCD_1602_Init(void);
void BSP_LCD_1602_LineDraw(BYTE  cLine,BYTE cPostion, PBYTE string);
void dvLCDLineClear(BYTE  cLine, BYTE cPostion);
void BSP_LCD_1602_LineTXTDraw(BYTE  cLine,BYTE cPostion,...);
void BSP_LCD_1602_Draw(char* str1,char *str2,u32 timeuntil,u32 timecnt);
void BSP_LCD_1602_On(u8 bEn);
void BSP_LCD_1602_PROCESS();//单位100MS,需要放到100MS执行一次的循环里面

u32 * BSP_GET_LCD_1602_Timeuntil();
u32 * BSP_GET_LCD_1602_Timecnt();
char * BSP_GET_LCD_1602_LCD1();
char * BSP_GET_LCD_1602_LCD2();
void dvLCD_On(u8 bEn);
#endif




