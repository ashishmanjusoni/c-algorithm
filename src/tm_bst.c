#ifndef __TM_BST__C
#define __TM_BST__C
#include<tm_bst.h>
#include<stdlib.h>
#include<string.h>
#include<stdio.h>

void addToBST(Tree *tree,void *ptr,int *success,int *error)
{
TreeNode *node,*j;
if(success) *success=FAILED;
if(error) *error=NO_ERROR;
if(!tree)
{
if(error) *error=NULL_VALUE;
return;
}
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
j=tree->root;
while(1)
{
if(tree->predicate(ptr,j->ptr)==0)
{
if(error) *error=ELEM_ALREADY_AVAILALBE;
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
if(success) *success=SUCCESSFUL;
}

void* removeFromBST(Tree *tree,void *ptr,int *success,int *error)
{
TreeNode *j,*r,*a,*b;
TreeNode **p2p;
void *data;
if(success) *success=FAILED;
if(error) *error=NO_ERROR;
if(!tree || !ptr || !tree->root)
{
if(error) *error=NULL_VALUE;
return NULL;
}
j=tree->root;
while(j!=NULL)
{
if(tree->predicate(ptr,j->ptr)==0) break;
r=j;
if(tree->predicate(ptr,j->ptr)>0) j=j->right;
else j=j->left;
}
if(j==NULL)
{
if(error) *error=NOT_FOUND;
return NULL;
}
if(j==tree->root) p2p=&tree->root;
else if(j==r->left) p2p=&r->left;
else p2p=&r->right;
if(j->left==j->right)
{
data=j->ptr;
*p2p=NULL;
free(j);
tree->size--;
if(success) *success=SUCCESSFUL;
return ptr;
}
if(j->right!=NULL)
{
if(j->right->left==NULL)
{
j->right->left=j->left;
a=j->right;
}
else
{
for(a=j->right;a->left!=NULL;b=a,a=a->left);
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
for(a=j->left;a->right!=NULL;b=a,a=a->right);
b->right=a->left;
a->right=j->right;
a->left=j->left;
}
}
*p2p=a;
data=j->ptr;
free(j);
tree->size--;
if(success) *success=SUCCESSFUL;
return ptr;
}

void * getElementFromBST(Tree *tree, void *ptr, int *success, int *error)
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

#endif