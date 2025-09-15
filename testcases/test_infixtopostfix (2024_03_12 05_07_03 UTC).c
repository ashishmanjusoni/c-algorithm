#include<stdio.h>
#include<tm_infix_postfix.h>
int main()
{
char infix[101],postfix[101];
int success,error;
printf("Enter infix expression:\n");
scanf("%s",infix);
fflush(stdin);
covertInfixToPostfix(infix,postfix,&success,&error);
printf("\nPostfix expression\n%s",postfix);
return 0;
}