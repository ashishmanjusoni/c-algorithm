#ifndef __TM_ARRAY__H
#define __TM_ARRAY__H
#include<tm_const.h>
#include<tm_err.h>
#include<tm_common.h>

typedef struct __$_tm_array
{
void ***ptr;
int size;
int capacity;
}Array;

Array * createArray(bool *success);
void destroyArray(Array *array);
void clearArray(Array *array);
bool isArrayEmpty(Array *array);
int getSizeOfArray(Array *array);
void * setElementIntoArray(Array *array,void *data,int index,bool *success);
void * addElementIntoArray(Array *array,void *data,bool *success);
void * getElementFromArray(Array *array,int index);
void addAllIntoArray(Array *array,Array *addIt,bool *success);
#endif