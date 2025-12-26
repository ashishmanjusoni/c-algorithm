#ifndef __TM_RED_BLACK_TREE_2025
#define __TM_RED_BLACK_TREE_2025

struct __$_red_black_tree_node_;
typedef struct __$_red_black_tree_node_ RedBlackTreeNode;

struct __$_red_black_tree_;
typedef struct __$_red_black_tree_ RedBlackTree;

struct __$_red_black_tree_inroder_iterator_;
typedef struct __$_red_black_tree_inroder_iterator_ RedBlackTreeInorderIterator;

RedBlackTreeInorderIterator createInorderIterator(RedBlackTree *rbTree);
void destroyInorderIterator(RedBlackTreeInorderIterator *iterator);
char hasNextInRedBlackTreeInorderIterator(RedBlackTreeInorderIterator *iterator);
RedBlackTreeNode * getNextElementFromRedBlackTreeInorderIterator(RedBlackTreeInorderIterator *iterator);
RedBlackTree * createRedBlackTree(int (*compare)(void*,void*));
//RedBlackTreeNode * createNode();
void clearRedBlackTree(RedBlackTree *rbTree);
void destroyRedBlackTree(RedBlackTree *rbTree);
int getHeigthOfRedBlackTree(RedBlackTreeNode *root);
//void rotateAndRecolor(RedBlackTreeNode *root,RedBlackTreeNode **p2p);
//void balanceRedBlackTree(RedBlackTree *rbTree,Stack *stack);
void addIntoRedBlackTree(RedBlackTree *rbTree,void *data);
void* deleteFromRedBlackTree(RedBlackTree *rbTree,void *element);
#endif
