#include<stdio.h>
#include<tm_time.h>
int main()
{
char d[50],e[4];
int mm,dd,yy;
Date *date,*cur_date;
mm=-100;
dd=-230;
yy=-53;
date=now();
dateToString(d,"yyyy-MM-dd hh:mm:ss",date);
printf("Date: %s",d);
return 0;
}