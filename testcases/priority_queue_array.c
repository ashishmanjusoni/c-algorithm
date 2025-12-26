#include<stdio.h>
#include<tm_priority_queue.h>
#include<stdlib.h>

int predicate(void *left,void *right)
{
return 0;
}
int main()
{
PriorityQueue **queue,**q;
int y,succ,error;
queue=(PriorityQueue**)malloc(sizeof(PriorityQueue*)*10);
printf("Creation -- %u\n",queue);
q=queue;
for(y=0;y<=9;y++,q++)
{
*q=createPriorityQueue(predicate,&succ,&error);
printf("%u --> %u\n",q,*q);
}
printf("\n===Clear===\n");
printf("Destroy -- %u\n",queue);
q=queue+9;
printf("Address : %u\n",q);
for(y=0;y<=9;y++,q--)
{
printf("%u --> %u\n",q,*q);
free(*q);
}
free(q);
return 0;
}