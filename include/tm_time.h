#ifndef __TM_TIME__H
#define __TM_TIME__H
#include<tm_const.h>
#include<tm_err.h>
#include<tm_common.h>
#include<time.h>

typedef struct __$_tm_time
{
struct tm *tm;
}Date;

Date * now();
void dateToString(char *str,const char *format,Date *date);
int day(Date *date);
int month(Date *date);
int year(Date *date);
int dayOfWeek(Date *date);
int dayOfYear(Date *date);
int hour(Date *date);
int minute(Date *date);
int second(Date *date);
char * ampm(Date *date);
void monthName(char *mn,Date *date);
void dayOfWeekName(char *wn,Date *date);
Date * addDays(Date *date,int days);
Date * addMonths(Date *date,int months);
Date * addYears(Date *date,int years);
#endif
