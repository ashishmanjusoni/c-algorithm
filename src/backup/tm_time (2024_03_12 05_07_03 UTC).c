#ifndef __TM_TIME__C
#define __TM_TIME__C

#include<stdlib.h>
#include<tm_time.h>
#include<time.h>
#include<string.h>
#include<stdio.h>

struct tm * tm_localtime(const time_t *timer,struct tm *t)
{
struct tm *tm;
tm=localtime(timer);
t->tm_mday=tm->tm_mday;
t->tm_mon=tm->tm_mon;
t->tm_year=tm->tm_year;
t->tm_hour=tm->tm_hour;
t->tm_min=tm->tm_min;
t->tm_sec=tm->tm_sec;
t->tm_wday=tm->tm_wday;
t->tm_yday=tm->tm_yday;
t->tm_isdst=tm->tm_isdst;
return t;
}

Date * now()
{
Date *date;
time_t t;
date=(Date*)malloc(sizeof(Date));
if(!date) return NULL;
time(&t);
date->tm=(struct tm*)malloc(sizeof(struct tm));
tm_localtime(&t,date->tm);
return date;
}

int countCharactor(const char *e ,char c)
{
int l;
l=0;
while(*e==c)
{
l++;
e++;
}
return l;
}

void dateToString(char *str,const char *format,Date *date)
{
const char *e;
char tmp[10];
int l,y;
if(!date || !date->tm || !str) return;
if(!format) strcpy(str,(const char *)asctime(date->tm));
else 
{
str[0]='\0';
e=format;
while(*e)
{
// dd
l=countCharactor(e,'d');
if(l==2)
{
sprintf(tmp,"%d",date->tm->tm_mday);
strcat(str,tmp);
e+=l;
continue;
}
else if(l==1) return;
// delimeter (-,/)
if(!((*e>=65 && *e<=91) || (*e>=97 && *e<=122)))
{
sprintf(tmp,"%c",*e);
strcat(str,tmp);
e++;
continue;
}
// MM
l=countCharactor(e,'M');
if(l==2)
{
sprintf(tmp,"%d",date->tm->tm_mon+1);
strcat(str,tmp);
e+=l;
continue;
}
else if(l==1) return;
// yyyy or yy
l=countCharactor(e,'y');
y=date->tm->tm_year+1900;
if(l==4)
{
sprintf(tmp,"%d",y);
strcat(str,tmp);
e+=l;
continue;
}
else if(l==2)
{
sprintf(tmp,"%d",y%100);
strcat(str,tmp);
e+=l;
continue;
}
// hh
l=countCharactor(e,'h');
if(l==2)
{
sprintf(tmp,"%d",date->tm->tm_hour);
strcat(str,tmp);
e+=l;
continue;
}
else if(l==1) return;
// mm
l=countCharactor(e,'m');
if(l==2)
{
sprintf(tmp,"%d",date->tm->tm_min);
strcat(str,tmp);
e+=l;
continue;
}
else if(l==1) return;
// ss
l=countCharactor(e,'s');
if(l==2)
{
sprintf(tmp,"%d",date->tm->tm_sec);
strcat(str,tmp);
e+=l;
continue;
}
else if(l==1) return;
}
// while loop ends here
}
// else block ends here
}

int day(Date *date)
{
if(!date || !date->tm) return -1;
return date->tm->tm_mday;
}
int month(Date *date)
{
if(!date || !date->tm) return -1;
return date->tm->tm_mon+1;
}
int year(Date *date)
{
if(!date || !date->tm) return -1;
return date->tm->tm_year+1900;
}
int dayOfWeek(Date *date)
{
if(!date || !date->tm) return -1;
return date->tm->tm_wday+1;
}
int dayOfYear(Date *date)
{
if(!date || !date->tm) return -1;
return date->tm->tm_yday;
}
int hour(Date *date)
{
if(!date || !date->tm) return -1;
return date->tm->tm_hour;
}
int minute(Date *date)
{
if(!date || !date->tm) return -1;
return date->tm->tm_min;
}
int second(Date *date)
{
if(!date || !date->tm) return -1;
return date->tm->tm_sec;
}
char * ampm(Date *date)
{
if(!date || !date->tm) return NULL;
char *str;
str=malloc(sizeof(char*)*3);
strftime(str,3,"%p",date->tm);
return str;
}
void monthName(char *mn,Date *date)
{
if(!date || !date->tm || !mn) return;
strftime(mn,12,"%B",date->tm);
}
void dayOfWeekName(char *wn,Date *date)
{
if(!date || !date->tm || !wn) return;
strftime(wn,12,"%A",date->tm);
}

Date * addDays(Date *date,int days)
{
time_t now;
Date *cur_date;
if(!date || !date->tm) return date;
now=mktime(date->tm);
now+=(days*24*60*60);
cur_date=(Date*)malloc(sizeof(Date));
cur_date->tm=(struct tm*)malloc(sizeof(struct tm));
tm_localtime(&now,cur_date->tm);
return cur_date;
}

bool isLeapYear(int year)
{
if(year%400==0) return true;
if(year%100==0) return false;
if(year%4==0) return true;
return false;
}

int _getDaysWhenSubtractMonths(Date *date,int months,int *mnt)
{
int f,e,days,year;
year=date->tm->tm_year;
e=date->tm->tm_mon-1;
f=-1;
days=0;
while(f>=months)
{
days+=mnt[e];
e--;
if(e<0) 
{
e=11;
year--;
if(isLeapYear(year)) mnt[1]=29;
else mnt[1]=28;
}
f--;
}
return days*(-1);
}

int _getDaysWhenAddMonths(Date *date,int months,int *mnt)
{
int f,e,days,year;
year=date->tm->tm_year;
e=date->tm->tm_mon+1;
f=1;
days=0;
while(f<=months)
{
days+=mnt[e];
e++;
if(e>11) 
{
e=0;
year++;
if(isLeapYear(year)) mnt[1]=29;
else mnt[1]=28;
}
f++;
}
return days;
}

Date * addMonths(Date *date,int months)
{
int mnt[12]={31,28,31,30,31,30,31,31,30,31,30,31};
int year,days;
if(!date || !date->tm) return date;
year=date->tm->tm_year;
if(isLeapYear(year)) mnt[1]=29;
if(months<0) days=_getDaysWhenSubtractMonths(date,months,mnt);
else if(months>0) days=_getDaysWhenAddMonths(date,months,mnt);
return addDays(date,days);
}

int _getDaysWhenSubtractYears(Date *date,int years)
{
int e,days,cy;
e=-1;
days=0;
cy=date->tm->tm_year;
while(e>=years)
{
if(isLeapYear(cy)) days+=366;
else days+=365;
e--;
cy--;
}
return days*(-1);
}

int _getDaysWhenAddYears(Date *date,int years)
{
int e,days,cy;
e=1;
days=0;
cy=date->tm->tm_year;
while(e<=years)
{
if(isLeapYear(cy)) days+=366;
else days+=365;
e++;
cy++;
}
return days;
}

Date * addYears(Date *date,int years)
{
int days;
if(years<0) days=_getDaysWhenSubtractYears(date,years);
else days=_getDaysWhenAddYears(date,years);
return addDays(date,days);
}

#endif