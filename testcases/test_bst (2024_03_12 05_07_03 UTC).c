#include<stdio.h>
#include<tm_bst.h>
#include<stdlib.h>
#include<tm_tree.h>
int predicate(void *left ,void *right)
{
int *l,*r;
l=(int *)left;
r=(int *)right;
return *l-*r;
}
int main()
{
Tree *tree;
TreeIterator treeIterator;
LevelorderIterator levelorderIterator;
int *num,ch,success,error,x;
tree=createTree(predicate,&success,&error);
while(1)
{
printf("1. Add to bst\n");
printf("2. Remove from BST\n");
printf("3. Get Size of BST\n");
printf("4. Get Height of BST\n");
printf("5. Inorder traverse\n");
printf("6. Preorder traverse\n");
printf("7. Postorder traverse\n");
printf("8. Levelorder traverse\n");
printf("9. Search element\n");
printf("10. Exit\n");
printf("Enter your choice: ");
scanf("%d",&ch);
fflush(stdin);
if(ch==1)
{
num=(int*)malloc(sizeof(int));
printf("ENter a number : ");
scanf("%d",num);
fflush(stdin);
addToBST(tree,(void *)num,&success,&error);
if(success) printf("%d is added\n",*num);
else printf("Failed to add %d\n",*num);
}
if(ch==2)
{
printf("Enter a number : ");
scanf("%d",&x);
fflush(stdin);
num=(int*)removeFromBST(tree,(void*)&x,&success,&error);
if(success) printf("%d is remove \n",x);
else printf("Failed to remove %d with error number %d\n",x,error);
free(num);
}
if(ch==3) printf("Size of BST: %d\n",getSizeOfTree(tree));
if(ch==4) printf("Height of BST: %d\n",getHeightOfTree(tree));
if(ch==5)
{
treeIterator=createInorderIterator(tree,&success,&error);
while(hasNextInInorderIterator(&treeIterator))
{
num=(int*)getNextElementFromInorderIterator(&treeIterator,&success,&error);
printf("%d\n",*num);
}
destoryTreeIterator(&treeIterator);
}
if(ch==6)
{
treeIterator=createPreorderIterator(tree,&success,&error);
while(hasNextInPreorderIterator(&treeIterator))
{
num=(int*)getNextElementFromPreorderIterator(&treeIterator,&success,&error);
printf("%d\n",*num);
}
destoryTreeIterator(&treeIterator);
}
if(ch==7)
{
treeIterator=createPostorderIterator(tree,&success,&error);
while(hasNextInPostorderIterator(&treeIterator))
{
num=(int*)getNextElementFromPostorderIterator(&treeIterator,&success,&error);
printf("%d\n",*num);
}
destoryTreeIterator(&treeIterator);
}
if(ch==8)
{
levelorderIterator=createLevelorderIterator(tree,&success,&error);
while(hasNextInLevelorderIterator(&levelorderIterator))
{
num=(int*)getNextElementFromLevelorderIterator(&levelorderIterator,&success,&error);
printf("%d\n",*num);
}
printf("bbb\n");
destoryLevelorderIterator(&levelorderIterator);
}
if(ch==9)
{
printf("Enter a number : ");
scanf("%d",&x);
fflush(stdin);
num=(int *)getElementFromBST(tree,(void*)&x,&success,&error);
if(success) printf("Element found %d\n",*num);
else printf("Element not found\n");
}
if(ch==10) break;
}
return 0;
}