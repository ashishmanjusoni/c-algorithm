#ifndef __TM_TREE__H
#define __TM_TREE__H
#include<tm_const.h>
#include<tm_err.h>
#include<tm_common.h>
#include<tm_queue.h>
#include<tm_stack.h>
typedef struct __$_tm_tree_node
{
void *ptr;
struct __$_tm_tree_node *left,*right;
}TreeNode;

typedef struct __$_tm_tree
{
struct __$_tm_tree_node *root;
int (*predicate)(void *,void *);
int size;
}Tree;

typedef struct __$_tm_tree_iterator
{
Stack *stack;
TreeNode *node;
}TreeIterator;

typedef struct __$_tm_tree_levelorder_iterator
{
Queue *queue;
TreeNode *node;
}LevelorderIterator;

Tree * createTree(int (*predicate)(void *,void *),int *success ,int *error);
void clearTree(Tree *tree);
void destroyTree(Tree *tree);
int getSizeOfTree(Tree *tree);
int getHeightOfTree(TreeNode *treeNode);
// Inorder iterator
TreeIterator createInorderIterator(Tree *tree,int *success,int *error);
bool hasNextInInorderIterator(TreeIterator *iterator);
void * getNextElementFromInorderIterator(TreeIterator *iterator,int *success,int *error);
// Preorder iterator
TreeIterator createPreorderIterator(Tree *tree,int *success,int *error);
bool hasNextInPreorderIterator(TreeIterator *iterator);
void * getNextElementFromPreorderIterator(TreeIterator *iterator,int *success,int *error);
// Postorder iterator
TreeIterator createPostorderIterator(Tree *tree,int *success,int *error);
bool hasNextInPostorderIterator(TreeIterator *iterator);
void * getNextElementFromPostorderIterator(TreeIterator *iterator,int *success,int *error);
// Destroy iterator
void destoryTreeIterator(TreeIterator *iterator);
// Levelorder iterator
LevelorderIterator createLevelorderIterator(Tree *tree,int *success,int *error);
bool hasNextInLevelorderIterator(LevelorderIterator *iterator);
void * getNextElementFromLevelorderIterator(LevelorderIterator *iterator,int *success,int *error);
void destoryLevelorderIterator(LevelorderIterator *iterator);

#endif