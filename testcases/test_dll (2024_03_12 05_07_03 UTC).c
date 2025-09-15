#include<stdio.h>
#include<tm_dll.h>

int predicate(void *left,void *right)
{
int *l,*r;
l=(int *)left;
r=(int*)right;
return (*l)-(*r);
}
int main()
{
int i1,i2,i3,i4,i5,i6;
int i7,i8,i9,i10;
int *x,y,size;
DoublyLinkedListIterator iterator;
DoublyLinkedList *list1;
int success;
list1=createDoublyLinkedList(&success);
i1=95;
i2=65;
i3=-12;
i4=-6;
i5=0;
i6=10;
addToDoublyLinkedList(list1,(void*)&i1,&success);
addToDoublyLinkedList(list1,(void*)&i2,&success);
addToDoublyLinkedList(list1,(void*)&i3,&success);
addToDoublyLinkedList(list1,(void*)&i4,&success);
addToDoublyLinkedList(list1,(void*)&i5,&success);
addToDoublyLinkedList(list1,(void*)&i6,&success);
i7=1;
i8=123;
i9=1000;
i10=-786;
insertIntoDoublyLinkedList(list1,(void*)&i7,getSizeOfDoublyLinkedList(list1)-1,&success);
insertIntoDoublyLinkedList(list1,(void*)&i8,1,&success);
insertIntoDoublyLinkedList(list1,(void*)&i9,0,&success);
insertIntoDoublyLinkedList(list1,(void*)&i10,3,&success);
printf("-----------------------\n");
printf("Traverse list1  \n");
iterator=getForwardDoublyLinkedListIterator(list1,&success);
while(hasNextInDoublyLinkedListIterator(&iterator))
{
x=(int *)getNextElementFromDoublyLinkedListIterator(&iterator,&success);
if(success==true) printf("%d\n",*x);
}
printf("-----------------------\n");
while(!isDoublyLinkedListEmpty(list1))
{
x=(int*)removeFromDoublyLinkedList(list1,0,&success);
printf("%d\n",*x);
}
printf("Destroy list\n");
destroyDoublyLinkedList(list1);
return 0;
}