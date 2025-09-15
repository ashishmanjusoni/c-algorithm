#include<stdio.h>
#include<tm_sll.h>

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
SinglyLinkedListIterator iterator;
SinglyLinkedList *list1;
int success;
int error;
list1=createSinglyLinkedList(&success,&error);
i1=95;
i2=65;
i3=-12;
i4=-6;
i5=0;
i6=10;
addIntoPriorityList(list1,(void *)&i1,predicate,&success,&error);
addIntoPriorityList(list1,(void *)&i2,predicate,&success,&error);
addIntoPriorityList(list1,(void *)&i3,predicate,&success,&error);
addIntoPriorityList(list1,(void *)&i4,predicate,&success,&error);
addIntoPriorityList(list1,(void *)&i5,predicate,&success,&error);
addIntoPriorityList(list1,(void *)&i6,predicate,&success,&error);
i7=1;
i8=123;
i9=1000;
i10=-786;
addIntoPriorityList(list1,(void*)&i7,predicate,&success,&error);
addIntoPriorityList(list1,(void*)&i8,predicate,&success,&error);
addIntoPriorityList(list1,(void*)&i9,predicate,&success,&error);
addIntoPriorityList(list1,(void*)&i10,predicate,&success,&error);
printf("-----------------------\n");
printf("Traverse list1  \n");
iterator=getSinglyLinkedListIterator(list1,&success,&error);
while(hasNextInSinglyLinkedListIterator(&iterator))
{
x=(int *)getElementFromSinglyLinkedListIterator(&iterator,&success,&error);
if(success==true) printf("%d\n",*x);
}
printf("-----------------------\n");
printf("Destroy list\n");
destroySinglyLinkedList(list1);
return 0;
}