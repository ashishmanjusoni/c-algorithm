#ifndef __TM_RADIX_SORT_C
#define __TM_RADIX_SORT_C
#include<stdlib.h>
#include<tm_sort.h>
#define BUFFER_SIZE 10
void radix_sort(int *x,int size)
{
int **buffer;
int **buffer2;
int i;
int max;
int min;
int dc;
int e;
int f;
int y;
int buffer_index;
int *front;
int *front2;
int *rare;
int *rare2;
int j;
int k;

// for negative number
front2=(int*)malloc(sizeof(int)*BUFFER_SIZE);
rare2=(int*)malloc(sizeof(int)*BUFFER_SIZE);
for(i=0;i<BUFFER_SIZE;i++) front2[i]=rare2[i]=-1;
buffer2=(int **)malloc(sizeof(int*)*BUFFER_SIZE);
for(i=0;i<BUFFER_SIZE;i++) buffer2[i]=(int*)malloc(sizeof(int)*size);

// for positive number
front=(int*)malloc(sizeof(int)*BUFFER_SIZE);
rare=(int*)malloc(sizeof(int)*BUFFER_SIZE);
for(i=0;i<BUFFER_SIZE;i++) front[i]=rare[i]=-1;
buffer=(int **)malloc(sizeof(int*)*BUFFER_SIZE);
for(i=0;i<BUFFER_SIZE;i++) buffer[i]=(int*)malloc(sizeof(int)*size);
min=x[0];
max=x[0];
for(i=1;i<size;i++)
{
if(max<x[i]) max=x[i];
if(min>x[i]) min=x[i];
}

// for negative number
min=min*(-1);
if(min>max)
{
dc=1;
while(min>9)
{
dc++;
min/=10;
}
}
else
{
dc=1;
while(max>9)
{
dc++;
max/=10;
}
}
for(e=1,f=10,y=1;y<=dc;y++,e*=10,f*=10)
{
for(i=0;i<size;i++)
{
if(x[i]<0)
{
x[i]*=(-1);
buffer_index=(x[i]%f)/e;
x[i]*=(-1);
buffer2[buffer_index][++front2[buffer_index]]=x[i];
}
else
{
buffer_index=(x[i]%f)/e;
buffer[buffer_index][++front[buffer_index]]=x[i];
}
}
k=0;
for(j=BUFFER_SIZE-1;j>=0;j--)
{
while(front2[j]!=rare2[j])
{
x[k++]=buffer2[j][++rare2[j]];
if(front2[j]==rare2[j]) front2[j]=rare2[j]=-1;
}
}
for(j=0;j<BUFFER_SIZE;j++)
{
while(front[j]!=rare[j])
{
x[k++]=buffer[j][++rare[j]];
if(front[j]==rare[j]) front[j]=rare[j]=-1;
}
}
}
free(front2);
free(rare2);
free(front);
free(rare);
for(i=0;i<BUFFER_SIZE;i++) free(buffer2[i]);
free(buffer2);
for(i=0;i<BUFFER_SIZE;i++) free(buffer[i]);
free(buffer);
}
#endif
