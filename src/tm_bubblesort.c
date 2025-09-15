#ifndef __TM_BUBBLESORT__C
#define __TM_BUBBLESORT__C
#include<tm_common.h>
#include<stdlib.h>
#include<string.h>
#include<tm_sort.h>
void bubbleSort(void *ptr,int lb,int ub,int es, int (*p2f)(void *,void *),int *success,int *error)
{
void *left,*right,*temp,*oep;
if(success) *success=FAILED;
if(error) *error=NO_ERROR;
if(ptr==NULL)
{
if(error) *error=NULL_VALUE; 
return;
}
if(p2f==NULL) 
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
temp=malloc(es);
if(temp==NULL) 
{
if(error) *error=MEM_ALLOC_ERROR;
return;
}
oep=ptr+((ub-1)*es);
while(oep>=ptr)
{
left=ptr;
right=left+es;
while(left<=oep)
{
if(p2f(left,right)<0)
{
memcpy(temp,(const void *)left,es);
memcpy(left,(const void *)right,es);
memcpy(right,(const void *)temp,es);
}
left+=es;
right+=es;
}
oep-=es;
}
free(temp);
if(success) *success=SUCCESSFUL;
}
#endif