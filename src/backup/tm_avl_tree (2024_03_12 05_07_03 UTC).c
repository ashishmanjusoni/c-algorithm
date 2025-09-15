#ifndef __TM_AVL_TREE__C
#define __TM_AVL_TREE__C
#include<tm_avl_tree.h>
#include<stdlib.h>
#include<string.h>
#include<stdio.h>
#include<tm_stack.h>
#include<tm_queue.h>

void addToAvlTree(Tree *tree,void *ptr,int *success,int *error)
{
TreeNode *node,*j;
Stack *stack;
if(success) *success=FAILED;
if(error) *error=NO_ERROR;
if(!tree)
{
if(error) *error=NULL_VALUE;
return;
}
// When tree is empty
if(tree->root==NULL)
{
node=(TreeNode*)malloc(sizeof(TreeNode));
if(node==NULL)
{
if(error) *error=MEM_ALLOC_ERROR;
return;
}
node->ptr=ptr;
node->left=node->right=NULL;
tree->root=node;
if(success) *success=SUCCESSFUL;
tree->size++;
return;
}
stack=createStack(success,error);
if(!success) return;
j=tree->root;
while(1)
{
if(tree->predicate(ptr,j->ptr)==0)
{
if(error) *error=ELEM_ALREADY_AVAILALBE;
return;
}
pushOnStack(stack,(void*)j,success,error);
if(!success)
{
destroyStack(stack);
return;
}
if(tree->predicate(ptr,j->ptr)<0)
{
if(j->left==NULL)
{
node=(TreeNode*)malloc(sizeof(TreeNode));
if(node==NULL)
{
if(error) *error=MEM_ALLOC_ERROR;
return;
}
node->ptr=ptr;
node->left=node->right=NULL;
j->left=node;
break;
}
else j=j->left;
}
else
{
if(j->right==NULL)
{
node=(TreeNode*)malloc(sizeof(TreeNode));
if(node==NULL)
{
if(error) *error=MEM_ALLOC_ERROR;
return;
}
node->ptr=ptr;
node->left=node->right=NULL;
j->right=node;
break;
}
else j=j->right;
}
}
tree->size++;
balanceTree(tree,stack,success,error);
destroyStack(stack);
}

void* removeFromAvlTree(Tree *tree,void *ptr,int *success,int *error)
{
TreeNode *j,*r,*a,*b;
TreeNode **p2p;
void *data;
Stack *stack;
Queue *queue;
int succ;
stack=NULL;
queue=NULL;
j=r=a=b=NULL;
p2p=NULL;
if(success) *success=FAILED;
if(error) *error=NO_ERROR;
succ=FAILED;
if(!tree || !ptr || !tree->root)
{
if(error) *error=NULL_VALUE;
return NULL;
}
stack=createStack(&succ,error);
if(!succ) return NULL;
j=tree->root;
while(j!=NULL)
{
if(tree->predicate(ptr,j->ptr)==0) break;
pushOnStack(stack,(void*)j,&succ,error);
if(!succ)
{
destroyStack(stack);
return NULL;
}
r=j;
if(tree->predicate(ptr,j->ptr)>0) j=j->right;
else j=j->left;
}
if(j==NULL)
{
if(error) *error=NOT_FOUND;
destroyStack(stack);
return NULL;
}
if(j==tree->root) p2p=&tree->root;
else if(j==r->left) p2p=&r->left;
else p2p=&r->right;
// leaf node
if(j->left==j->right) *p2p=NULL;
else
{
queue=createQueue(&succ,error);
if(!succ) return NULL;
if(j->right!=NULL)
{
if(j->right->left==NULL)
{
j->right->left=j->left;
a=j->right;
}
else
{
for(a=j->right;a->left!=NULL;a=a->left)
{
b=a;
addIntoQueue(queue,(void*)a,&succ,error);
if(!succ)
{
destroyStack(stack);
return NULL;
}
}
b->left=a->right;
a->right=j->right;
a->left=j->left;
}
}
else
{
if(j->left->right==NULL)a=j->left;
else
{
for(a=j->left;a->right!=NULL;a=a->right)
{
b=a;
addIntoQueue(queue,(void*)a,&succ,error);
if(!succ)
{
destroyStack(stack);
return NULL;
}
}
b->right=a->left;
a->right=j->right;
a->left=j->left;
}
}
*p2p=a;
pushOnStack(stack,(void *)a,&succ,error);
if(!succ) return NULL;
}
data=j->ptr;
free(j);
tree->size--;
while(!isQueueEmpty(queue))
{
j=(TreeNode*)removeFromQueue(queue,&succ,error);
if(!succ) break;
pushOnStack(stack,(void*)j,&succ,error);
if(!succ) break;
}
destroyQueue(queue);
balanceTree(tree,stack,success,error);
destroyStack(stack);
return data;
}

void * getElementFromAvlTree(Tree *tree, void *ptr, int *success, int *error)
{
TreeNode *t;
if(success) *success=FAILED;
if(error) *error=NO_ERROR;
if(!tree || !tree->root)
{
if(error) *error=NULL_VALUE;
return NULL;
}
t=tree->root;
while(t)
{
if(tree->predicate(t->ptr,ptr)==0)
{
if(success) *success=SUCCESSFUL;
return t->ptr;
}
if(tree->predicate(t->ptr,ptr)>0) t=t->left;
else t=t->right;
}
return NULL;
}

void balanceTree(Tree *tree,Stack *stack,int *success,int *error)
{
int leftHeight,rightHeight,diff;
TreeNode *rc,*rclc,*lc,*lcrc,*p,*r,**p2p;
if(success) *success=FAILED;
if(error) *error=NO_ERROR;
if(!tree || !stack)
{
if(error) *error=NULL_VALUE;
return;
}
while(!isStackEmpty(stack))
{
r=(TreeNode*)popFromStack(stack,success,error);
if(!success) return;
p=(TreeNode*)elementAtTopOfStack(stack,success,error);
leftHeight=getHeightOfTree(r->left);
rightHeight=getHeightOfTree(r->right);
diff=leftHeight-rightHeight;
if(diff>=-1 && diff<=1) continue;
if(r==tree->root) p2p=&tree->root;
else if(r==p->left) p2p=&(p->left);
else p2p=&(p->right);
// Right is Heavy
if(leftHeight<rightHeight)
{
rc=r->right;
//1. Right is left heavy
if(getHeightOfTree(rc->left)>getHeightOfTree(rc->right))
{
rclc=rc->left;
rc->left=rclc->right;
rclc->right=rc;
r->right=rclc;
rc=r->right;
}
//2. Right is right heavy
r->right=rc->left;
rc->left=r;
*p2p=rc;
}
//left is heavy
else
{
lc=r->left;
//3. left is right heavy
if(getHeightOfTree(lc->right)>getHeightOfTree(lc->left))
{
lcrc=lc->right;
lc->right=lcrc->left;
lcrc->left=lc;
r->left=lcrc;
lc=r->left;
}
//4. left is left heavy
r->left=lc->right;
lc->right=r;
*p2p=lc;
}
}
if(success) *success=SUCCESSFUL;
}

#endif