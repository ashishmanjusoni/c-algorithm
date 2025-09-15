#ifndef __TM_BST__H
#define __TM_BST__H
#include<tm_tree.h>
#include<tm_const.h>
#include<tm_err.h>
#include<tm_stack.h>
#include<tm_queue.h>

void addToBST(Tree *tree,void *ptr,int *success,int *error);
void* removeFromBST(Tree *tree,void *ptr,int *success,int *error);
void * getElementFromBST(Tree *tree, void *ptr, int *success, int *error);
#endif