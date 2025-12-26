#include<stdio.h>
#include<tm_binary_priority_queue.h>
#include<stdlib.h>
#include<tm_string.h>
typedef struct __$_route
{
char name[22];
int distance;
}Route;

int predicate(void *left, void *right)
{
Route *l,*r;
l=(Route *)left;
r=(Route *)right;
return l->distance - r->distance;
}

int predicate2(void *left,void *right)
{
Route *l,*r;
l=(Route*)left;
r=(Route*)right;
return equalsIgnorecase(l->name,r->name);
}

int main()
{
BinaryPriorityQueue *heap;
Route *data,*rm,*dis;
Route d1;
bool succ;
int err;
int y,ch,index;
heap=createBinaryPriorityQueue(predicate,&succ);
while(1)
{
printf("1. Add into heap\n");
printf("2. Remove from heap\n");
printf("3. Display heap \n");
printf("4. Exit\n");
printf("Enter your choice: ");
scanf("%d",&ch);
fflush(stdin);
if(ch==1)
{
data=(Route*)malloc(sizeof(Route));
printf("Enter name: ");
scanf("%s",data->name);
fflush(stdin);
printf("Enter a distance: ");
scanf("%d",&(data->distance));
fflush(stdin);
int index=elementAtBinaryPriorityQueue(heap,(void*)data,predicate2,&succ);
if(index>=0) 
{
updateElementAtBinaryPriorityQueue(heap,(void*)data,index,&succ);
if(succ) printf("Updated Successfully\n");
else printf("Failed to Update\n");
}
else 
{
addIntoBinaryPriorityQueue(heap,(void*)data,&succ,&err);
if(succ) printf("Added Successfully\n");
else printf("Failed to add\n");
}
}
if(ch==2)
{
rm=(Route*)removeFromBinaryPriorityQueue(heap,&succ,&err);
if(succ) printf("%s %d\n",rm->name, rm->distance);
else printf("Failed to remove\n");
}
if(ch==3)
{
if(isBinaryPriorityQueueEmpty(heap)) 
{
printf("No record found\n");
continue;
}
for(y=0;y<heap->binaryHeap->size;y++)
{
dis=(Route*) heap->binaryHeap->ptr[y];
printf("%s %d\n",dis->name,dis->distance);
}
}
if(ch==4) break;
}
destroyBinaryPriorityQueue(heap);
return 0;
}