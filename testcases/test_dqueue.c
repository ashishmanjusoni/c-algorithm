#include<stdio.h>
#include<tm_dqueue.h>
int main()
{
DQueue *dQueue;
int success;
int i1,i2,i3,i4,*i;
dQueue=createDQueue(&success);
i1=10;
i2=20;
i3=30;
i4=40;
addIntoRearDQueue(dQueue,(void*)&i1,&success);
addIntoRearDQueue(dQueue,(void*)&i2,&success);
addIntoFrontDQueue(dQueue,(void*)&i3,&success);
addIntoFrontDQueue(dQueue,(void*)&i4,&success);
printf("SIZE: %d\n",getSizeOfDQueue(dQueue));
while(!isDQueueEmpty(dQueue))
{
i=(int *)removeFromFrontDQueue(dQueue,&success);
printf("%d\n",*i);
i=(int *)removeFromRearDQueue(dQueue,&success);
printf("%d\n",*i);
}
destroyDQueue(dQueue);
return 0;
}