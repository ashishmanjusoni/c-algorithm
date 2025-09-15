#ifndef __TM_DQUEUE__H
#define __TM_DQUEUE__H
#include<tm_const.h>
#include<tm_err.h>
#include<tm_dll.h>

typedef struct __$_tm_double_queue
{
DoublyLinkedList *dll;
}DQueue;

DQueue * createDQueue(int *success);
void clearDQueue(DQueue *dQueue);
void destroyDQueue(DQueue *dQueue);
void addIntoRearDQueue(DQueue *dQueue,void *ptr,int *success);
void addIntoFrontDQueue(DQueue *dQueue,void *ptr,int *success);
void * removeFromRearDQueue(DQueue *dQueue, int *success);
void * removeFromFrontDQueue(DQueue *dQueue, int *success);
int getSizeOfDQueue(DQueue *dQueue);
bool isDQueueEmpty(DQueue *dQueue);
void * elementAtTopOfDQueue(DQueue *dQueue,bool *success);
#endif