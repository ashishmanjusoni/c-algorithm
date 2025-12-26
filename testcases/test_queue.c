#include<stdio.h>
#include<tm_queue.h>
int main()
{
Queue *queue;
int success,error;
int i1,i2,i3,i4,*i;
queue=createQueue(&success,&error);
i1=10;
i2=20;
i3=30;
i4=40;
addIntoQueue(queue,(void *)&i1,&success,&error);
printf("%d added into queue\n",i1);
addIntoQueue(queue,(void *)&i2,&success,&error);
printf("%d added into queue\n",i2);
addIntoQueue(queue,(void *)&i3,&success,&error);
printf("%d added into queue\n",i3);
addIntoQueue(queue,(void *)&i4,&success,&error);
printf("%d added into queue\n",i4);
printf("Size of queue is %d\n", getSizeOfQueue(queue));
i=(int *)elementAtTopOfQueue(queue,&success,&error);
printf("Element at top : %d\n",*i);
printf("Remove element from queue\n");
while(!isQueueEmpty(queue))
{
i=(int *)removeFromQueue(queue,&success,&error);
printf("%d\n",*i);
}
destroyQueue(queue);
return 0;
}