#ifndef __TM_STACK__H
#define __TM_STACK__H
#include<tm_common.h>
#include<tm_sll.h>
#include<tm_const.h>
#include<tm_err.h>

typedef struct __$_tm_stack
{
SinglyLinkedList *singlyLinkedList;
}Stack;

typedef struct __$_tm_stack_iterator
{
SinglyLinkedListIterator singlyLinkedListIterator;
}StackIterator;

Stack* createStack(int *success, int *error);
StackIterator createStackIterator(Stack *stack,int *success,int *error);
bool hasNextInStack(StackIterator *iterator);
void * getElementFromStack(StackIterator *iterator,int *success, int *error);
void clearStack(Stack *stack);
void destroyStack(Stack *stack);
void pushOnStack(Stack *stack ,void *ptr,int *success,int *error);
void* popFromStack(Stack *stack,int *success, int *error);
bool isStackEmpty(Stack *stack);
int getSizeOfStack(Stack *stack);
void * elementAtTopOfStack(Stack *stack,int *success, int *error);
#endif