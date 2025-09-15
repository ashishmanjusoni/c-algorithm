#ifndef __TM_AVL_TREE__H
#define __TM_AVL_TREE__H
#include<tm_tree.h>
#include<tm_const.h>
#include<tm_err.h>

void addToAvlTree(Tree *tree,void *ptr,int *success,int *error);
void* removeFromAvlTree(Tree *tree,void *ptr,int *success,int *error);
void * getElementFromAvlTree(Tree *tree, void *ptr, int *success, int *error);
void balanceTree(Tree *tree,Stack *stack,int *success,int *error);

#endif