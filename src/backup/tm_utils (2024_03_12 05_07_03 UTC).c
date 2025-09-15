#ifndef __TM_UTILS__C
#define __TM_UTILS__C
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<tm_utils.h>

void* findPartitionPoint(void *lb,void *ub,int es,int (*p2f)(void *,void *),int *success,int *error)
{
void *e,*f,*temp;
if(success) *success=FAILED;
if(error) *error=NO_ERROR;
if(lb==NULL || ub==NULL || p2f==NULL) 
{
if(error) *error=NULL_VALUE;
return NULL;
}
if(lb>ub) 
{
if(error) *error=OUT_OF_BOUND;
return NULL;
}
if(es<=0) 
{
if(error) *error=ELEM_SIZE_ZERO;
return NULL;
}
temp=malloc(es);
if(temp==NULL) 
{
if(error) *error=MEM_ALLOC_ERROR;
return NULL;
}
e=lb;
f=ub;
while(e<f)
{
while(e<ub && p2f(e,lb)>=0) e+=es;
while(p2f(f,lb)<0) f-=es;
if(e<f)
{
memcpy(temp,(const void *)e,es);
memcpy(e,(const void *)f,es);
memcpy(f,(const void *)temp,es);
}
else
{
memcpy(temp,(const void *)f,es);
memcpy(f,(const void *)lb,es);
memcpy(lb,(const void *)temp,es);
}
}
free(temp);
if(success) *success=SUCCESSFUL;
return f;
}

void merge(void *ptr,int lb1,int ub1,int lb2,int ub2,int es,int (*p2f)(void *,void *),int *success,int *error)
{
int i1,i2,i3,mid;
void *left,*right,*temp,*tempPtr;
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
i1=lb1;
i2=lb2;
i3=lb1;
temp=malloc(es*((lb1+ub2)+1));
if(temp==NULL) 
{
if(error) *error=MEM_ALLOC_ERROR;
return;
}
tempPtr=temp;
while(i1<=ub1 && i2<=ub2)
{
left=ptr+(i1*es);
right=ptr+(i2*es);
tempPtr=temp+(i3*es);
if(p2f(left,right)>0)
{
memcpy(tempPtr,(const void *)left,es);
i1++;
}
else
{
memcpy(tempPtr,(const void *)right,es);
i2++;
}
i3++;
}
while(i1<=ub1)
{
left=ptr+(i1*es);
tempPtr=temp+(i3*es);
memcpy(tempPtr,(const void *)left,es);
i1++;
i3++;
}
while(i2<=ub2)
{
left=ptr+(i2*es);
tempPtr=temp+(i3*es);
memcpy(tempPtr,(const void *)left,es);
i2++;
i3++;
}
i3=lb1;
while(i3<=ub2)
{
left=ptr+(i3*es);
tempPtr=temp+(i3*es);
memcpy(left,(const void *)tempPtr,es);
i3++;
}
free(temp);
if(success) *success=SUCCESSFUL;
}

void heapify(void *ptr,int lb,int ub,int es,int (*p2f)(void*,void *),int *success,int *error)
{
int y,ri,ci;
void *left,*right,*temp;
if(success) *success=FAILED;
if(error)*error=NO_ERROR;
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
if(error)*error=MEM_ALLOC_ERROR;
return;
}
y=lb+1;
while(y<=ub)
{
ci=y;
while(ci>lb)
{
ri=(ci-1)/2;
left=ptr+(ci*es);
right=ptr+(ri*es);
if(p2f(left,right)>0)
{
memcpy(temp,(const void *)left,es);
memcpy(left,(const void *)right,es);
memcpy(right,(const void *)temp,es);
ci=ri;
}
else break;
}
y++;
}
if(success) *success=SUCCESSFUL;
}

void adjustHeap(void *ptr,int lb,int ub,int es,int(*p2f) (void *,void*),int *success,int *error)
{
int ri,lci,rci,swi;
void *left,*right,*temp;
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
if(error)*error=MEM_ALLOC_ERROR;
return;
}
ri=lb;
while(ri<ub)
{ 
lci=(ri*2)+1;
if(lci>ub) break;
rci=lci+1;
if(rci>ub) swi=lci;
else
{
left=ptr+(lci*es);
right=ptr+(rci*es);
if(p2f(left,right)>0) swi=lci;
else swi=rci;
}
left=ptr+(swi*es);
right=ptr+(ri*es);
if(p2f(left,right)>0)
{
memcpy(temp,(const void *)left,es);
memcpy(left,(const void *)right,es);
memcpy(right,(const void *)temp,es);
ri=swi;
}
else break;
}
if(success) *success=SUCCESSFUL;
}

int isOperator(char c)
{
return c=='*'||c=='/'||c=='+'||c=='-';
}

int isOperand(char c)
{
return !isOperator(c);
}

int getPrecedenceLevelOfOperator(char c)
{
if(c=='*'||c=='/') return 2;
if(c=='+'||c=='-') return 1;
}

#endif