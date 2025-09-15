#include<stdio.h>
#include<tm_string.h>
int main()
{
char str1[22],str2[22];
printf("Enter string: ");
fgets(str1,22,stdin);
fflush(stdin);
str1[getStringLength(str1)-1]='\0';
printf("Enter string: ");
fgets(str2,22,stdin);
fflush(stdin);
str2[getStringLength(str2)-1]='\0';
printf("%d\n", equals(str1,str2));
return 0;
}