if(isStackEmpty(iterator->stack))
{
iterator->node=NULL;
}
else
{
while(!isStackEmpty(iterator->stack))
{
t=(TreeNode*)popFromStack(iterator->stack,success,error);
if(!success)
{
destroyStack(iterator->stack);
iterator->stack=NULL;
iterator->node=NULL;
return j->ptr;
}
if(!isStackEmpty(iterator->stack) && t->right!=NULL && t->right==(TreeNode*)elementAtTopOfStack(iterator->stack,success,error))
{
popFromStack(iterator->stack,success,error);
if(!success)
{
destroyStack(iterator->stack);
iterator->stack=NULL;
iterator->node=NULL;
return j->ptr;
}
pushOnStack(iterator->stack,(void*)t,success,error);
if(!success)
{
destroyStack(iterator->stack);
iterator->stack=NULL;
iterator->node=NULL;
return j->ptr;
}
t=t->right;
}
else
{
iterator->node=t;
break;
}
while(t)
{
if(t->right)
{
pushOnStack(iterator->stack,(void *)t->right,success,error);
if(!success)
{
destroyStack(iterator->stack);
iterator->stack=NULL;
iterator->node=NULL;
return j->ptr;
}
}
pushOnStack(iterator->stack,(void*)t,success,error);
if(!success)
{
destroyStack(iterator->stack);
iterator->stack=NULL;
iterator->node=NULL;
return j->ptr;
}
t=t->left;
}
}
}
