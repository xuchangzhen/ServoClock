#ifndef __CLOCKTIME_H
#define __CLOCKTIME_H

#include "stm32f10x.h"                  // Device header
#include "MyUSART.h"

#define TIME_LENTH 28U

//时间结构体
typedef struct {
	uint8_t   Second;
	uint8_t   Minite;
	uint8_t   Hour;
	uint16_t  Year;
	uint8_t   Mon;
	uint8_t   Day;
} ClockTime_t;

//显示模式
typedef enum {
	DISPLAY_YEAR,
	DISPLAY_MONTH,
    DISPLAY_HOUR,
    DISPLAY_MINUTE
} DisplayMode_t;

//extern uint8_t TimeValid;  //时间是否更新
extern DisplayMode_t DisplayMode;  //显示模式
extern uint8_t Current_Time[TIME_LENTH];  //当前时间
extern uint8_t Clock_Time[TIME_LENTH];    //时钟实际显示时间


uint8_t ClockTime_Parse(const char* Data);  //检验时间是否合法
uint8_t Get_MinAndSec(ClockTime_t* Time);   //获取分 秒
uint8_t Get_HourAndMin(ClockTime_t* Time);  //获取时 分
uint8_t Get_Year(ClockTime_t* Time);        //获取年份
uint8_t Get_MonAndDay(ClockTime_t* Time);   //获取月份 日期
uint8_t GetTime_Update(void);                   //获取时间更新信息
void ClockTime_Valid(const char* Data);     //时间是否可用

#endif
