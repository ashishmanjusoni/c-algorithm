#include<stdio.h>
#include<stdlib.h>
#include<tm_common.h>
#include<tm_sort.h>

int myComparator(void *left,void *right)
{
int *l,*r;
l=(int *)left;
r=(int *)right;
return (*l)-(*r);
}

int main()
{
int *x,y,req;
int success,error;
printf("Enter req: ");
scanf("%d",&req);
fflush(stdin);
x=(int *)malloc(sizeof(int)*req);
for(y=0;y<req;y++)
{
printf("Enter a number: ");
scanf("%d",&x[y]);
fflush(stdin);
}
linearSort(x,0,req-1,sizeof(int),myComparator,&success,&error);
if(success)
{
for(y=0;y<req;y++)
{
printf("%d\n",x[y]);
}
}
else printf("Failed sort with errorno %d\n",error);
free(x);
return 0;
}