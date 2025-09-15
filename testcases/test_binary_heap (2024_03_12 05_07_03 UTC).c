#include<stdio.h>
#include<tm_binary_heap.h>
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

int main()
{
BinaryHeap *heap;
Route *data,*rm,*dis;
Route d1;
bool succ;
int err;
int y,ch;
int index;
heap=createBinaryHeap(predicate,&succ);
while(1)
{
printf("1. Add into heap\n");
printf("2. Remove from heap\n");
printf("3. Display heap \n");
printf("4. Update element\n");
printf("5. Exit\n");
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
addIntoBinaryHeap(heap,(void*)data,&succ,&err);
if(succ) printf("Added Successfully\n");
else printf("Failed to add\n");
}
if(ch==2)
{
dis=(Route*)removeFromBinaryHeap(heap,&succ,&err);
if(succ) printf("%s %d Removed\n",dis->name,dis->distance);
else printf("Not removed\n");
}
if(ch==3)
{
if(isBinaryHeapEmpty(heap)) 
{
printf("No record found\n");
continue;
}
for(y=0;y<heap->size;y++)
{
dis=(Route*) elementAtIndexInBinaryHeap(heap,y,&succ);
if(succ) printf("%s %d\n",dis->name,dis->distance);
}
}
if(ch==5) break;
}
destroyBinaryHeap(heap);
return 0;
}