#ifndef __TM_QUEUE__H
#define __TM_QUEUE__H
#include<tm_const.h>
#include<tm_err.h>
#include<tm_sll.h>

typedef struct __$_tm_queue
{
SinglyLinkedList *singlyLinkedList;
}Queue;

Queue * createQueue(int *success,int *error);
void clearQueue(Queue *queue);
void destroyQueue(Queue *queue);
void addIntoQueue(Queue *queue,void *ptr,int *success, int *error);
void * removeFromQueue(Queue *queue, int *success, int *error);
int getSizeOfQueue(Queue *queue);
bool isQueueEmpty(Queue *queue);
void * elementAtTopOfQueue(Queue *queue,bool *success, int *error);
#endif