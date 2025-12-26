#ifndef __TM_RED_BLACK_TREE_2025
#define __TM_RED_BLACK_TREE_2025

#include<tm_rbtree.h>
#include<stdlib.h>
#include<tm_stack.h>
#include<tm_queue.h>
#include<string.h>

struct __$_red_black_tree_node_
{
void *data;
struct __$_red_black_tree_node_ *right,*left;
char color;
};

struct __$_red_black_tree_
{
RedBlackTreeNode *root;
int (*compare)(void*,void*);
int size;
};

struct __$_red_black_tree_inroder_iterator_
{
Stack *stack;
RedBlackTreeNode *node;
};

RedBlackTreeInorderIterator createInorderIterator(RedBlackTree *rbTree)
{
int succ,err;
RedBlackTreeInorderIterator iterator;
RedBlackTreeNode *j;
if(!rbTree) return iterator;
if(!rbTree->root) return iterator;
iterator.stack=createStack(&succ,&err);
iterator.node=NULL;
j=rbTree->root;
while(j)
{
pushOnStack(iterator.stack,(void*)j,&succ,&err);
j=j->left;
}
iterator.node=(RedBlackTreeNode *)popFromStack(iterator.stack,&succ,&err);
return iterator;
}

void destroyInorderIterator(RedBlackTreeInorderIterator *iterator)
{
destroyStack(iterator->stack);
}

char hasNextInRedBlackTreeInorderIterator(RedBlackTreeInorderIterator *iterator)
{
if(!iterator) return 0;
return iterator->node!=NULL;
}

RedBlackTreeNode * getNextElementFromRedBlackTreeInorderIterator(RedBlackTreeInorderIterator *iterator)
{
int succ,err;
RedBlackTreeNode *node,*j;
void *data;
if(!iterator || !iterator->node) return NULL;
node=iterator->node;
//data=iterator->node->data;
j=iterator->node->right;
while(j)
{
pushOnStack(iterator->stack,(void*)j,&succ,&err);
j=j->left;
}
if(isStackEmpty(iterator->stack))
{
iterator->node=NULL;
clearStack(iterator->stack);
}
else iterator->node=(RedBlackTreeNode*)popFromStack(iterator->stack,&succ,&err);
return node;
}

RedBlackTree * createRedBlackTree(int (*compare)(void*,void*))
{
RedBlackTree * rbTree;
rbTree=(RedBlackTree*)malloc(sizeof(RedBlackTree));
rbTree->root=NULL;
rbTree->compare=compare;
rbTree->size=0;
return rbTree;
}

RedBlackTreeNode * createNode()
{
RedBlackTreeNode *node;
node=NULL;
node=(RedBlackTreeNode*)malloc(sizeof(RedBlackTreeNode));
if(!node) return NULL;
node->data=NULL;
node->right=node->left=NULL;
node->color='R';
return node;
}

void clearRedBlackTree(RedBlackTree *rbTree)
{
RedBlackTreeNode *rbNode;
RedBlackTreeInorderIterator iterator;
iterator=createInorderIterator(rbTree);
while(hasNextInRedBlackTreeInorderIterator(&iterator))
{
rbNode=(RedBlackTreeNode*)getNextElementFromRedBlackTreeInorderIterator(&iterator);
free(rbNode);
}
rbTree->root=NULL;
rbTree->size=0;
}

void destroyRedBlackTree(RedBlackTree *rbTree)
{
clearRedBlackTree(rbTree);
free(rbTree);
}

int getHeigthOfRedBlackTree(RedBlackTreeNode *root)
{
int succ,err;
int h,x,ic,j;
Queue *queue;
RedBlackTreeNode *node;
if(!root) return 0;
queue=createQueue(&succ,&err);
addIntoQueue(queue,(void*)root,&succ,&err);
h=0;
ic=1;
while(!isQueueEmpty(queue))
{
j=1;
x=0;
while(j<=ic)
{
node=(RedBlackTreeNode*)removeFromQueue(queue,&succ,&err);
if(node->left)
{
addIntoQueue(queue,(void*)node->left,&succ,&err);
x++;
}
if(node->right)
{
addIntoQueue(queue,(void*)node->right,&succ,&err);
x++;
}
j++;
}
ic=x;
h++;
}
destroyQueue(queue);
return h;
}

void rotateAndRecolor(RedBlackTreeNode *root,RedBlackTreeNode **p2p)
{
int lsh,rsh,diff;
RedBlackTreeNode *lc,*rc,*lcrc,*rclc;
if(!root) return;
lsh=getHeigthOfRedBlackTree(root->left);
rsh=getHeigthOfRedBlackTree(root->right);
diff=lsh-rsh;
if(diff>=-1 && diff<=1) return;
if(lsh>rsh)
{
lc=root->left;
//left is heavy
if(getHeigthOfRedBlackTree(lc->left) < getHeigthOfRedBlackTree(lc->right))
{
// left is right heavy
lcrc=lc->right;
lc->right=lcrc->left;
lcrc->left=lc;
root->left=lcrc;
lc=lcrc;
}
// left is left heavy
root->left=lc->right;
lc->right=root;
*p2p=lc;
if(lc->color=='B') lc->color='R';
else lc->color='B';
if(root->color=='B') root->color='R';
else root->color='B';
}
else
{
//right is heavy
rc=root->right;
if(getHeigthOfRedBlackTree(rc->left) > getHeigthOfRedBlackTree(rc->right))
{
// right is left heavy
rclc=rc->left;
rc->left=rclc->right;
rclc->right=rc;
root->right=rclc;
rc=rclc;
}
// right is right heavy
root->right=rc->left;
rc->left=root;
*p2p=rc;
if(rc->color=='B') rc->color='R';
else rc->color='B';
if(root->color=='B') root->color='R';
else root->color='B';
}
}

void balanceRedBlackTree(RedBlackTree *rbTree,Stack *stack)
{
int succ,err;
RedBlackTreeNode *pn,*gpn,*chn,*sbn,*ggpn,**p2p,*nn;
pn=gpn=chn=ggpn=NULL;
p2p=NULL;
nn=popFromStack(stack,&succ,&err);
while(!isStackEmpty(stack))
{
pn=popFromStack(stack,&succ,&err);
gpn=popFromStack(stack,&succ,&err);
if(!gpn) break;
if(pn->color=='R')
{
if(rbTree->compare(pn->data,nn->data)>0) chn=pn->left;
else chn=pn->right;
if(chn->color=='B') break;
if(gpn->left==pn) sbn=gpn->right;
else sbn=gpn->left;
if(!sbn || sbn->color=='B')
{
ggpn=elementAtTopOfStack(stack,&succ,&err);
if(!ggpn || gpn==rbTree->root) p2p=&(rbTree->root);
else if(gpn==ggpn->left) p2p=&(ggpn->left);
else p2p=&(ggpn->right);
rotateAndRecolor(gpn,p2p);
rotation++;
}
else
{
if(gpn->left) gpn->left->color=gpn->color;
if(gpn->right) gpn->right->color=gpn->color;
if(gpn->color=='R') gpn->color='B';
else gpn->color='R';
}
}
else break;
}
if(rbTree->root->color=='R') rbTree->root->color='B';
clearStack(stack);
}

void addIntoRedBlackTree(RedBlackTree *rbTree,void *data)
{
int succ,err;
Stack *stack;
RedBlackTreeNode *pn,*nn;
pn=nn=NULL;
stack=NULL;
if(!rbTree->root)
{
nn=createNode();
nn->data=data;
nn->color='B';
rbTree->root=nn;
return;
}
pn=rbTree->root;
stack=createStack(&succ,&err);
if(!succ) return;
while(1) // while loop 1
{
if(rbTree->compare(pn->data,data)==0)
{
destroyStack(stack);
return;
}
pushOnStack(stack,(void*)pn,&succ,&err);
if(rbTree->compare(pn->data,data)>0)
{
if(!pn->left)
{
nn=createNode();
nn->data=data;
pn->left=nn;
pushOnStack(stack,(void*)nn,&succ,&err);
break;
}
else pn=pn->left;
}
else
{
if(!pn->right)
{
nn=createNode();
nn->data=data;
pn->right=nn;
pushOnStack(stack,(void*)nn,&succ,&err);
break;
}
else pn=pn->right;
}
} //while loop 1 Added into tree
balanceRedBlackTree(rbTree,stack);
}

int childCount(RedBlackTreeNode *node)
{
int count=0;
if(!node) return count;
if(node->left) count++;
if(node->right) count++;
return count;
}

bool hasChild(RedBlackTreeNode *node)
{
return childCount(node)>0;
}

RedBlackTreeNode * successor_node(RedBlackTreeNode *node)
{
if(!node) return NULL;
if(!node->right) return NULL;
if(!node->right->left) return node->right;
return node->right->left;
}

bool isNeedToBalanceTree(RedBlackTreeNode *node)
{
if(!node) return false;
if(node->color=='R')
{
if(node->left && node->left->color=='R') return true;
if(node->right && node->right->color=='R') return true;
}
return false;
}

void* deleteFromRedBlackTree(RedBlackTree *rbTree,void *element)
{

}

#endif
