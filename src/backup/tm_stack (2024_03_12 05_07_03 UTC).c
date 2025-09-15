#ifndef __TM_STACK__C
#define __TM_STACK__C
#include<tm_stack.h>
#include<stdio.h>
#include<stdlib.h>

Stack* createStack(int *success, int *error)
{
SinglyLinkedList *singlyLinkedList;
Stack *stack;
if(success) *success=SUCCESSFUL;
if(error)*error=NO_ERROR;
singlyLinkedList=createSinglyLinkedList(success,error);
if(singlyLinkedList==NULL) 
{
if(error) *error=MEM_ALLOC_ERROR;
return NULL;
}
stack=(Stack*)malloc(sizeof(Stack));
if(stack==NULL)
{
destroySinglyLinkedList(singlyLinkedList);
if(error) *error=MEM_ALLOC_ERROR;
return NULL;
}
stack->singlyLinkedList=singlyLinkedList;
if(success) *success=SUCCESSFUL;
return stack;
}

StackIterator createStackIterator(Stack *stack,int *success,int *error)
{
StackIterator iterator;
SinglyLinkedListIterator sll_iterator;
if(success) *success=SUCCESSFUL;
if(error)*error=NO_ERROR;
if(stack==NULL)
{
if(error) *error=NULL_VALUE;
return iterator;
}
sll_iterator=getSinglyLinkedListIterator(stack->singlyLinkedList,success,error);
if(!success)
{
return iterator;
}
iterator.singlyLinkedListIterator=sll_iterator;
return iterator;
}

bool hasNextInStack(StackIterator *iterator)
{
if(iterator==NULL) return false;
return hasNextInSinglyLinkedListIterator(&iterator->singlyLinkedListIterator);
}

void * getElementFromStack(StackIterator *iterator,int *success, int *error)
{
void *ptr;
if(success) *success=FAILED;
if(error) *error=NO_ERROR;
if(iterator==NULL) 
{
if(error) *error=NULL_VALUE;
return NULL;
}
ptr=getElementFromSinglyLinkedListIterator(&iterator->singlyLinkedListIterator,success,error);
if(success) *success=SUCCESSFUL;
return ptr;
}

void clearStack(Stack *stack)
{
if(stack==NULL) return;
clearSinglyLinkedList(stack->singlyLinkedList);
}

void destroyStack(Stack *stack)
{
if(stack==NULL) return;
destroySinglyLinkedList(stack->singlyLinkedList);
free(stack);
}

void pushOnStack(Stack *stack ,void *ptr,int *success,int *error)
{
if(success) *success=FAILED;
if(error) *error=NO_ERROR;
if(stack==NULL || stack->singlyLinkedList==NULL) 
{
if(error) *error=NULL_VALUE;
return;
}
insertIntoSinglyLinkedList(stack->singlyLinkedList,ptr,0,success,error);
}

void* popFromStack(Stack *stack, int *success, int *error)
{
if(success) *success=FAILED;
if(error) *error=NO_ERROR;
if(stack==NULL) 
{
if(error) *error=NULL_VALUE;
return NULL;
}
return removeFromSinglyLinkedList(stack->singlyLinkedList,0,success,error);
}

bool isStackEmpty(Stack *stack)
{
if(stack==NULL) return true;
return isSinglyLinkedListEmpty(stack->singlyLinkedList);
}

int getSizeOfStack(Stack *stack)
{
if(stack==NULL) return true;
return getSizeOfSinglyLinkedList(stack->singlyLinkedList);
}

void * elementAtTopOfStack(Stack *stack,int *success, int *error)
{
if(success) *success=FAILED;
if(error) *error=NO_ERROR;
if(stack==NULL) 
{
if(error) *error=NULL_VALUE;
return NULL;
}
return getFromSinglyLinkedList(stack->singlyLinkedList,0,success,error);
}

#endif