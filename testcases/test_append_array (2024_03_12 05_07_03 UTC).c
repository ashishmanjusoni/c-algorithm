#include<stdio.h>
#include<stdlib.h>
#include<tm_array.h>

int main()
{
int i,size;
int *elem;
bool succ;
Array *array,*addIt;
array=NULL;
addIt=NULL;
array=createArray(&succ);
/*
for(i=0;i<=200;i++)
{
elem=(int*)malloc(sizeof(int));
*elem=i;
addElementIntoArray(array,(void*)elem,&succ);
}
*/
addIt=createArray(&succ);
for(i=0;i<=200;i++)
{
elem=(int*)malloc(sizeof(int));
*elem=i+200;
addElementIntoArray(addIt,(void*)elem,&succ);
}
addAllIntoArray(array,addIt,&succ);
size=getSizeOfArray(array);
for(i=0;i<size;i++) 
{
elem=(int*)getElementFromArray(array,i);
printf("%d ",*elem);
free(elem);
}
printf("\n");
destroyArray(array);
destroyArray(addIt);
return 0;
}