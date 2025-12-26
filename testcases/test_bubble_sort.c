#include<stdio.h>
#include<stdlib.h>
#include<tm_sort.h>
#include<tm_common.h>
int myComparator(void *left,void *right)
{
int *l,*r;
l=(int *)left;
r=(int *)right;
return (*r)-(*l);
}
int main()
{
int *x,y,req;
int success,error;
printf("Enter requirement: ");
scanf("%d",&req);
fflush(stdin);
if(req<=0)
{
printf("Invalid requirement\n");
return 0;
}
x=(int *)malloc(sizeof(int)*req);
if(x==NULL) 
{
printf("Failed to allocat memory\n");
return 0;
}
for(y=0;y<req;y++)
{
printf("Enter a number: ");
scanf("%d",&x[y]);
fflush(stdin);
}
bubbleSort(x,0,req-1,sizeof(int),myComparator,&success,&error);
if(success)
{
for(y=0;y<req;y++)
{
printf("%d\n",x[y]);
}
}
else printf("Sort has been failed\n");
free(x);
return 0;
}