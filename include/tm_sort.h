#ifndef __TM_SORT__H
#define __TM_SORT__H
#include<tm_common.h>
#include<tm_const.h>
#include<tm_err.h>
void bubbleSort(void *ptr,int lb,int ub,int es, int (*p2f)(void *,void *),int *success,int *error);
void linearSort(void *ptr,int lb,int ub,int es,int (*p2f)(void *,void *),int *success,int *error);
void selectionSort(void *ptr,int lb,int ub,int es,int (*p2f)(void *,void *),int *success,int *error);
void insertionSort(void *ptr,int lb,int ub,int es,int (*p2f)(void *,void *),int *success,int *error);
void quickSort(void *ptr,int lb,int ub,int es,int (*p2f)(void *,void *),int *success,int *error);
void mergeSort(void *ptr,int lb,int ub,int es,int (*p2f)(void *,void *),int *success,int *error);
void heapSort(void *ptr,int lb,int ub,int es,int(*p2f)(void*,void*),int *success,int *error);
void radixSort(void *ptr,int lowerBound,int upperBound,int es,int ds,int (*le)(void*,void*),int (*place)(void*),int (*predicate)(void *,void *),int *success,int *error);
void shellSort(void *ptr,int lb,int ub,int es,int (*p2f)(void *,void *),int *success,int *error);
void quickSortWithRecursion(void *ptr,int lb,int ub,int es,int (*p2f)(void *,void *),int *success,int *error);
void mergeSortWithRecursion(void *ptr,int lb,int ub,int es,int (*p2f)(void *,void *),int *success,int *error);
void radix_sort(int *,int);
#endif
