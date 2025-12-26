#ifndef __TM_QUICKSORT__C
#define __TM_QUICKSORT__C
#include<tm_common.h>
#include<stdlib.h>
#include<string.h>
#include<tm_stack.h>
#include<tm_sort.h>
#include<tm_utils.h>
#include<stdio.h>
void quickSort(void *ptr,int lb,int ub,int es, int (*p2f)(void *,void *),int *success,int *error)
{
struct LBUB
{
void *lb,*ub;
};
struct LBUB *lbub;
Stack *stack;
void *a,*b,*pp;
if(success) *success=FAILED;
if(error) *error=NO_ERROR;
if(ptr==NULL || p2f==NULL)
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
stack=createStack(success,error);
if(!success) return;
a=ptr+(lb*es);
b=ptr+(ub*es);
lbub=(struct LBUB*)malloc(sizeof(struct LBUB));
if(lbub==NULL)
{
if(error) *error=MEM_ALLOC_ERROR;
return;
}
lbub->lb=a;
lbub->ub=b;
pushOnStack(stack,(void *)lbub,success,error);
if(!success) return;
while(!isStackEmpty(stack))
{
lbub=(struct LBUB*)popFromStack(stack,success,error);
if(!success)
{
destroyStack(stack);
return;
}
a=lbub->lb;
b=lbub->ub;
pp=findPartitionPoint(a,b,es,p2f,success,error);
if(!success) 
{
destroyStack(stack);
if(error) *error=NULL_VALUE;
return;
}
if(pp+es<b)
{
lbub=(struct LBUB*)malloc(sizeof(struct LBUB));
if(lbub==NULL)
{
if(error) *error=MEM_ALLOC_ERROR;
return;
}
lbub->lb=pp+es;
lbub->ub=b;
pushOnStack(stack,(void*)lbub,success,error);
if(!success)
{
destroyStack(stack);
return;
}
}
if(a<pp-es)
{
lbub=(struct LBUB*)malloc(sizeof(struct LBUB));
if(lbub==NULL)
{
if(error) *error=MEM_ALLOC_ERROR;
return;
}
lbub->lb=a;
lbub->ub=pp-es;
pushOnStack(stack,(void *)lbub,success,error);
if(!success)
{
destroyStack(stack);
return;
}
}
}
if(success) *success=SUCCESSFUL;
destroyStack(stack);
}

void quickSortWithRecursion(void *ptr,int lowerBound,int upperBound,int es,int (*p2f)(void *,void *),int *success,int *error)
{
int succ;
void *lb,*ub,*pp;
if(success) *success=FAILED;
if(error) *error=NO_ERROR;
if(ptr==NULL || p2f==NULL)
{
if(error) *error=NULL_VALUE;
return;
}
if(es<=0) 
{
if(error) *error=ELEM_SIZE_ZERO;
return;
}
if(lowerBound>=upperBound) return;
lb=ptr+(lowerBound*es);
ub=ptr+(upperBound*es);
pp=findPartitionPoint(lb,ub,es,p2f,&succ,error);
quickSortWithRecursion(ptr,lb-ptr,(pp-es)-ptr,es,p2f,success,error);
quickSortWithRecursion(ptr,(pp+es)-ptr,ub-ptr,es,p2f,success,error);
}
#endif
