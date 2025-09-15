#ifndef __TM_SLL__C
#define __TM_SLL__C
#include<tm_sll.h>
#include<stdlib.h>

SinglyLinkedList* createSinglyLinkedList(int *success,int *error)
{
SinglyLinkedList *singlyLinkedList;
if(success) *success=FAILED;
if(error) *error=NO_ERROR;
singlyLinkedList=(SinglyLinkedList*)malloc(sizeof(SinglyLinkedList));
if(singlyLinkedList==NULL)
{
if(error) *error=MEM_ALLOC_ERROR;
return NULL;
}
singlyLinkedList->start=singlyLinkedList->end=NULL;
singlyLinkedList->size=0;
if(success) *success=SUCCESSFUL;
return singlyLinkedList;
}

void clearSinglyLinkedList(SinglyLinkedList *singlyLinkedList)
{
SinglyLinkedListNode *node;
if(singlyLinkedList==NULL) return;
while(singlyLinkedList->start)
{
node=singlyLinkedList->start;
singlyLinkedList->start=singlyLinkedList->start->next;
free(node);
}
singlyLinkedList->size=0;
}

void destroySinglyLinkedList(SinglyLinkedList *singlyLinkedList)
{
if(singlyLinkedList==NULL) return;
clearSinglyLinkedList(singlyLinkedList);
free(singlyLinkedList);
}

void addToSinglyLinkedList(SinglyLinkedList *singlyLinkedList,void *ptr,int *success,int *error)
{
SinglyLinkedListNode *node;
if(success) *success=FAILED;
if(error) *error=NO_ERROR;
if(singlyLinkedList==NULL)
{
if(error) *error=NULL_VALUE;
return;
}
node=(SinglyLinkedListNode *)malloc(sizeof(SinglyLinkedListNode));
if(node==NULL)
{
if(error) *error=MEM_ALLOC_ERROR;
return;
}
node->ptr=ptr;
node->next=NULL;
if(singlyLinkedList->start==NULL)
{
singlyLinkedList->start=singlyLinkedList->end=node;
}
else
{
singlyLinkedList->end->next=node;
singlyLinkedList->end=node;
}
if(success) *success=SUCCESSFUL;
singlyLinkedList->size++;
}

void insertIntoSinglyLinkedList(SinglyLinkedList *singlyLinkedList,void *ptr,int index,int *success,int *error)
{
SinglyLinkedListNode *node,*p1,*p2;
int x;
if(success) *success=FAILED;
if(error) *error=NO_ERROR;
if(singlyLinkedList==NULL)
{
if(error) *error=NULL_VALUE; 
return;
}
if(index<0 || index>singlyLinkedList->size) 
{
if(error) *error=INVALID_INDEX;
return;
}
if(index==singlyLinkedList->size)
{
addToSinglyLinkedList(singlyLinkedList,ptr,success,error);
if(success) *success=SUCCESSFUL;
return;
}
node=(SinglyLinkedListNode*)malloc(sizeof(SinglyLinkedListNode));
if(node==NULL) 
{
if(error) *error=MEM_ALLOC_ERROR;
return;
}
node->ptr=ptr;
node->next=NULL;
if(index==0)
{
node->next=singlyLinkedList->start;
singlyLinkedList->start=node;
singlyLinkedList->size++;
if(success) *success=SUCCESSFUL;
return;
}
x=0;
p1=singlyLinkedList->start;
while(x<index)
{
p2=p1;
p1=p1->next; 
x++;
}
p2->next=node;
node->next=p1;
if(success) *success=SUCCESSFUL;
singlyLinkedList->size++;
}

void* removeFromSinglyLinkedList(SinglyLinkedList *singlyLinkedList,int index,int *success,int *error)
{
SinglyLinkedListNode *p1,*p2;
int x;
void *ptr;
if(success) *success=FAILED;
if(error) *error=NO_ERROR;
if(singlyLinkedList==NULL) 
{
if(error) *error=NULL_VALUE;
return NULL;
}
if(index<0 || index>=singlyLinkedList->size) 
{
if(error) *error=INVALID_INDEX;
return NULL;
}
p1=singlyLinkedList->start;
x=0;
while(x<index)
{
p2=p1;
p1=p1->next;
x++;
}
if(!p1->ptr) ptr=NULL;
else ptr=p1->ptr;
if(singlyLinkedList->start==p1 && singlyLinkedList->end==p1)
{
singlyLinkedList->start=singlyLinkedList->end=NULL;
}
else if(singlyLinkedList->start==p1)
{
singlyLinkedList->start=singlyLinkedList->start->next;
}
else if(singlyLinkedList->end==p1)
{
singlyLinkedList->end=p2;
singlyLinkedList->end->next=NULL;
}
else
{
p2->next=p1->next;
}
free(p1);
if(success) *success=SUCCESSFUL;
singlyLinkedList->size--;
return ptr;
}
void* getFromSinglyLinkedList(SinglyLinkedList *singlyLinkedList,int index,int *success,int *error)
{
SinglyLinkedListNode *node;
int x;
if(success) *success=FAILED;
if(error) *error=NO_ERROR;
if(singlyLinkedList==NULL)
{
if(error) *error=NULL_VALUE;
return NULL;
}
if(index<0 || index>=singlyLinkedList->size) 
{
if(error) *error=INVALID_INDEX;
return NULL;
}
x=0;
node=singlyLinkedList->start;
while(x<index)
{
node=node->next;
x++;
}
if(success) *success=SUCCESSFUL;
return node->ptr;
}

void appendToSinglyLinkedList(SinglyLinkedList *target,SinglyLinkedList *source,int *success,int *error)
{
SinglyLinkedListNode *s,*e,*t,*node;
bool done;
if(success) *success=FAILED;
if(error) *error=NO_ERROR;
if(target==NULL) 
{
if(error) *error=NULL_VALUE;
return;
}
if(source==NULL || source->size==0)
{
if(success) *success=SUCCESSFUL;
return;
}
s=NULL;
e=NULL;
t=source->start;
done=true;
while(t!=NULL)
{
node=(SinglyLinkedListNode*)malloc(sizeof(SinglyLinkedListNode));
if(node==NULL)
{
done=false;
break;
}
node->ptr=t->ptr;
node->next=NULL;
if(s==NULL)
{
s=node;
e=node;
}
else
{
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
if(success) *success=SUCCESSFUL;
return;
}
if(target->start==NULL || target->size<=0)
{
target->start=s;
target->end=e;
target->size=source->size;
}
else
{
target->end->next=s;
target->end=e;
target->size+=source->size;
}
if(success) *success=SUCCESSFUL;
}
int getSizeOfSinglyLinkedList(SinglyLinkedList *singlyLinkedList)
{
if(singlyLinkedList==NULL) return 0;
return singlyLinkedList->size;
}

SinglyLinkedListIterator getSinglyLinkedListIterator(SinglyLinkedList *singlyLinkedList, int *success,int *error)
{
SinglyLinkedListIterator iterator;
if(success) *success=FAILED;
if(error) *error=NO_ERROR;
iterator.node=NULL;
if(singlyLinkedList==NULL)
{
if(error) *error=NULL_VALUE;
return iterator;
}
if(singlyLinkedList->start==NULL)
{
if(success)*success=SUCCESSFUL;
if(error) *error=NULL_VALUE;
return iterator;
}
iterator.node=singlyLinkedList->start;
if(success) *success=SUCCESSFUL;
return iterator;
}

bool hasNextInSinglyLinkedListIterator(SinglyLinkedListIterator *singlyLinkedListIterator)
{
if(singlyLinkedListIterator==NULL) return false;
if(singlyLinkedListIterator->node==NULL) return false;
return true;
}

void * getElementFromSinglyLinkedListIterator(SinglyLinkedListIterator *singlyLinkedListIterator,int *success,int *error)
{
void *ptr;
ptr=NULL;
if(success) *success=FAILED;
if(error) *error=NO_ERROR;
if(singlyLinkedListIterator==NULL) 
{
if(error) *error=NULL_VALUE;
return ptr;
}
if(singlyLinkedListIterator->node==NULL) 
{
if(error) *error=NULL_VALUE;
return ptr;
}
ptr=singlyLinkedListIterator->node->ptr;
singlyLinkedListIterator->node=singlyLinkedListIterator->node->next;
if(success)*success=SUCCESSFUL;
return ptr;
}

bool isSinglyLinkedListEmpty(SinglyLinkedList *singlyLinkedList)
{
if(singlyLinkedList==NULL || singlyLinkedList->start==NULL) return true;
if(singlyLinkedList->size==0) return true;
return false;
}

void addIntoPriorityList(SinglyLinkedList *singlyLinkedList,void *ptr,int (*predicate)(void*,void*),int *success,int *error)
{
SinglyLinkedListNode *node,*j,*r;
if(success) *success=FAILED;
if(error) *error=NO_ERROR;
if(singlyLinkedList==NULL)
{
if(error) *error=NULL_VALUE;
return;
}
node=(SinglyLinkedListNode *)malloc(sizeof(SinglyLinkedListNode));
if(node==NULL)
{
if(error) *error=MEM_ALLOC_ERROR;
return;
}
node->ptr=ptr;
node->next=NULL;
if(singlyLinkedList->start==NULL)
{
singlyLinkedList->start=singlyLinkedList->end=node;
}
else
{
j=singlyLinkedList->start;
while(j)
{
if(predicate(node->ptr,j->ptr)<=0) break;
r=j;
j=j->next;
}
if(j==NULL)
{
singlyLinkedList->end->next=node;
singlyLinkedList->end=node;
}
else if(j==singlyLinkedList->start)
{
node->next=singlyLinkedList->start;
singlyLinkedList->start=node;
}
else
{
r->next=node;
node->next=j;
}
}
singlyLinkedList->size++;
if(success) *success=SUCCESSFUL;
}

#endif