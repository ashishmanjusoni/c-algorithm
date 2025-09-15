#ifndef __TM_MATRIX__H
#define __TM_MATRIX__H
#include<tm_const.h>
#include<tm_err.h>
#include<tm_common.h>

int ** createMatrix(int,int,bool *);
int ** matrixAddition(int **,int **,int,int);
int ** matrixSubstraction(int **,int **,int,int);
int ** matrixMultiplication(int **,int **,int,int);
void free_matrix(int **,int,int);

#endif
