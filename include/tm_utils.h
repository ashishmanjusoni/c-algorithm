#ifndef __TM_UTILS__H
#define __TM_UTILS__H
#include<tm_const.h>
#include<tm_err.h>
void* findPartitionPoint(void *lb,void *ub,int es,int (*p2f)(void *,void *),int *success,int *error);
void merge(void *ptr,int lb1,int ub1,int lb2,int ub2,int es,int (*p2f)(void *,void *),int *success,int *error);
void heapify(void *ptr,int lb,int ub,int es,int (*p2f)(void*,void *),int *success,int *error);
void adjustHeap(void *ptr,int lb,int ub,int es,int(*p2f) (void *,void*),int *success,int *error);
int isOperator(char c);
int isOperand(char c);
int getPrecedenceLevelOfOperator(char c);
#endif