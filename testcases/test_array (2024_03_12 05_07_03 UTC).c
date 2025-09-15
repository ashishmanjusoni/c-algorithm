#include<stdio.h>
#include<stdlib.h>
#include<tm_array.h>
int main()
{
int i;
int *elem;
bool succ;
Array *array;
array=createArray(&succ);
printf("********\n");
for(i=0;i<=200;i++) 
{
elem=(int*)malloc(sizeof(int));
*elem=i;
setElementIntoArray(array,(void*)elem,i,&succ);
}
printf("Size of array: %d\n",getSizeOfArray(array));
printf("Capacity of array: %d\n",array->capacity);
for(i=0;i<getSizeOfArray(array);i++)
{
elem=(int*)getElementFromArray(array,i,&succ);
if(succ) printf(" [%d - %d], ",i,*elem);
}
printf("\n********\n");
clearArray(array);
printf("Size of array: %d\n",getSizeOfArray(array));
printf("Capacity of array: %d\n",array->capacity);
printf("\n******\n");
for(i=0;i<=300;i++) 
{
elem=(int*)malloc(sizeof(int));
*elem=i;
setElementIntoArray(array,(void*)elem,i,&succ);
}
printf("Size of array: %d\n",getSizeOfArray(array));
printf("Capacity of array: %d\n",array->capacity);
for(i=0;i<getSizeOfArray(array);i++)
{
elem=(int*)getElementFromArray(array,i,&succ);
if(succ) printf(" [%d - %d], ",i,*elem);
}
printf("\n********\n");
printf("Size of array: %d\n",getSizeOfArray(array));
printf("Capacity of array: %d\n",array->capacity);
destroyArray(array);
return 0;
}