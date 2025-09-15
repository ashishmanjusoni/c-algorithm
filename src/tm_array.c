#ifndef __TM_ARRAY__C
#define __TM_ARRAY__C
#include<stdlib.h>
#include<tm_array.h>

Array * createArray(bool *success)
{
Array *array;
if(success) *success=FAILED;
array=(Array *)malloc(sizeof(Array));
if(!array) return NULL;
array->ptr=NULL;
array->size=0;
array->capacity=0;
if(success) *success=SUCCESSFUL;
return array;
}
void destroyArray(Array *array)
{
int i,limit;
if(!array) return;
if(!array->ptr) return;
limit=array->size%10;
i=0;
while(i<=limit)
{
if(array->ptr[i])  free(array->ptr[i]);
i++;
}
free(array->ptr);
free(array);
}
void clearArray(Array *array)
{
if(!array) return;
array->size=0;
}
bool isArrayEmpty(Array *array)
{
if(!array) return false;
return array->size==0;
}
int getSizeOfArray(Array *array)
{
if(!array) return 0;
return array->size;
}

void addRow(Array *array,int rowIndex,bool *success)
{
int cap,i;
void ***tmp;
if(success) *success=FAILED;
if(rowIndex>=array->capacity || !array->ptr)
{
cap=rowIndex;
if(cap%10!=0) cap+=(10-(cap%10));
else cap+=10;
tmp=(void***)calloc(cap,sizeof(void**));
if(!tmp) return;
for(i=0;i<array->capacity;i++) tmp[i]=array->ptr[i];
array->capacity=cap;
if(array->ptr) free(array->ptr);
array->ptr=tmp;
}
if(!array->ptr[rowIndex])
{ 
array->ptr[rowIndex]=(void**)calloc(10,sizeof(void*));
if(!array->ptr[rowIndex]) return;
}
if(success) *success=SUCCESSFUL;
}

void * setElementIntoArray(Array *array,void *data,int index,bool *success)
{
int rowIndex,columnIndex;
int cap;
int i;
void ***tmp;
bool succ;
if(success) *success=FAILED;
if(!array || !data || index<0) return NULL;
rowIndex=index/10;
columnIndex=index%10;
addRow(array,rowIndex,&succ);
if(!succ) return NULL;
array->ptr[rowIndex][columnIndex]=data;
if(index>=array->size) array->size=index+1;
if(success) *success=SUCCESSFUL;
return data;
}
void * addElementIntoArray(Array *array,void *data,bool *success)
{
bool succ;
int rowIndex,columnIndex;
if(success) *success=FAILED;
if(!array || !data) return NULL;
rowIndex=array->size/10;
columnIndex=array->size%10;
addRow(array,rowIndex,&succ);
if(!succ) return NULL;
array->ptr[rowIndex][columnIndex]=data;
if(!success) return data;
array->size++;
if(success) *success=SUCCESSFUL;
return data;
}
void *getElementFromArray(Array *array,int index)
{
void *data;
int rowIndex,columnIndex;
if(!array) return NULL;
if(index<0 || index>=array->size) return NULL;
rowIndex=index/10;
columnIndex=index%10;
if(!array->ptr[rowIndex]) return NULL;
data=array->ptr[rowIndex][columnIndex];
if(!data) return NULL;
return data;
}
void addAllIntoArray(Array *array,Array *addIt,bool *success)
{
int i,size;
if(!array || !addIt) return;
size=getSizeOfArray(addIt);
if(size<=0) return;
for(i=0;i<size;i++) addElementIntoArray(array,getElementFromArray(addIt,i),success);
}

#endif