#ifndef __TM_QUEUE__C
#define __TM_QUEUE__C
#include<tm_queue.h>
#include<stdio.h>
#include<stdlib.h>
Queue * createQueue(int *success,int *error)
{
SinglyLinkedList *singlyLinkedList;
Queue *queue;
if(success) *success=FAILED;
if(error) *error=NO_ERROR;
singlyLinkedList=createSinglyLinkedList(success,error);
if(singlyLinkedList==NULL)
{
return NULL;
}
queue=(Queue*)malloc(sizeof(Queue));
if(queue==NULL)
{
if(error) *error=MEM_ALLOC_ERROR;
destroySinglyLinkedList(singlyLinkedList);
return NULL;
}
queue->singlyLinkedList=singlyLinkedList;
if(success) *success=SUCCESSFUL;
return queue;
}

void clearQueue(Queue *queue)
{
if(queue==NULL) return;
clearSinglyLinkedList(queue->singlyLinkedList);
}

void destroyQueue(Queue *queue)
{
if(queue==NULL) return;
destroySinglyLinkedList(queue->singlyLinkedList);
free(queue);
}

void addIntoQueue(Queue *queue,void *ptr,int *success, int *error)
{
if(success) *success=FAILED;
if(error) *error=NO_ERROR;
if(queue==NULL || queue->singlyLinkedList==NULL)
{
if(error) *error=NULL_VALUE;
return;
}
addToSinglyLinkedList(queue->singlyLinkedList,ptr,success,error);
}

void * removeFromQueue(Queue *queue, int *success, int *error)
{
if(success) *success=FAILED;
if(error) *error=NO_ERROR;
if(queue==NULL || queue->singlyLinkedList==NULL) 
{
if(error) *error=NULL_VALUE;
return NULL;
}
return removeFromSinglyLinkedList(queue->singlyLinkedList,0,success,error);
}

int getSizeOfQueue(Queue *queue)
{
if(queue==NULL) return 0;
return getSizeOfSinglyLinkedList(queue->singlyLinkedList);
}

bool isQueueEmpty(Queue *queue)
{
if(queue==NULL) return true;
return isSinglyLinkedListEmpty(queue->singlyLinkedList);
}
void * elementAtTopOfQueue(Queue *queue,bool *success, int *error)
{
if(success) *success=FAILED;
if(error) *error=NO_ERROR;
if(queue==NULL) 
{
if(error) *error=NULL_VALUE;
return NULL;
}
return getFromSinglyLinkedList(queue->singlyLinkedList,0,success,error);
}
#endif