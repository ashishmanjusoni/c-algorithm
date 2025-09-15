#ifndef __TM_LINEAR_SORT__C
#define __TM_LINEAR_SORT__C
#include<tm_common.h>
#include<stdlib.h>
#include<string.h>
#include<tm_sort.h>
void linearSort(void *ptr,int lb,int ub,int es,int (*p2f)(void *,void *),int *success,int *error)
{
void *left,*right,*temp,*iep,*oep;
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
iep=ptr+(ub*es);
oep=ptr+((ub-1)*es);
left=ptr;
while(left<=oep)
{
right=left+es;
while(right<=iep)
{
if(p2f(left,right)<0)
{
memcpy(temp,(const void *)left,es);
memcpy(left,(const void *)right,es);
memcpy(right,(const void *)temp,es);
}
right+=es;
}
left+=es;
}
free(temp);
if(success) *success=SUCCESSFUL;
}
#endif