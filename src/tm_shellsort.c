#ifndef __TM_SHELLSORT__C
#define __TM_SHELLSORT__C
#include<tm_sort.h>
#include<stdlib.h>
#include<string.h>

void shellSort(void *ptr,int lb,int ub,int es,int (*p2f)(void *,void *),int *success,int *error)
{
int y,j,num,diff;
void *temp,*left,*right;
if(success) *success=FAILED;
if(error) *error=NO_ERROR;
if(!ptr || !p2f)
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
if(!temp)
{
if(error) *error=MEM_ALLOC_ERROR;
return;
}
diff=((lb+ub)+1)/2;
while(diff>0)
{
y=diff;
while(y<=ub)
{
memcpy(temp,(const void*)ptr+(y*es),es);
j=y-diff;
while(j>=0 && p2f(temp,ptr+(j*es))>0)
{
memcpy(ptr+((j+diff)*es),(const void *)ptr+(j*es),es);
j-=diff;
}
memcpy(ptr+((j+diff)*es),(const void *)temp,es);
y+=diff;
}
diff/=2;
}
if(success) *success=SUCCESSFUL;
}

#endif