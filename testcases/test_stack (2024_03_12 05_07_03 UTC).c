#include<stdio.h>
#include<tm_stack.h>
int main()
{
Stack *stack;
StackIterator iterator;
int success;
int error;
struct abc
{
int lb,ub;
};
struct abc g;
struct abc *k;
stack=createStack(&success,&error);
g.lb=0;
g.ub=9;
pushOnStack(stack,(void *)&g,&success,&error);
printf("%d %d pushed on stack\n",g.lb,g.ub);
g=*((struct abc*)popFromStack(stack,&success,&error));
printf("%d %d popped from stack\n",g.lb,g.ub);
g.lb=8;
g.ub=9;
pushOnStack(stack,(void *)&g,&success,&error);
printf("%d %d pushed on stack\n",g.lb,g.ub);
g.lb=0;
g.ub=6;
pushOnStack(stack,(void *)&g,&success,&error);
printf("%d %d pushed on stack\n",g.lb,g.ub);
pushOnStack(stack,NULL,&success,&error);
printf("=============\nTraverse\n");
iterator=createStackIterator(stack,&success,&error);
while(hasNextInStack(&iterator))
{
k=(struct abc*)getElementFromStack(&iterator,&success,&error);
if(!k) printf("NULL value\n");
else printf("%d %d\n",k->lb,k->ub);
}
k=(struct abc*)popFromStack(stack,&success,&error);
if(!k) printf("NULL Value\n");
else printf("%d %d popped from stack\n",k->lb,k->ub);
g.lb=1;
g.ub=6;
pushOnStack(stack,(void *)&g,&success,&error);
printf("%d %d pushed on stack\n",g.lb,g.ub);
k=(struct abc*)popFromStack(stack,&success,&error);
if(!k) printf("NULL Value\n");
else printf("%d %d popped from stack\n",k->lb,k->ub);
g.lb=1;
g.ub=5;
pushOnStack(stack,(void *)&g,&success,&error);
printf("%d %d pushed on stack\n",g.lb,g.ub);
k=(struct abc*)popFromStack(stack,&success,&error);
if(!k) printf("NULL Value\n");
else printf("%d %d popped from stack\n",k->lb,k->ub);
g.lb=1;
g.ub=3;
pushOnStack(stack,(void *)&g,&success,&error);
printf("%d %d pushed on stack\n",g.lb,g.ub);
k=(struct abc*)popFromStack(stack,&success,&error);
if(!k) printf("NULL Value\n");
else printf("%d %d popped from stack\n",k->lb,k->ub);
g.lb=1;
g.ub=2;
pushOnStack(stack,(void *)&g,&success,&error);
printf("%d %d pushed on stack\n",g.lb,g.ub);
k=(struct abc*)popFromStack(stack,&success,&error);
if(!k) printf("NULL Value\n");
else printf("%d %d popped from stack\n",k->lb,k->ub);
k=(struct abc*)popFromStack(stack,&success,&error);
if(!k) printf("NULL Value\n");
else printf("%d %d popped from stack\n",k->lb,k->ub);
destroyStack(stack);
return 0;
}