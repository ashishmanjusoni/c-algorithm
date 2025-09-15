#ifndef __TM_HEAP_SORT__C
#define __TM_HEAP_SORT__C
#include<tm_sort.h>
#include<tm_utils.h>
#include<stdlib.h>
#include<string.h>
void heapSort(void *ptr,int lowerBound,int upperBound,int es,int(*p2f)(void*,void*),int *success,int *error)
{
int y,lb,ub;
void *temp,*start;
if(success) *success=FAILED;
if(error) *error=NO_ERROR;
if(!ptr||!p2f) 
{
if(error) *error=NULL_VALUE;
return;
}
if(lowerBound>=upperBound)
{
if(error) *error=OUT_OF_BOUND;
return;
}
if(es<=0)
{
if(error) *error=ELEM_SIZE_ZERO;
return;
}
temp=malloc(es);
if(temp==NULL)
{
if(error) *error=MEM_ALLOC_ERROR;
return;
}
start=ptr+(lowerBound*es);
lb=0;
ub=(upperBound-lowerBound);
heapify(start,lb,ub,es,p2f,success,error);
if(!success) return;
y=ub;
while(y>lb)
{
memcpy(temp,(const void *)start+(lb*es),es);
memcpy(start+(lb*es),(const void *)start+(y*es),es);
memcpy(start+(y*es),(const void *)temp,es);
y--;
adjustHeap(start,lb,y,es,p2f,success,error);
}
if(success) *success=SUCCESSFUL;
}

#endif