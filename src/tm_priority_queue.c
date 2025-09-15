#ifndef __TM_PRIORITY_QUEUE__C
#define __TM_PRIORITY_QUEUE__C
#include<tm_priority_queue.h>
#include<stdlib.h>

PriorityQueue * createPriorityQueue(int (*predicate)(void*,void*),bool *success)
{
bool succ;
PriorityQueue *pQueue;
if(success) *success=FAILED;
if(!predicate) return NULL;
pQueue=(PriorityQueue*)malloc(sizeof(PriorityQueue));
pQueue->heap=createHeap(predicate,&succ);
if(!succ) 
{
free(pQueue);
return NULL;
}
if(success) *success=SUCCESSFUL;
return pQueue;
}
void destroyPriorityQueue(PriorityQueue *pQueue)
{
if(!pQueue) return;
destroyHeap(pQueue->heap);
free(pQueue);
}
void clearPriorityQueue(PriorityQueue * pQueue)
{
if(!pQueue) return;
clearHeap(pQueue->heap);
}
bool isPriorityQueueEmpty(PriorityQueue *pQueue)
{
if(!pQueue) return true;
return isHeapEmpty(pQueue->heap);
}
int getSizeOfPriorityQueue(PriorityQueue *pQueue)
{
if(!pQueue) return 0;
return getSizeOfHeap(pQueue->heap);
}
void * pushIntoPriorityQueue(PriorityQueue *pQueue,void *data,bool *success)
{
bool succ;
if(success) *success=FAILED;
if(!pQueue || !data) return NULL;
addIntoHeap(pQueue->heap,data,&succ);
if(!succ) return NULL;
if(success) *success=SUCCESSFUL;
return data;
}
void popFromPriorityQueue(PriorityQueue *pQueue,bool *success)
{
bool succ;
void *data;
if(success) *success=FAILED;
if(!pQueue) return;
removeFromHeap(pQueue->heap,&succ);
if(!succ) return;
if(success) *success=SUCCESSFUL;
}

void * elementAtTopInPriorityQueue(PriorityQueue *pQueue)
{
if(!pQueue) return NULL;
return elementAtTopInHeap(pQueue->heap);
}

void * getElementFromPriorityQueue(PriorityQueue *pQueue,int index)
{
if(!pQueue) return NULL;
if(index<0 || index>=getSizeOfPriorityQueue(pQueue)) return NULL;
return getElementFromHeap(pQueue->heap,index);
}

void updateElementInPriorityQueue(PriorityQueue *pQueue,void *data,int index,bool *success)
{
bool succ;
if(success) *success=FAILED;
if(!pQueue || !data) return;
updateElementInHeap(pQueue->heap,data,index,&succ);
if(!succ) return;
if(success) *success=SUCCESSFUL;
}
#endif