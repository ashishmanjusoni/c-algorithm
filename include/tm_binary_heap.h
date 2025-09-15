#ifndef __TM_BINARY_HEAP__H
#define __TM_BINARY_HEAP__H
#include<tm_common.h>
#include<tm_err.h>
#include<tm_const.h>
typedef struct __$_binary_heap
{
int (*predicate)(void*,void*);
void **ptr;
int size;
int capacity;
}BinaryHeap;

BinaryHeap * createBinaryHeap(int (*predicate)(void*,void*),bool *success);
int getSizeOfBinaryHeap(BinaryHeap *binaryHeap);
bool isBinaryHeapEmpty(BinaryHeap *binaryHeap);
void heapify(BinaryHeap *binaryHeap,bool *success);
void * addIntoBinaryHeap(BinaryHeap *binaryHeap,void *data,bool *success,int *err);
void * removeFromBinaryHeap(BinaryHeap *binaryHeap,bool *success,int *err);
void * elementAtTopInBinaryHeap(BinaryHeap *binaryHeap,bool *success);
void * elementAtIndexInBinaryHeap(BinaryHeap *binaryHeap,int index,int *success);
void destroyBinaryHeap(BinaryHeap *binaryHeap);
void clearBinaryHeap(BinaryHeap *binaryHeap);
#endif