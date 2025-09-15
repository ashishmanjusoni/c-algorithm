#ifndef __TM_DLL__C
#define __TM_DLL__C
#include<tm_common.h>
#include<stdlib.h>
#include<tm_dll.h>

DoublyLinkedList* createDoublyLinkedList(bool *success)
{
DoublyLinkedList *doublyLinkedList;
if(success) *success=false;
doublyLinkedList=(DoublyLinkedList *)malloc(sizeof(DoublyLinkedList));
if(doublyLinkedList==NULL) return NULL;
doublyLinkedList->start=doublyLinkedList->end=NULL;
doublyLinkedList->size=0;
}

void destroyDoublyLinkedList(DoublyLinkedList *doublyLinkedList)
{
if(doublyLinkedList==NULL) return;
clearDoublyLinkedList(doublyLinkedList);
free(doublyLinkedList);
}
void clearDoublyLinkedList(DoublyLinkedList *doublyLinkedList)
{
DoublyLinkedListNode *node;
if(doublyLinkedList==NULL) return;
while(doublyLinkedList->start)
{
node=doublyLinkedList->start;
doublyLinkedList->start=doublyLinkedList->start->next;
free(node);
}
doublyLinkedList->size=0;
doublyLinkedList->end=NULL;
}

bool isDoublyLinkedListEmpty(DoublyLinkedList *dll)
{
if(!dll) return true;
return dll->size==0;
}

void addToDoublyLinkedList(DoublyLinkedList *doublyLinkedList,void *ptr,bool *success)
{
DoublyLinkedListNode *node;
if(success) *success=false;
if(doublyLinkedList==NULL) return;
node=(DoublyLinkedListNode*)malloc(sizeof(DoublyLinkedListNode));
node->next=NULL;
node->prev=NULL;
node->ptr=ptr;
if(doublyLinkedList->start==NULL)
{
doublyLinkedList->start=doublyLinkedList->end=node;
}
else
{
doublyLinkedList->end->next=node;
node->prev=doublyLinkedList->end;
doublyLinkedList->end=node;
}
doublyLinkedList->size++;
if(success) *success=true;
}

void insertIntoDoublyLinkedList(DoublyLinkedList *doublyLinkedList,void *ptr,int index,bool *success)
{
DoublyLinkedListNode *node,*p1;
int x;
if(success) *success=false;
if(doublyLinkedList==NULL) return;
if(index<0 || index>doublyLinkedList->size) return;
if(index==doublyLinkedList->size)
{
addToDoublyLinkedList(doublyLinkedList,ptr,success);
return;
}
node=(DoublyLinkedListNode*)malloc(sizeof(DoublyLinkedListNode));
node->prev=node->next=NULL;
node->ptr=ptr;
if(index==0)
{
node->next=doublyLinkedList->start;
doublyLinkedList->start->prev=node;
doublyLinkedList->start=node;
doublyLinkedList->size++;
if(success) *success=true;
return;
}
x=0;
p1=doublyLinkedList->start;
while(x<index)
{
p1=p1->next;
x++;
}
node->prev=p1->prev;
node->next=p1;
p1->prev->next=node;
p1->prev=node;
doublyLinkedList->size++;
}

void* removeFromDoublyLinkedList(DoublyLinkedList *doublyLinkedList,int index, bool *success)
{
DoublyLinkedListNode *node;
int x;
void *ptr;
if(success) *success=false;
if(doublyLinkedList==NULL) return NULL;
if(index<0 || index>=doublyLinkedList->size) return NULL;
if(index==doublyLinkedList->size-1)
{
ptr=doublyLinkedList->end->ptr;
node=doublyLinkedList->end;
doublyLinkedList->end=doublyLinkedList->end->prev;
if(!doublyLinkedList->end) doublyLinkedList->start=NULL;
else doublyLinkedList->end->next=NULL;
}
else
{
x=0;
node=doublyLinkedList->start;
while(x<index)
{
node=node->next;
x++;
}
ptr=node->ptr;
if(doublyLinkedList->start==node && doublyLinkedList->end==node)
{
doublyLinkedList->start=doublyLinkedList->end=NULL;
}
else if(doublyLinkedList->start==node)
{
doublyLinkedList->start=doublyLinkedList->start->next;
doublyLinkedList->start->prev=NULL;
}
else
{
node->prev->next=node->next;
node->next->prev=node->prev;
}
}
free(node);
doublyLinkedList->size--;
if(success) *success=true;
return ptr;
}

int getSizeOfDoublyLinkedList(DoublyLinkedList *doublyLinkedList)
{
if(doublyLinkedList==NULL) return 0;
return doublyLinkedList->size;
}
void* getFromDoublyLinkedList(DoublyLinkedList *doublyLinkedList,int index,bool *success)
{
DoublyLinkedListNode *node;
int x;
if(success) *success=false;
if(doublyLinkedList==NULL) return NULL;
if(index<0 || index>=doublyLinkedList->size) return NULL;
x=0;
node=doublyLinkedList->start;
while(x<index)
{
node=node->next;
x++;
}
return node->ptr;
}

void appendToDoublyLinkedList(DoublyLinkedList *target,DoublyLinkedList *source, bool *success)
{
DoublyLinkedListNode *s,*e,*node,*t;
bool done;
if(success) *success=false;
if(target==NULL) return;
if(source==NULL) 
{
if(success) *success=true;
return;
}
s=e=NULL;
done=true;
t=source->start;
while(t!=NULL)
{
node=(DoublyLinkedListNode*)malloc(sizeof(DoublyLinkedListNode));
if(node==NULL)
{
done=false;
break;
}
node->prev=node->next=NULL;
node->ptr=t->ptr;
if(s==NULL)
{
s=e=node;
}
else
{
node->prev=e;
e->next=node;
e=node;
}
t=t->next;
}
if(done==false)
{
while(s!=NULL)
{
node=s;
s=s->next;
free(node);
}
return;
}
else
{
if(target->start==NULL || target->end==NULL)
{
target->start=s;
target->end=e;
target->size=source->size;
}
else
{
target->end->next=s;
s->prev=target->end;
target->end=e;
target->size+=source->size;
}
}
if(success) *success=true;
}

DoublyLinkedListIterator getForwardDoublyLinkedListIterator(DoublyLinkedList *doublyLinkedList,bool *success)
{
DoublyLinkedListIterator iterator;
iterator.node=NULL;
if(success) *success=true;
if(doublyLinkedList==NULL) return iterator;
if(doublyLinkedList->start==NULL)
{
if(success) *success=true;
return iterator;
}
iterator.node=doublyLinkedList->start;
if(success) *success=true;
return iterator;
}
DoublyLinkedListReverseIterator getBackwordDoublyLinkedListIterator(DoublyLinkedList *doublyLinkedList,bool *success)
{
DoublyLinkedListReverseIterator iterator;
iterator.node=NULL;
if(success) *success=false;
if(doublyLinkedList==NULL) return iterator;
if(doublyLinkedList->start==NULL || doublyLinkedList->end==NULL)
{
if(success) *success=true;
return iterator;
}
iterator.node=doublyLinkedList->end;
if(success) *success=true;
return iterator;
}

bool hasNextInDoublyLinkedListIterator(DoublyLinkedListIterator *doublyLinkedListIterator)
{
if(doublyLinkedListIterator==NULL) return false;
if(doublyLinkedListIterator->node==NULL) return false;
return true;
}
void * getNextElementFromDoublyLinkedListIterator(DoublyLinkedListIterator *doublyLinkedListIterator,bool *success)
{
void *ptr;
ptr=NULL;
if(success) *success=false;
if(doublyLinkedListIterator==NULL) return ptr;
if(doublyLinkedListIterator->node==NULL) return ptr;
ptr=doublyLinkedListIterator->node->ptr;
doublyLinkedListIterator->node=doublyLinkedListIterator->node->next;
if(success) *success=true;
return ptr;
}
bool hasPrevInDoublyLinkedListIterator(DoublyLinkedListReverseIterator *doublyLinkedListReverseIterator)
{
if(doublyLinkedListReverseIterator==NULL) return false;
if(doublyLinkedListReverseIterator->node==NULL) return false;
return true;
}
void * getPrevElementFromDoublyLinkedListIterator(DoublyLinkedListReverseIterator *doublyLinkedListReverseIterator,bool *success)
{
void* ptr;
ptr=NULL;
if(success) *success=false;
if(doublyLinkedListReverseIterator==NULL) return ptr;
if(doublyLinkedListReverseIterator->node==NULL) return ptr;
ptr=doublyLinkedListReverseIterator->node->ptr;
doublyLinkedListReverseIterator->node=doublyLinkedListReverseIterator->node->prev;
if(success) *success=true;
return ptr;
}

#endif