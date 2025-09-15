#ifndef __TM_HEAP__C
#define __TM_HEAP__C
#include<tm_heap.h>
#include<stdlib.h>

Heap * createHeap(int (*predicate)(void*,void*),bool *success)
{
bool succ;
Heap *heap;
if(success) *success=FAILED;
if(!predicate) return NULL;
heap=(Heap*)malloc(sizeof(Heap));
heap->array=createArray(&succ);
if(!succ) 
{
free(heap);
return NULL;
}
heap->predicate=predicate;
if(success) *success=SUCCESSFUL;
return heap;
}
void destroyHeap(Heap *heap)
{
if(!heap) return;
destroyArray(heap->array);
free(heap);
}
void clearHeap(Heap * heap)
{
if(!heap) return;
clearArray(heap->array);
}
bool isHeapEmpty(Heap *heap)
{
if(!heap) return true;
return isArrayEmpty(heap->array);
}
int getSizeOfHeap(Heap *heap)
{
if(!heap) return 0;
return getSizeOfArray(heap->array);
}
void * addIntoHeap(Heap *heap,void *data,bool *success)
{
bool succ;
Array *array;
int ri,ci;
void *left,*right;
if(success) *success=FAILED;
if(!heap || !data || !heap->array || !heap->predicate) return NULL;
array=heap->array;
addElementIntoArray(array,(void*)data,&succ);
if(!succ) return data;
ci=array->size-1;
while(ci>0)
{
ri=(ci-1)/2;
left=getElementFromArray(array,ri);
right=getElementFromArray(array,ci);
if(heap->predicate(left,right)>0)
{
setElementIntoArray(array,left,ci,&succ);
setElementIntoArray(array,right,ri,&succ);
ci=ri;
}
else break;
}
if(success) *success=SUCCESSFUL;
return data;
}
void removeFromHeap(Heap *heap,bool *success)
{
bool succ;
Array *array;
int ri,lci,rci,swi,ub;
void *left,*right,*data;
if(success) *success=FAILED;
if(!heap || !heap->array || !heap->predicate || heap->array->size<=0) return;
array=heap->array;
data=getElementFromArray(array,0);
setElementIntoArray(array,getElementFromArray(array,array->size-1),0,&succ);
array->size--;
ri=0;
ub=array->size-1;
while(ri<ub)
{
lci=(ri*2)+1;
if(lci>ub) break;
rci=lci+1;
if(rci>ub) swi=lci;
else 
{
left=getElementFromArray(array,lci);
right=getElementFromArray(array,rci);
if(heap->predicate(left,right)<0) swi=lci;
else swi=rci;
}
left=getElementFromArray(array,ri);
right=getElementFromArray(array,swi);
if(heap->predicate(left,right)>0)
{
setElementIntoArray(array,left,swi,&succ);
setElementIntoArray(array,right,ri,&succ);
ri=swi;
}
else break;
}
if(success) *success=SUCCESSFUL;
}

void * elementAtTopInHeap(Heap *heap)
{
if(!heap) return NULL;
return getElementFromArray(heap->array,0);
}

void * getElementFromHeap(Heap *heap,int index)
{
if(!heap) return NULL;
if(index<0 || index>=getSizeOfHeap(heap)) return NULL;
return getElementFromArray(heap->array,index);
}

void updateElementInHeap(Heap *heap,void *data,int index,bool *success)
{
bool succ,goDown,doNothing;
int ci,ri,ub,lci,rci,swi;
void *left,*right;
if(success) *success=FAILED;
if(!heap || !data) return;
if(index<0 || index>=getSizeOfHeap(heap)) return;
setElementIntoArray(heap->array,data,index,&succ);
ci=index;
ri=(ci-1)/2;
doNothing=false;
goDown=false;
left=getElementFromArray(heap->array,ci);
right=getElementFromArray(heap->array,ri);
if(heap->predicate(left,right)>0) goDown=true;
else if(heap->predicate(left,right)==0) doNothing=true;
if(!doNothing)
{
if(goDown) // logic to go downwards
{
ri=index;
ub=heap->array->size-1;
while(ri<ub)
{
lci=(ri*2)+1;
if(lci>ub) break;
rci=lci+1;
if(rci>ub) swi=lci;
else 
{
left=getElementFromArray(heap->array,lci);
right=getElementFromArray(heap->array,rci);
if(heap->predicate(left,right)<0) swi=lci;
else swi=rci;
}
left=getElementFromArray(heap->array,ri);
right=getElementFromArray(heap->array,swi);
if(heap->predicate(left,right)>0)
{
setElementIntoArray(heap->array,left,swi,&succ);
setElementIntoArray(heap->array,right,ri,&succ);
ri=swi;
}
else break;
}
}
else // logic to go upwards
{
ci=index;
while(ci>0)
{
ri=(ci-1)/2;
left=getElementFromArray(heap->array,ri);
right=getElementFromArray(heap->array,ci);
if(heap->predicate(left,right)>0)
{
setElementIntoArray(heap->array,left,ci,&succ);
setElementIntoArray(heap->array,right,ri,&succ);
ci=ri;
}
else break;
}
}
}
if(success) *success=SUCCESSFUL;
}


#endif