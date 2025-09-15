#ifndef __TM_DQUEUE__C
#define __TM_DQUEUE__C
#include<tm_dqueue.h>
#include<stdio.h>
#include<stdlib.h>

DQueue * createDQueue(int *success)
{
DoublyLinkedList *dll;
DQueue *dQueue;
if(success) *success=FAILED;
dll=createDoublyLinkedList(success);
if(dll==NULL)
{
return NULL;
}
dQueue=(DQueue*)malloc(sizeof(DQueue));
if(dQueue==NULL)
{
destroyDoublyLinkedList(dll);
return NULL;
}
dQueue->dll=dll;
if(success) *success=SUCCESSFUL;
return dQueue;
}

void clearDQueue(DQueue *dQueue)
{
if(dQueue==NULL) return;
clearDoublyLinkedList(dQueue->dll);
}

void destroyDQueue(DQueue *dQueue)
{
if(dQueue==NULL) return;
destroyDoublyLinkedList(dQueue->dll);
free(dQueue);
}

void addIntoRearDQueue(DQueue *dQueue,void *ptr,int *success)
{
if(success) *success=FAILED;
if(dQueue==NULL || dQueue->dll==NULL) return;
addToDoublyLinkedList(dQueue->dll,ptr,success);
}
void addIntoFrontDQueue(DQueue *dQueue,void *ptr,int *success)
{
if(success) *success=FAILED;
if(dQueue==NULL || dQueue->dll==NULL) return;
insertIntoDoublyLinkedList(dQueue->dll,ptr,0,success);
}
void * removeFromRearDQueue(DQueue *dQueue, int *success)
{
if(success) *success=FAILED;
if(dQueue==NULL) return NULL;
return removeFromDoublyLinkedList(dQueue->dll,getSizeOfDoublyLinkedList(dQueue->dll)-1,success);
}
void * removeFromFrontDQueue(DQueue *dQueue, int *success)
{
if(success) *success=FAILED;
if(dQueue==NULL) return NULL;
return removeFromDoublyLinkedList(dQueue->dll,0,success);
}

int getSizeOfDQueue(DQueue *dQueue)
{
if(dQueue==NULL) return 0;
return getSizeOfDoublyLinkedList(dQueue->dll);
}
bool isDQueueEmpty(DQueue *dQueue)
{
if(dQueue==NULL) return true;
return getSizeOfDoublyLinkedList(dQueue->dll)==0;
}

void * elementAtTopOfDQueue(DQueue *dQueue,bool *success)
{
if(success) *success=FAILED;
if(dQueue==NULL) return NULL;
return getFromDoublyLinkedList(dQueue->dll,0,success);
}


#endif