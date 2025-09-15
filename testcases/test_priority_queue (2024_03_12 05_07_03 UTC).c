#include<stdio.h>
#include<stdlib.h>
#include<tm_priority_queue.h>

int predicate(void *left,void *right)
{
int *l,*r;
l=(int*)left;
r=(int*)right;
return *l-*r;
}

int main()
{
PriorityQueue *pQueue;
bool succ,found;
int *elem,ch,i,updateElem,replaceElem;
pQueue=createPriorityQueue(predicate,&succ);
if(!succ) 
{
printf("Queue is not created\n");
return 0;
}
while(1)
{
printf("1. Add\n");
printf("2. Remove\n");
printf("3. Update\n");
printf("4. List\n");
printf("5. Exit\n");
printf("Enter your Choice: ");
scanf("%d",&ch);
fflush(stdin);
if(ch==1)
{
elem=(int*)malloc(sizeof(int));
printf("Enter a number: ");
scanf("%d",elem);
fflush(stdin);
pushIntoPriorityQueue(pQueue,(void*)elem,&succ);
if(succ) printf("Added, size is : %d\n",getSizeOfPriorityQueue(pQueue));
}
if(ch==2)
{
if(getSizeOfPriorityQueue(pQueue)<=0) 
{
printf("No record found\n");
continue;
}
elem=(int*)elementAtTopInPriorityQueue(pQueue);
if(elem)
{ 
printf("Element Popped : %d\n ",*elem);
popFromPriorityQueue(pQueue,&succ);
free(elem);
}
}
if(ch==3) 
{
printf("Enter the number want's to update: ");
scanf("%d",&updateElem);
fflush(stdin);
found=false;
for(i=0;i<getSizeOfPriorityQueue(pQueue);i++)
{
elem=(int*)getElementFromPriorityQueue(pQueue,i);
if(*elem==updateElem)
{
found=true;
break;
}
}
if(!found) 
{
printf("%d is not found in priority queue\n",updateElem);
continue;
}
printf("Enter the number which is going to replace the number: ");
scanf("%d",&replaceElem);
fflush(stdin);
elem=(int*)malloc(sizeof(int));
*elem=replaceElem;
updateElementInPriorityQueue(pQueue,(void*)elem,i,&succ);
}
if(ch==4)
{
for(i=0;i<getSizeOfPriorityQueue(pQueue);i++)
{
elem=(int*)getElementFromPriorityQueue(pQueue,i);
printf("%d\n",*elem);
}
}
if(ch==5) break;
}
destroyPriorityQueue(pQueue);
printf("END\n");
return 0;
}