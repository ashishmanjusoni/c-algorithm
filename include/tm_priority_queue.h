#ifndef __TM_PRIORITY_QUEUE__H
#define __TM_PRIORITY_QUEUE__H
#include<tm_const.h>
#include<tm_err.h>
#include<tm_common.h>
#include<tm_heap.h>

typedef struct __$_tm_priority_queue
{
Heap *heap;
}PriorityQueue;

PriorityQueue * createPriorityQueue(int (*predicate)(void*,void*),bool *success);
void destroyPriorityQueue(PriorityQueue *pQueue);
void clearPriorityQueue(PriorityQueue * pQueue);
bool isPriorityQueueEmpty(PriorityQueue *pQueue);
int getSizeOfPriorityQueue(PriorityQueue *pQueue);
void * pushIntoPriorityQueue(PriorityQueue *pQueue,void *data,bool *success);
void popFromPriorityQueue(PriorityQueue *pQueue,bool *success);
void * elementAtTopInPriorityQueue(PriorityQueue *pQueue);
void * getElementFromPriorityQueue(PriorityQueue *pQueue,int index);
void updateElementInPriorityQueue(PriorityQueue *pQueue,void *data,int index,bool *success);
#endif