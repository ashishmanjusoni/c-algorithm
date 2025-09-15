#ifndef __TM_HEAP__C
#define __TM_HEAP__C

#include<stdlib.h>
#include<tm_binary_Heap.h>

BinaryHeap * createBinaryHeap(int (*predicate)(void*,void*),bool *success)
{
BinaryHeap * binaryHeap;
if(success) *success=FAILED;
binaryHeap=(BinaryHeap*)malloc(sizeof(BinaryHeap));
if(!binaryHeap) return NULL;
binaryHeap->predicate=predicate;
binaryHeap->size=0;
binaryHeap->capacity=9;
binaryHeap->ptr=(void **)malloc(sizeof(void*)*10);
if(!binaryHeap->ptr) 
{
free(binaryHeap);
return NULL;
}
binaryHeap->ptr[binaryHeap->capacity]=NULL;
if(success) *success=SUCCESSFUL;
return binaryHeap;
}

int getSizeOfBinaryHeap(BinaryHeap *binaryHeap)
{
if(!binaryHeap) return 0;
return binaryHeap->size;
}

bool isBinaryHeapEmpty(BinaryHeap *binaryHeap)
{
return !binaryHeap || binaryHeap->size==0;
}

void ** getSegment(BinaryHeap *binaryHeap,int index)
{
int i,e;
void **ptr;
i=index/9;
ptr=binaryHeap->ptr;
for(e=1;e<=i;e++) ptr=ptr[9];
return ptr;
}

void heapify(BinaryHeap *binaryHeap,bool *success)
{
int ci,ri,e,f;
void **s_ri,**s_ci,*tmp;
if(success) *success=FAILED;
ci=binaryHeap->size-1;
while(ci>0)
{
ri=(ci-1)/2;
s_ri=getSegment(binaryHeap,ri);
s_ci=getSegment(binaryHeap,ci);
e=ri%9;
f=ci%9;
if(binaryHeap->predicate(s_ri[e],s_ci[f])>0)
{
tmp=s_ri[e];
s_ri[e]=s_ci[f];
s_ci[f]=tmp;
ci=ri;
}
else break;
}
if(success) *success=SUCCESSFUL;
}

void * addIntoBinaryHeap(BinaryHeap *binaryHeap,void *data,bool *success,int *err)
{
void **s,**p;
int i;
bool succ;
if(success) *success=FAILED;
if(!binaryHeap || !data ) return NULL;
s=getSegment(binaryHeap,binaryHeap->size);
if(binaryHeap->size>0 && binaryHeap->capacity%binaryHeap->size==0)
{
p=(void**)malloc(sizeof(void*)*10);
p[9]=NULL;
s[9]=p;
binaryHeap->capacity+=9;
}
i=binaryHeap->size%9;
s[i]=data;
binaryHeap->size++;
heapify(binaryHeap,&succ);
if(success) *success=SUCCESSFUL;
return data;
}

void * removeFromBinaryHeap(BinaryHeap *binaryHeap,bool *success,int *err)
{
void *data,*tmp;
void **segment,**s1,**s2;
int index,ri,lci,rci,swi,e,f;
data=NULL;
if(success) *success=FAILED;
if(!binaryHeap) return NULL;
if(binaryHeap->size<=0) return NULL;
index=binaryHeap->size-1;
segment=getSegment(binaryHeap,index);
data=binaryHeap->ptr[0];
binaryHeap->ptr[0]=segment[index%9];
binaryHeap->size--;
ri=0;
while(ri<index)
{
lci=(ri*2)+1;
if(lci>index) break;
rci=lci+1;
if(rci>index) swi=lci;
else
{
e=lci%9;
f=rci%9;
s1=getSegment(binaryHeap,lci);
s2=getSegment(binaryHeap,rci);
if(binaryHeap->predicate(s1[e],s2[f])<0) swi=lci;
else swi=rci;
}
e=ri%9;
f=swi%9;
s1=getSegment(binaryHeap,ri);
s2=getSegment(binaryHeap,swi);
if(binaryHeap->predicate(s1[e],s2[f])>0) 
{
tmp=s1[e];
s1[e]=s2[f];
s2[f]=tmp;
ri=swi;
}
else break;
}
if(success) *success=SUCCESSFUL;
return data;
}
void * elementAtTopInBinaryHeap(BinaryHeap *binaryHeap,bool *success)
{
void *data;
data=NULL;
if(success) *success=FAILED;
if(!binaryHeap) return data;
data=binaryHeap->ptr[0];
if(success) *success=SUCCESSFUL;
return data;
}

void * elementAtIndexInBinaryHeap(BinaryHeap *binaryHeap,int index,int *success)
{
int e;
void **segment;
void *data;
data=NULL;
if(success) *success=FAILED;
if(!binaryHeap) return NULL;
if(index<0 || index>binaryHeap->size) return NULL;
segment=getSegment(binaryHeap,index);
e=index%9;
data=segment[e];
if(success) *success=SUCCESSFUL;
return data;
}
void destroyBinaryHeap(BinaryHeap *binaryHeap)
{
void **ptr,**ptr1;
if(!binaryHeap) return;
ptr=binaryHeap->ptr;
while(ptr)
{
ptr1=ptr;
ptr=ptr[9];
free(ptr1);
}
free(binaryHeap);
}

void clearBinaryHeap(BinaryHeap *binaryHeap)
{
if(!binaryHeap) return;
binaryHeap->size=0;
binaryHeap->capacity=9;
}

#endif