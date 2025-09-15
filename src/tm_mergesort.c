#ifndef __TM_MERGESORT__C
#define __TM_MERGESORT__C
#include<tm_stack.h>
#include<string.h>
#include<stdlib.h>
#include<tm_utils.h>
void mergeSort(void *ptr,int lb,int ub,int es,int (*p2f)(void *,void *),int *success,int *error)
{
struct LBUB
{
int lb,ub;
};
struct LBUB *lbub;
Stack *stack1,*stack2;
int a,b,mid;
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
stack1=createStack(success,error);
if(!success) return;
stack2=createStack(success,error);
if(!success) 
{
destroyStack(stack1);
return;
}
lbub=(struct LBUB*)malloc(sizeof(struct LBUB));
if(lbub==NULL)
{
if(error) *error=MEM_ALLOC_ERROR;
return;
}
lbub->lb=lb;
lbub->ub=ub;
pushOnStack(stack1,(void*)lbub,success,error);
if(!success) 
{
destroyStack(stack1);
destroyStack(stack2);
free(lbub);
return;
}
while(!isStackEmpty(stack1))
{
lbub=(struct LBUB*)popFromStack(stack1,success,error);
if(!success) 
{
destroyStack(stack1);
destroyStack(stack2);
free(lbub);
return;
}
a=lbub->lb;
b=lbub->ub;
pushOnStack(stack2,(void*)lbub,success,error);
if(!success) 
{
destroyStack(stack1);
destroyStack(stack2);
return;
}
mid=(a+b)/2;
if(mid+1<b)
{
lbub=(struct LBUB*)malloc(sizeof(struct LBUB));
if(lbub==NULL)
{
if(error) *error=MEM_ALLOC_ERROR;
destroyStack(stack1);
destroyStack(stack2);
return;
}
lbub->lb=mid+1;
lbub->ub=b;
pushOnStack(stack1,(void *)lbub,success,error);
if(!success) 
{
destroyStack(stack1);
destroyStack(stack2);
return;
}
}
if(a<mid)
{
lbub=(struct LBUB*)malloc(sizeof(struct LBUB));
if(lbub==NULL)
{
if(error) *error=MEM_ALLOC_ERROR;
return;
}
lbub->lb=a;
lbub->ub=mid;
pushOnStack(stack1,(void *)lbub,success,error);
if(!success) 
{
destroyStack(stack1);
destroyStack(stack2);
return;
}
}
}
while(!isStackEmpty(stack2))
{
lbub=(struct LBUB*)popFromStack(stack2,success,error);
if(!success) 
{
destroyStack(stack1);
destroyStack(stack2);
return;
}
a=lbub->lb;
b=lbub->ub;
free(lbub);
mid=(a+b)/2;
merge(ptr,a,mid,mid+1,b,es,p2f,success,error);
if(!success) 
{
destroyStack(stack1);
destroyStack(stack2);
return;
}
}
if(success) *success=SUCCESSFUL;
destroyStack(stack1);
destroyStack(stack2);
}

void mergeSortWithRecursion(void *ptr,int lb,int ub,int es,int (*p2f)(void *,void *),int *success,int *error)
{
int mid;
if(lb<ub)
{
mid=(lb+ub)/2;
mergeSortWithRecursion(ptr,lb,mid,es,p2f,success,error);
mergeSortWithRecursion(ptr,mid+1,ub,es,p2f,success,error);
merge(ptr,lb,mid,mid+1,ub,es,p2f,success,error);
}
}
#endif