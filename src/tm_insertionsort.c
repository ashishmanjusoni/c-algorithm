#ifndef __TM_INSERTIONSORT__C
#define __TM_INSERTIONSORT__C
#include<tm_common.h>
#include<stdlib.h>
#include<string.h>
#include<tm_sort.h>
void insertionSort(void *ptr,int lb,int ub,int es,int (*p2f)(void *,void *),int *success,int *error)
{
void *y,*j,*ele,*temp,*ep;
if(success) *success=FAILED;
if(error) *error=NO_ERROR;
if(ptr==NULL) 
{
if(error) *error=NULL_VALUE;
return;
}
if(lb>=ub) 
{
if(error) *error=OUT_OF_BOUND;
return;
}
if(es<=0) 
{
if(error) *error=ELEM_SIZE_ZERO;
return;
}
if(p2f==NULL) 
{
if(error) *error=NULL_VALUE;
return;
}
temp=malloc(es);
if(temp==NULL) 
{
if(error) *error=MEM_ALLOC_ERROR;
return;
}
ele=malloc(es);
if(ele==NULL)
{
free(temp); 
if(error) *error=MEM_ALLOC_ERROR;
return;
}
ep=ptr+(ub*es);
y=ptr+es;
while(y<=ep)
{
memcpy(ele,(const void *)y,es);
j=y-es;
while(j>=ptr && p2f(ele,j)>0)
{
memcpy(j+es,(const void*)j,es);
j-=es;
}
memcpy(j+es,(const void*)ele,es);
y+=es;
}
free(temp);
free(ele);
if(success) *success=SUCCESSFUL;
}
#endif