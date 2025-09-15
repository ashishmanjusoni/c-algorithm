#ifndef __TM_SLL__H
#define __TM_SLL__H
#include<tm_common.h>
#include<tm_const.h>
#include<tm_err.h>
typedef struct __$_tm_sll_node
{
void *ptr;
struct __$_tm_sll_node *next;
}SinglyLinkedListNode;

typedef struct __$_tm_sll
{
struct __$_tm_sll_node *start;
struct __$_tm_sll_node *end;
int size;
}SinglyLinkedList;

typedef struct __$_tm_sll_iterator
{
SinglyLinkedListNode *node;
}SinglyLinkedListIterator;

SinglyLinkedList* createSinglyLinkedList(int *success,int *error);
void destroySinglyLinkedList(SinglyLinkedList *singlyLinkedList);
void clearSinglyLinkedList(SinglyLinkedList *singlyLinkedList);
void addToSinglyLinkedList(SinglyLinkedList *singlyLinkedList,void *ptr,int *success,int *error);
void insertIntoSinglyLinkedList(SinglyLinkedList *singlyLinkedList,void *ptr,int index,int *success,int *error);
void* removeFromSinglyLinkedList(SinglyLinkedList *singlyLinkedList,int index,int *success,int *error);
void* getFromSinglyLinkedList(SinglyLinkedList *singlyLinkedList,int index,int *success,int *error);
void appendToSinglyLinkedList(SinglyLinkedList *target,SinglyLinkedList *source,int *success,int *error);
int getSizeOfSinglyLinkedList(SinglyLinkedList *singlyLinkedList);
SinglyLinkedListIterator getSinglyLinkedListIterator(SinglyLinkedList *singlyLinkedList, int *success,int *error);
bool hasNextInSinglyLinkedListIterator(SinglyLinkedListIterator *singlyLinkedListIterator);
void * getElementFromSinglyLinkedListIterator(SinglyLinkedListIterator *singlyLinkedListIterator,int *success,int *error);
bool isSinglyLinkedListEmpty(SinglyLinkedList *singlyLinkedList);
void addIntoPriorityList(SinglyLinkedList *singlyLinkedList,void *ptr,int (*predicate)(void*,void*),int *success,int *error);
#endif