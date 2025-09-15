#include<stdio.h>
#include<tm_matrix.h>
int main()
{
bool succ;
int e,f;
int **a,**b,**c;
int row,column;
row=32;
column=32;
a=createMatrix(row,column,&succ);
b=createMatrix(row,column,&succ);
for(e=0;e<row;e++) for(f=0;f<column;f++) 
{
a[e][f]=e+f+1;
b[e][f]=e+f+2;
}
c=matrixMultiplication(a,b,row,column);
for(e=0;e<row;e++,printf("\n")) for(f=0;f<column;f++) printf("%d ",c[e][f]);
free_matrix(a,row,column);
free_matrix(b,row,column);
free_matrix(c,row,column);
return 0;
}