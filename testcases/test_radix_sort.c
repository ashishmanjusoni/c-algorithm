#include<stdio.h>
#include<tm_sort.h>

int main()
{
int i;
int x[]={95,8743,98909,23410,986,-980,-6584,-987,-1263,8987,-4,76,-8987,-9091234,-56353};
radix_sort(x,15);
for(i=0;i<15;i++) printf("%d\n",x[i]);
return 0;
}
