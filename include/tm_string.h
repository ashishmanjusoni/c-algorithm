#ifndef __TM_STRING__H
#define __TM_STRING__H
#define EMPTY_STRING ""
#define size_m int
#include<tm_common.h>

int getStringLength(const char *);
char * copyString(char *dst, const char *src);
char * copynString(char *dst, const char *src,size_m num);
char * pasteFromString(char *dst,const char *src,int pasteFrom);
char * copyStringByIndex(int srcBegin, int srcEnd ,const char *src, char *dst,int dstBegin);
void reverseString(char *src);
int compareString(const char *str1, const char *str2,bool *success);
int compareNString(const void *str1, const void *str2,size_m num);
int compareNStringIgnorecase(const void *str1, const void *str2,size_m num);
int compareStringIgnorecase(const char *str1, const char *str2,bool *success);
bool equals(const char *str1,const char *str2);
bool equalsIgnorecase(const char *str1,const char *str2);
void toUppercase(char *str);
void toLowercase(char *str);
void capitalized(char *str);
bool find(const char *find, const char *src);
bool findIgnorecase(const char *find, const char *src);
bool findByChar(const char find, const char *src);
bool findByCharBetweenIndex(const char find, const char *src,int from,int to);
bool findByCharBetweenIndexIgnorecase(const char find, const char *src,int from,int to);
bool findByCharIgnorecase(const char find, const char *src);
void replace(char *find,char *rep, char *src,bool *succ);
void replaceIgnorecase(char *find,char *rep, char *src,bool *succ);
void replaceFirst(char *find,char *rep, char *src,bool *succ);
void replaceFirstIgnorecase(char *find,char *rep, char *src,bool *succ);
int wordCount(const char *src);
char * stringConcatenate(char *dst, const char *src);
char * stringnConcatenate(char *dst,const char *src,size_m num);
void ltrim(char *src);
void rtrim(char *src);
void trim(char *src);
int lastIndexOf(const char *find, const char *src);
int lastIndexOfFromIndex(char *find, const char *src, int fromIndex);
int lastIndexOfBetweenIndex(char *find, const char *src, int fromIndex,int toIndex);
int lastIndexOfIgnorecase(char *find, const char *src);
int lastIndexOfIgnorecaseFromIndex(char *find, const char *src, int fromIndex);
int lastIndexOfIgnorecaseBetweenIndex(char *find, const char *src, int fromIndex,int toIndex);
char charAt(const char *src,int index);
void * locateChar(const void *src,int value,size_m size);
char * substringFromChar(const char *src,char from);
char * substringFromIndex(const char *src,int from);
char * substringBetweenIndex(const char *src,int from,int to);
bool startsWith(const char *suffix,const char *src);
bool startsWithIgnorecase(const char *suffix,const char *src);
bool startsWithFromIndex(const char *suffix,const char *src,int fromIndex);
bool startsWithFromIndexIgnorecase(const char *suffix,const char *src,int fromIndex);
bool endsWith(const char *prefix,const char *src);
bool endsWithIgnorecase(const char *prefix,const char *src);
bool isEmpty(const char *str);
bool isBlank(const char *str);
int indexOf(const char *find, const char *src);
int indexOfFromIndex(const char *find, const char *src,int fromIndex);
int indexOfBetweenIndex(const char *find, const char *src, int fromIndex, int toIndex);
int indexOfIgnorecase(const char *find, const char *src);
int indexOfFromIndexIgnorecase(const char *find, const char *src,int fromIndex);
int indexOfBetweenIndexIgnorecase(const char *find, const char *src, int fromIndex, int toIndex);
char * intConversion(int num);
void * memoryCopy(void *destination, const void * source, size_m size);
void * memoryMove(void *destination, const void * source, size_m size);
const char * findFirstChar(const char * str, int character);

#endif