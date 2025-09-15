#ifndef __TM_TREE__C
#define __TM_TREE__C
#include<stdlib.h>
#include<string.h>
#include<stdio.h>
#include<tm_tree.h>
#include<tm_queue.h>
#include<tm_stack.h>

Tree * createTree(int (*predicate)(void *,void *),int *success ,int *error)
{
Tree *tree;
if(success) *success=FAILED;
if(error) *error=NO_ERROR;
if(!predicate)
{
*error=NULL_VALUE;
return NULL;
}
tree=(Tree*)malloc(sizeof(Tree));
if(!tree)
{
*error=MEM_ALLOC_ERROR;
return NULL;
}
tree->root=NULL;
tree->size=0;
tree->predicate=predicate;
if(success) *success=SUCCESSFUL;
return tree;
}
void clearTree(Tree *tree)
{
if(tree) return;


tree->root=NULL;
tree->size=0;
}
void destroyTree(Tree *tree)
{
if(tree) return;
clearTree(tree);
free(tree);
}
int getSizeOfTree(Tree *tree)
{
if(!tree) return 0;
return tree->size;
}

int getHeightOfTree(TreeNode *treeNode)
{
TreeNode *node;
Queue *queue;
int ic,x,j,h,success,error;
if(!treeNode) return 0;
queue=createQueue(&success,&error);
if(!success) return 0;
addIntoQueue(queue,(void *)treeNode,&success,&error);
if(!success)
{
destroyQueue(queue);
return 0;
}
ic=1;
h=0;
while(!isQueueEmpty(queue))
{
j=1;
x=0;
while(j<=ic)
{
node=(TreeNode*)removeFromQueue(queue,&success,&error);
if(!success) 
{
destroyQueue(queue);
return 0;
}
if(node->left)
{
addIntoQueue(queue,(void *)node->left,&success,&error);
x++;
}
if(node->right) 
{
addIntoQueue(queue,(void *)node->right,&success,&error);
x++;
}
j++;
}
ic=x;
h++;
}
return h;
}

TreeIterator createInorderIterator(Tree *tree,int *success,int *error)
{
TreeIterator iterator;
Stack *stack;
TreeNode *j;
iterator.stack=NULL;
iterator.node=NULL;
if(success) *success=FAILED;
if(error) *error=NO_ERROR;
if(!tree) 
{
if(error) *error=NULL_VALUE;
return iterator;
}
if(!tree->root)
{
if(success) *success=SUCCESSFUL;
return iterator;
}
stack=createStack(success,error);
if(!stack)
{
if(error) *error=MEM_ALLOC_ERROR;
return iterator;
}
j=tree->root;
while(j)
{
pushOnStack(stack,(void*)j,success,error);
if(!success)
{
destroyStack(stack);
iterator.stack=NULL;
iterator.node=NULL;
return iterator;
}
j=j->left;
}
iterator.node=popFromStack(stack,success,error);
if(!success)
{
destroyStack(stack);
iterator.stack=NULL;
iterator.node=NULL;
return iterator;
}
iterator.stack=stack;
if(success) *success=SUCCESSFUL;
return iterator;
}

bool hasNextInInorderIterator(TreeIterator *iterator)
{
if(!iterator) return false;
return iterator->node!=NULL;
}

void * getNextElementFromInorderIterator(TreeIterator *iterator,int *success,int *error)
{
TreeNode *t,*j;
if(success) *success=FAILED;
if(error)*error=NO_ERROR;
if(!iterator || !iterator->node) return NULL;
t=iterator->node;
j=t->right;
while(j)
{
pushOnStack(iterator->stack,(void*)j,success,error);
if(!success)
{
destroyStack(iterator->stack);
iterator->stack=NULL;
iterator->node=NULL;
return t->ptr;
}
j=j->left;
}
if(isStackEmpty(iterator->stack))
{
iterator->stack=NULL;
iterator->node=NULL;
}
else
{
iterator->node=(TreeNode*)popFromStack(iterator->stack,success,error);
if(!success)
{
iterator->stack=NULL;
iterator->node=NULL;
return t->ptr;
}
}
if(success) *success=SUCCESSFUL;
return t->ptr;
}

TreeIterator createPreorderIterator(Tree *tree,int *success,int *error)
{
TreeIterator iterator;
iterator.stack=NULL;
iterator.node=NULL;
if(success) *success=FAILED;
if(error) *error=NO_ERROR;
if(!tree || !tree->root) 
{
if(error) *error=NULL_VALUE;
return iterator;
}
iterator.stack=createStack(success,error);
if(!iterator.stack)
{
if(error) *error=MEM_ALLOC_ERROR;
return iterator;
}
iterator.node=tree->root;
if(success) *success=SUCCESSFUL;
return iterator;
}

bool hasNextInPreorderIterator(TreeIterator *iterator)
{
if(!iterator || !iterator->node) return false;
return true;
}

void * getNextElementFromPreorderIterator(TreeIterator *iterator,int *success,int *error)
{
TreeNode *j;
if(success) *success=FAILED;
if(error)*error=NO_ERROR;
if(!iterator || !iterator->node) return NULL;
j=iterator->node;
if(j->right)
{
pushOnStack(iterator->stack,(void *)j->right,success,error);
if(!success) 
{
destroyStack(iterator->stack);
iterator->stack=NULL;
iterator->node=NULL;
return j->ptr;
}
}
if(j->left) 
{
pushOnStack(iterator->stack,(void *)j->left,success,error);
if(!success) 
{
destroyStack(iterator->stack);
iterator->stack=NULL;
iterator->node=NULL;
return j->ptr;
}
}
iterator->node=(TreeNode*)popFromStack(iterator->stack,success,error);
if(!success)
{
destroyStack(iterator->stack);
iterator->stack=NULL;
iterator->node=NULL;
}
if(success) *success=SUCCESSFUL;
return j->ptr;
}

TreeIterator createPostorderIterator(Tree *tree,int *success,int *error)
{
TreeIterator iterator;
TreeNode *t;
iterator.stack=NULL;
iterator.node=NULL;
if(success) *success=FAILED;
if(error) *error=NO_ERROR;
if(!tree || !tree->root) 
{
if(error) *error=NULL_VALUE;
return iterator;
}
iterator.stack=createStack(success,error);
if(!iterator.stack)
{
if(error) *error=MEM_ALLOC_ERROR;
return iterator;
}
t=tree->root;
while(1)
{
while(t)
{
if(t->right)
{
pushOnStack(iterator.stack,(void*)t->right,success,error);
if(!success)
{
destroyStack(iterator.stack);
iterator.stack=NULL;
iterator.node=NULL;
return iterator;
}
}
pushOnStack(iterator.stack,(void*)t,success,error);
if(!success)
{
destroyStack(iterator.stack);
iterator.stack=NULL;
iterator.node=NULL;
return iterator;
}
t=t->left;
}
t=(TreeNode*)popFromStack(iterator.stack,success,error);
if(!success)
{
destroyStack(iterator.stack);
iterator.stack=NULL;
iterator.node=NULL;
return iterator;
}
if(!isStackEmpty(iterator.stack) && t->right!=NULL && t->right==(TreeNode*)elementAtTopOfStack(iterator.stack,success,error))
{
popFromStack(iterator.stack,success,error);
if(!success)
{
destroyStack(iterator.stack);
iterator.stack=NULL;
iterator.node=NULL;
return iterator;
}
pushOnStack(iterator.stack,(void*)t,success,error);
if(!success)
{
destroyStack(iterator.stack);
iterator.stack=NULL;
iterator.node=NULL;
return iterator;
}
t=t->right;
}
else
{
break;
}
}
if(!t) return iterator;
iterator.node=t;
if(success) *success=SUCCESSFUL;
return iterator;
}

bool hasNextInPostorderIterator(TreeIterator *iterator)
{
if(!iterator || !iterator->node) return false;
return true;
}

void * getNextElementFromPostorderIterator(TreeIterator *iterator,int *success,int *error)
{
TreeNode *t,*j;
if(success) *success=FAILED;
if(error)*error=NO_ERROR;
if(!iterator || !iterator->node) return NULL;
j=iterator->node;
if(isStackEmpty(iterator->stack))
{
iterator->node=NULL;
destroyStack(iterator->stack);
iterator->stack=NULL;
if(success) *success=SUCCESSFUL;
return j->ptr;
}
t=NULL;
while(1)
{
while(t)
{
if(t->right)
{
pushOnStack(iterator->stack,(void *)t->right,success,error);
if(!success)
{
destroyStack(iterator->stack);
iterator->stack=NULL;
iterator->node=NULL;
return t->ptr;
}
}
pushOnStack(iterator->stack,(void*)t,success,error);
if(!success)
{
destroyStack(iterator->stack);
iterator->stack=NULL;
iterator->node=NULL;
return j->ptr;
}
t=t->left;
}
t=(TreeNode*)popFromStack(iterator->stack,success,error);
if(!success)
{
destroyStack(iterator->stack);
iterator->stack=NULL;
iterator->node=NULL;
return j->ptr;
}
if(!isStackEmpty(iterator->stack) && t->right!=NULL && t->right==(TreeNode*)elementAtTopOfStack(iterator->stack,success,error))
{
popFromStack(iterator->stack,success,error);
if(!success)
{
destroyStack(iterator->stack);
iterator->stack=NULL;
iterator->node=NULL;
return j->ptr;
}
pushOnStack(iterator->stack,(void*)t,success,error);
if(!success)
{
destroyStack(iterator->stack);
iterator->stack=NULL;
iterator->node=NULL;
return j->ptr;
}
t=t->right;
}
else
{
break;
}
}
iterator->node=t;
if(success) *success=SUCCESSFUL;
return j->ptr;
}

void destoryTreeIterator(TreeIterator *iterator)
{
if(!iterator) return;
if(iterator->stack) destroyStack(iterator->stack);
free(iterator);
}

LevelorderIterator createLevelorderIterator(Tree *tree,int *success,int *error)
{
LevelorderIterator iterator;
if(success) *success=FAILED;
if(error) *error=NO_ERROR;
iterator.node=NULL;
iterator.queue=NULL;
if(!tree) return iterator;
if(!tree->root)
{
if(success) *success=SUCCESSFUL;
return iterator;
}
iterator.queue=createQueue(success,error);
if(!success) return iterator;
iterator.node=tree->root;
if(iterator.node->left)
{
addIntoQueue(iterator.queue,(void*)iterator.node->left,success,error); 
if(!success) return iterator;
}
if(iterator.node->right)
{
addIntoQueue(iterator.queue,(void*)iterator.node->right,success,error); 
if(!success) return iterator;
}
if(success) *success=SUCCESSFUL;
return iterator;
}

bool hasNextInLevelorderIterator(LevelorderIterator *iterator)
{
if(!iterator || !iterator->node) return false;
return true;
}


void * getNextElementFromLevelorderIterator(LevelorderIterator *iterator,int *success,int *error)
{
TreeNode *j;
if(success) *success=FAILED;
if(error) *error=NO_ERROR;
if(!iterator || !iterator->node) return NULL;
j=iterator->node;
if(isQueueEmpty(iterator->queue))
{
iterator->node=NULL;
destroyQueue(iterator->queue);
iterator->queue=NULL;
return j->ptr;
}
iterator->node=(TreeNode*)removeFromQueue(iterator->queue,success,error);
if(!success)
{
iterator->node=NULL;
destroyQueue(iterator->queue);
return j->ptr;
}
if(iterator->node->left)
{
addIntoQueue(iterator->queue,(void*)iterator->node->left,success,error); 
if(!success) return iterator;
}
if(iterator->node->right)
{
addIntoQueue(iterator->queue,(void*)iterator->node->right,success,error); 
if(!success) return iterator;
}
if(success) *success=SUCCESSFUL;
return j->ptr;
}

void destoryLevelorderIterator(LevelorderIterator *iterator)
{
if(!iterator) return;
destroyQueue(iterator->queue);
free(iterator);
}
#endif