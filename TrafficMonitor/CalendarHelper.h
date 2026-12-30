#pragma once
#define CALENDAR_WIDTH 7
#define CALENDAR_HEIGHT 6

struct DayTraffic
{
	int day;
	__int64 up_traffic;
	__int64 down_traffic;
	bool mixed;
	CRect rect;

	__int64 traffic() const
	{
		return up_traffic + down_traffic;
	}
};

class CCalendarHelper
{
public:
	CCalendarHelper();
	~CCalendarHelper();

	//Whether it is a leap year
	static bool IsLeapYear(int year);
	//Calculate day of week from date (0~6: Sunday~Saturday)
	static int CaculateWeekDay(int y, int m, int d);
	//Calculate number of days in a month
	static int DaysInMonth(int year, int month);

	//Get calendar data for the specified month and store it in array calendar
	//If sunday_first is true, treat Sunday as the first day of the week; otherwise treat Monday as the first day
	static void GetCalendar(int year, int month, DayTraffic calendar[CALENDAR_HEIGHT][CALENDAR_WIDTH], bool sunday_first = true);

};

