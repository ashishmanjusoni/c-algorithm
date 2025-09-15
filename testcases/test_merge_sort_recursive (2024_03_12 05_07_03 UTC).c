#include<stdio.h>
#include<stdlib.h>
#include<tm_common.h>
#include<tm_sort.h>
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
printf("Enter req: ");
scanf("%d",&req);
fflush(stdin);
x=(int*)malloc(sizeof(int)*req);
for(y=0;y<req;y++)
{
printf("Enter a number: ");
scanf("%d",&x[y]);
fflush(stdin);
}
mergeSortWithRecursion(x,0,req-1,sizeof(int),myComparator,&success,&error);
printf("Merge sort\n");
if(success)
{
for(y=0;y<req;y++)
{
printf("%d\n",x[y]);
}
}
else printf("Sort failed\n");
return 0;
}