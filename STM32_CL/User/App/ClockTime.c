#include "ClockTime.h"
#include "string.h"

DisplayMode_t DisplayMode = DISPLAY_YEAR;
static ClockTime_t LastTime;
uint8_t TimeValid = 0;

uint8_t Current_Time[TIME_LENTH];  //当前时间
uint8_t Clock_Time[TIME_LENTH];    //时钟实际显示时间

//判断位数是否为数字
static uint8_t is_digit(uint8_t c) {
	if (c >= '0' && c <= '9') return 1;
	return 0;
}

//校验时钟数据
uint8_t ClockTime_Parse(const char* Data) {
	if (strcmp((char*)Current_Time, (char*)Clock_Time) == 0) return 0;  //时间未更新
	strcpy((char*)Current_Time, (char*)Clock_Time);
	
	uint8_t Second, Minite, Hour, Mon, Day;
	uint16_t Year;
	
	if (Data == 0) return 0;
	
	//检查位
	if (!is_digit(Data[0])  ||
		!is_digit(Data[1])  ||
		!is_digit(Data[3])  ||
		!is_digit(Data[4])  || 
		!is_digit(Data[6])  ||
		!is_digit(Data[7])  || 
		!is_digit(Data[9])  || 
		!is_digit(Data[10]) ||
		!is_digit(Data[11]) || 
		!is_digit(Data[12]) 
	) return 0;
	
	if (Data[2] != ':' || Data[5] != ':' || Data[8] != '/' || Data[13] != '/' || Data[16] != '.') return 0;
	
	Hour   = (Data[0] - '0') * 10 + Data[1] - '0';
	Minite = (Data[3] - '0') * 10 + Data[4] - '0';
	Second = (Data[6] - '0') * 10 + Data[7] - '0';
	Year   = (Data[9] - '0') * 1000 + (Data[10] - '0') * 100 + 
			 (Data[11] - '0') * 10 + Data[12] - '0';
	Mon    = (Data[14] - '0') * 10 + (Data[15] - '0');
	Day    = (Data[17] - '0') * 10 + (Data[18] - '0');
	
	
	if (Second >= 60 || Minite >= 60 || Hour >= 24) return 0;
	
	LastTime.Year   = Year;
	LastTime.Mon 	= Mon;
	LastTime.Day	= Day;
	LastTime.Hour 	= Hour;
	LastTime.Minite = Minite;
	LastTime.Second = Second;
	
	return 1;
}



//时间是否可用
void ClockTime_Valid(const char* Data){
	char* TimeData = strchr(Data, ':');
	if (TimeData == NULL) return ;
	if ( strlen(TimeData + 1) != 19 ) return ;  //检测字符串长度是否正确
	TimeValid = ClockTime_Parse(TimeData + 1);
	
}     				

uint8_t GetTime_Update(void) { ////获取时间更新信息
	ClockTime_Valid((char*)Clock_Time);
	uint8_t Flag = TimeValid;
	TimeValid = 0;
	return Flag;
}                   

//返回 分秒
uint8_t Get_MinAndSec(ClockTime_t* Time) {
	Time->Minite = LastTime.Minite;
	Time->Second = LastTime.Second;
	return 1;
}	

//返回 时分
uint8_t Get_HourAndMin(ClockTime_t* Time) {
	Time->Hour = LastTime.Hour;
	Time->Minite = LastTime.Minite;
	return 1;
}

//获取年份
uint8_t Get_Year(ClockTime_t* Time) {
	Time->Year = LastTime.Year;
	return 1;
}

//获取月份 日期
uint8_t Get_MonAndDay(ClockTime_t* Time){
	Time->Mon = LastTime.Mon;
	Time->Day = LastTime.Day;
	return 1;
}
