#include<stdio.h>
#include<tm_avl_tree.h>
#include<stdlib.h>
#include<tm_tree.h>
#include<string.h>
typedef struct __city
{
int code;
char name[22];
}City;

int predicateOne(void *left ,void *right)
{
City *l,*r;
l=(City *)left;
r=(City *)right;
return l->code-r->code;
}

int predicateTwo(void *left ,void *right)
{
City *l,*r;
l=(City *)left;
r=(City *)right;
return stricmp(l->name,r->name);
}

int main()
{
int i;
Tree *treeOne,*treeTwo;
TreeIterator treeIterator;
LevelorderIterator levelorderIterator;
int ch,success,error,x;
City *city,*c;
treeOne=createTree(predicateOne,&success,&error);
treeTwo=createTree(predicateTwo,&success,&error);
i=1;
while(1)
{
printf("1. Add to avl tree\n");
printf("2. Remove from avl tree\n");
printf("3. Get Size of avl tree\n");
printf("4. Get Height of avl tree\n");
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
city=(City*)malloc(sizeof(City));
printf("Enter a city name : ");
fgets(city->name,22,stdin);
fflush(stdin);
city->name[strlen(city->name)-1]='\0';
city->code=i;
i++;
addToAvlTree(treeOne,(void *)city,&success,&error);
addToAvlTree(treeTwo,(void *)city,&success,&error);
printf("\n|---------Insert--------------|\n");
if(success) printf("     %d. %s is added\n",city->code,city->name);
else printf("     Failed to add %s\n",city->name);
printf("|---------Insert--------------|\n\n");
printf("Press enter to continue....\n");
getchar();
fflush(stdin);
}
if(ch==2)
{
city=(City*)malloc(sizeof(City));
printf("Enter a city name to remove : ");
fgets(city->name,22,stdin);
fflush(stdin);
city->name[strlen(city->name)-1]='\0';
fflush(stdin);
printf("Search element\n");
c=(City*)getElementFromAvlTree(treeTwo,(void*)city,&success,&error);
printf("%d. %s\n",c->code,c->name);
printf("Remove from Tree one\n");
c=(City*)removeFromAvlTree(treeOne,(void*)c,&success,&error);
printf("Remove from Tree two\n"); 
removeFromAvlTree(treeTwo,(void*)c,&success,&error);
printf("%d\n",c==NULL);
printf("\n|---------Remove--------------|\n");
if(success) printf("    %d. %s is remove \n",c->code,c->name);
else printf("   Failed to remove %s with error number %d\n",c->name,error);
printf("|---------Remove--------------|\n\n");
printf("Press enter to continue....\n");
getchar();
fflush(stdin);
}
if(ch==3)
{
printf("\n|---------Size--------------|\n"); 
printf("     Size of AVL Tree One: %d and Size of AVL Tree two: %d\n",getSizeOfTree(treeOne),getSizeOfTree(treeTwo));
printf("|---------Size--------------|\n\n");
printf("Press enter to continue....\n");
getchar();
fflush(stdin);
}
if(ch==4)
{
printf("\n|---------Height--------------|\n"); 
printf("     Height of Avl Tree One: %d and Height of AVL Tree Two: %d\n",getHeightOfTree(treeOne->root),getHeightOfTree(treeTwo->root));
printf("|---------Height--------------|\n\n");
printf("Press enter to continue....\n");
getchar();
fflush(stdin);
}
if(ch==5)
{
printf("\n|---------Inorder--------------|\n");
treeIterator=createInorderIterator(treeOne,&success,&error);
while(hasNextInInorderIterator(&treeIterator))
{
city=(City*)getNextElementFromInorderIterator(&treeIterator,&success,&error);
printf("%-9s\n",city->name);
}
destoryTreeIterator(&treeIterator);
printf("--------------------------\n");
treeIterator=createInorderIterator(treeTwo,&success,&error);
while(hasNextInInorderIterator(&treeIterator))
{
city=(City*)getNextElementFromInorderIterator(&treeIterator,&success,&error);
printf("%-9s\n",city->name);
}
destoryTreeIterator(&treeIterator);
printf("|---------Inorder--------------|\n\n");
printf("Press enter to continue....\n");
getchar();
fflush(stdin);
}
if(ch==6)
{
printf("\n|---------Preorder--------------|\n");
treeIterator=createPreorderIterator(treeOne,&success,&error);
while(hasNextInPreorderIterator(&treeIterator))
{
city=(City*)getNextElementFromPreorderIterator(&treeIterator,&success,&error);
printf("%-9s\n",city->name);
}
destoryTreeIterator(&treeIterator);
printf("|---------Preorder--------------|\n\n");
printf("Press enter to continue....\n");
getchar();
fflush(stdin);
}
if(ch==7)
{
printf("\n|---------Postorder--------------|\n");
treeIterator=createPostorderIterator(treeOne,&success,&error);
while(hasNextInPostorderIterator(&treeIterator))
{
city=(City*)getNextElementFromPostorderIterator(&treeIterator,&success,&error);
printf("%-9s\n",city->name);
}
destoryTreeIterator(&treeIterator);
printf("|---------Postorder--------------|\n\n");
printf("Press enter to continue....\n");
getchar();
fflush(stdin);
}
if(ch==8)
{
printf("\n|---------Levelorder--------------|\n");
levelorderIterator=createLevelorderIterator(treeOne,&success,&error);
while(hasNextInLevelorderIterator(&levelorderIterator))
{
city=(City*)getNextElementFromLevelorderIterator(&levelorderIterator,&success,&error);
printf("%-9d. %s\n",city->code,city->name);
}
destoryLevelorderIterator(&levelorderIterator);
printf("--------------------------------\n");
levelorderIterator=createLevelorderIterator(treeTwo,&success,&error);
while(hasNextInLevelorderIterator(&levelorderIterator))
{
city=(City*)getNextElementFromLevelorderIterator(&levelorderIterator,&success,&error);
printf("%-9d. %s\n",city->code,city->name);
}
destoryLevelorderIterator(&levelorderIterator);
printf("|---------Levelorder--------------|\n\n");
printf("Press enter to continue....\n");
getchar();
fflush(stdin);
}
if(ch==9)
{
/*
printf("Enter a number : ");
scanf("%d",&x);
fflush(stdin);
num=(int *)getElementFromAvlTree(tree,(void*)&x,&success,&error);
printf("\n|---------Search--------------|\n");
if(success) printf("     Element found %d\n",*num);
else printf("     Element not found\n");
printf("|---------Search--------------|\n\n");
printf("Press enter to continue....\n");
getchar();
fflush(stdin);
*/
}
if(ch==10) break;
}
return 0;
}