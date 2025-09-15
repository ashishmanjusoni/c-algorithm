#ifndef __TM_MATRIX__C
#define __TM_MATRIX__C
#include<stdlib.h>
#include<tm_matrix.h>

int ** createMatrix(int row,int column,bool *succ)
{
int i;
int **a;
if(*succ) *succ=FAILED;
if(row<=0 || column<=0) return NULL;
a=(int**)malloc(sizeof(int*)*row);
for(i=0;i<row;i++) a[i]=(int*)malloc(sizeof(int)*column);
if(*succ) *succ=SUCCESSFUL;
return a;
}
int ** matrixAddition(int **a,int **b,int row,int column)
{
int e,f;
int **c;
bool succ;
if(!a || !b) return NULL;
if(row<=0 || column<=0 || row>column) return NULL;
c=createMatrix(row,column,&succ);
for(e=0;e<row;e++) for(f=0;f<column;f++) c[e][f]=a[e][f]+b[e][f];
return c;
}
int ** matrixSubstraction(int **a,int **b,int row,int column)
{
int e,f;
int **c;
bool succ;
c=createMatrix(row,column,&succ);
for(e=0;e<row;e++) for(f=0;f<column;f++) c[e][f]=a[e][f]-b[e][f];
return c;
}

int ** _matrixMultiplication(int **a,int **b,int size)
{
int e,f,x,y,mid;
bool succ;

int **i,**j,**k,**l,**m,**n,**o,**p,**r,**s,**t,**u;
int **m1,**m2,**m3,**m4,**m5,**m6,**m7;
int **c,**ma,**ms,**mm;

if(size==1)
{
c=createMatrix(1,1,&succ);
c[0][0]=a[0][0]*b[0][0];
return c;
}
mid=size/2;
i=createMatrix(mid,mid,&succ);
for(e=0,x=0;e<mid;e++,x++) for(f=0,y=0;f<mid;f++,y++) i[x][y]=a[e][f];

j=createMatrix(mid,mid,&succ);
for(e=0,x=0;e<mid;e++,x++) for(f=mid,y=0;f<size;f++,y++) j[x][y]=a[e][f];

k=createMatrix(mid,mid,&succ);
for(e=mid,x=0;e<size;e++,x++) for(f=0,y=0;f<mid;f++,y++) k[x][y]=a[e][f];

l=createMatrix(mid,mid,&succ);
for(e=mid,x=0;e<size;e++,x++) for(f=mid,y=0;f<size;f++,y++) l[x][y]=a[e][f];

m=createMatrix(mid,mid,&succ);
for(e=0,x=0;e<mid;e++,x++) for(f=0,y=0;f<mid;f++,y++) m[x][y]=b[e][f];

n=createMatrix(mid,mid,&succ);
for(e=0,x=0;e<mid;e++,x++) for(f=mid,y=0;f<size;f++,y++) n[x][y]=b[e][f];

o=createMatrix(mid,mid,&succ);
for(e=mid,x=0;e<size;e++,x++) for(f=0,y=0;f<mid;f++,y++) o[x][y]=b[e][f];

p=createMatrix(mid,mid,&succ);
for(e=mid,x=0;e<size;e++,x++) for(f=mid,y=0;f<size;f++,y++) p[x][y]=b[e][f];

ms=matrixSubstraction(n,p,mid,mid);
m1=_matrixMultiplication(i,ms,mid);
free_matrix(ms,mid,mid);
ma=matrixAddition(i,j,mid,mid);
m2=_matrixMultiplication(ma,p,mid);
free_matrix(ma,mid,mid);
ma=matrixAddition(k,l,mid,mid);
m3=_matrixMultiplication(ma,m,mid);
free_matrix(ma,mid,mid);
ms=matrixSubstraction(o,m,mid,mid);
m4=_matrixMultiplication(l,ms,mid);
free_matrix(ms,mid,mid);
ma=matrixAddition(i,l,mid,mid);
mm=matrixAddition(m,p,mid,mid);
m5=_matrixMultiplication(ma,mm,mid);
free_matrix(ma,mid,mid);
free_matrix(mm,mid,mid);
ms=matrixSubstraction(j,l,mid,mid);
ma=matrixAddition(o,p,mid,mid);
m6=_matrixMultiplication(ms,ma,mid);
free_matrix(ms,mid,mid);
free_matrix(ma,mid,mid);
ms=matrixSubstraction(i,k,mid,mid);
ma=matrixAddition(m,n,mid,mid);
m7=_matrixMultiplication(ms,ma,mid);
free_matrix(ms,mid,mid);
free_matrix(ma,mid,mid);

ma=matrixAddition(m5,m4,mid,mid);
ms=matrixSubstraction(ma,m2,mid,mid);
free_matrix(ma,mid,mid);
r=matrixAddition(ms,m6,mid,mid);
free_matrix(ms,mid,mid);
s=matrixAddition(m1,m2,mid,mid);
t=matrixAddition(m3,m4,mid,mid);
ma=matrixAddition(m1,m5,mid,mid);
ms=matrixSubstraction(ma,m3,mid,mid);
free_matrix(ma,mid,mid);
u=matrixSubstraction(ms,m7,mid,mid);
free_matrix(ms,mid,mid);

c=createMatrix(size,size,&succ);
for(e=0,x=0;e<mid;e++,x++) for(f=0,y=0;f<mid;f++,y++) c[e][f]=r[x][y];
for(e=0,x=0;e<mid;e++,x++) for(f=mid,y=0;f<size;f++,y++) c[e][f]=s[x][y];
for(e=mid,x=0;e<size;e++,x++) for(f=0,y=0;f<mid;f++,y++) c[e][f]=t[x][y];
for(e=mid,x=0;e<size;e++,x++) for(f=mid,y=0;f<size;f++,y++) c[e][f]=u[x][y];

free_matrix(i,mid,mid);
free_matrix(j,mid,mid);
free_matrix(k,mid,mid);
free_matrix(l,mid,mid);
free_matrix(m,mid,mid);
free_matrix(n,mid,mid);
free_matrix(o,mid,mid);
free_matrix(p,mid,mid);
free_matrix(m1,mid,mid);
free_matrix(m2,mid,mid);
free_matrix(m3,mid,mid);
free_matrix(m4,mid,mid);
free_matrix(m5,mid,mid);
free_matrix(m6,mid,mid);
free_matrix(m7,mid,mid);
free_matrix(r,mid,mid);
free_matrix(s,mid,mid);
free_matrix(t,mid,mid);
free_matrix(u,mid,mid);
return c;
}

int ** matrixMultiplication(int **a,int **b,int row,int column)
{
return _matrixMultiplication(a,b,row);
}
void free_matrix(int **a,int row,int column)
{
int i;
if(!a) return;
for(i=0;i<row;i++) free(a[i]);
free(a);
}

#endif
