#ifndef __TM_DLL__H
#define __TM_DLL__H
#include<tm_common.h>
typedef struct __$_tm_dll_node
{
struct __$_tm_dll_node *prev,*next;
void *ptr;
}DoublyLinkedListNode;

typedef struct __$_tm_dll
{
struct __$_tm_dll_node *start,*end;
int size;
}DoublyLinkedList;

typedef struct __$_tm_dll_iterator
{
DoublyLinkedListNode *node;
}DoublyLinkedListIterator;

typedef struct __$_tm_dll_reverse_iterator
{
DoublyLinkedListNode *node;
}DoublyLinkedListReverseIterator;

DoublyLinkedList* createDoublyLinkedList(bool *success);
void destroyDoublyLinkedList(DoublyLinkedList *doublyLinkedList);
void clearDoublyLinkedList(DoublyLinkedList *doublyLinkedList);
bool isDoublyLinkedListEmpty(DoublyLinkedList *dll);
void addToDoublyLinkedList(DoublyLinkedList *doublyLinkedList,void *ptr,bool *success);
void insertIntoDoublyLinkedList(DoublyLinkedList *doublyLinkedList,void *ptr,int index,bool *success);
void* removeFromDoublyLinkedList(DoublyLinkedList *doublyLinkedList,int index, bool *success);
int getSizeOfDoublyLinkedList(DoublyLinkedList *doublyLinkedList);
void* getFromDoublyLinkedList(DoublyLinkedList *doublyLinkedList,int index,bool *success);
void appendToDoublyLinkedList(DoublyLinkedList *target,DoublyLinkedList *source, bool *success);
DoublyLinkedListIterator getForwardDoublyLinkedListIterator(DoublyLinkedList *doublyLinkedList,bool *success);
DoublyLinkedListReverseIterator getBackwordDoublyLinkedListIterator(DoublyLinkedList *doublyLinkedList,bool *success);
bool hasNextInDoublyLinkedListIterator(DoublyLinkedListIterator *doublyLinkedListIterator);
void * getNextElementFromDoublyLinkedListIterator(DoublyLinkedListIterator *doublyLinkedListIterator,bool *success);
bool hasPrevInDoublyLinkedListIterator(DoublyLinkedListReverseIterator *doublyLinkedListReverseIterator);
void * getPrevElementFromDoublyLinkedListIterator(DoublyLinkedListReverseIterator *doublyLinkedListReverseIterator,bool *success);

#endif