#ifndef __TM_HEAP__H
#define __TM_HEAP__H
#include<tm_const.h>
#include<tm_err.h>
#include<tm_common.h>
#include<tm_array.h>

typedef struct __$_tm_heap
{
Array *array;
int (*predicate)(void*,void*);
}Heap;

Heap * createHeap(int (*predicate)(void*,void*),bool *success);
void destroyHeap(Heap *heap);
void clearHeap(Heap * heap);
bool isHeapEmpty(Heap *heap);
int getSizeOfHeap(Heap *heap);
void * addIntoHeap(Heap *heap,void *data,bool *success);
void removeFromHeap(Heap *heap,bool *success);
void * elementAtTopInHeap(Heap *heap);
void * getElementFromHeap(Heap *heap,int index);
void updateElementInHeap(Heap *heap,void *data,int index,bool *success);
#endif