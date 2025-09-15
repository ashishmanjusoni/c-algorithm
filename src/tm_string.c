#ifndef __TM_STRING__C
#define __TM_STRING__C
#include<tm_string.h>
#include<stdlib.h>

int getStringLength(const char *m)
{
int x;
if(!m) return 0;
for(x=0;*m;x++,m++);
return x;
}

char * copyString(char *dst, const char *src)
{
char *e;
if(!src||!dst) return dst;
e=(char*)src;
while(*e)
{
*dst=*e;
dst++;
e++;
}
*dst='\0';
return dst;
}

char * copynString(char *dst, const char *src,size_m num)
{
const char *e;
char *f;
size_m i;
if(!src || !dst) return dst;
if(num<=0) return dst;
for(i=1,e=src,f=dst;i<=num && *e;*f=*e,e++,f++,i++);
return dst;
}

char * pasteFromString(char *dst,const char *src,int pasteFrom)
{
const char *e;
char *f;
if(!src || !dst) return dst;
if(pasteFrom<0) return dst;
for(e=src,f=dst+pasteFrom;*e;e++,f++) *f=*e;
*f='\0';
return dst;
}

char * copyStringByIndex(int srcBegin, int srcEnd ,const char *src, char *dst,int dstBegin)
{
char *s,*e,*f; 
if(!src || !dst) return dst;
if(srcBegin<0 || srcEnd<0) return dst;
if(dstBegin<0) return dst;
if(srcBegin>srcEnd) return dst;
if(getStringLength(src)<=srcBegin) return dst;
if(getStringLength(dst)<=dstBegin) return dst;
s=(char*)(src+srcBegin);
e=(char*)(src+srcEnd);
f=dst+dstBegin;
while(s<=e && *s)
{
*f=*s;
f++;
s++;
}
*f='\0';
return dst;
}

char * getLastAddress(char *src)
{
int len=getStringLength(src);
len--;
return (src+len);
}

void reverseString(char *src)
{
char *e,*f,g;
if(!src) return;
e=src;
f=getLastAddress(src);
while(e<f)
{
g=*e;
*e=*f;
*f=g;
e++;
f--;
}
}

int compareString(const char *str1, const char *str2,bool *success)
{
const char *e,*f;
if(success) *success=false;
if(!str1 && !str2)
{
if(success) *success=true;
return 0;
}
if(!str1 || !str2) return -1;
e=str1;
f=str2;
while(*e && *f && *e==*f) 
{
e++;
f++;
}
if(success) *success=true;
return *e-*f;
}

int compareNString(const void *str1, const void *str2,size_m num)
{
const char *e,*f;
int i;
if(!str1 && !str2) return 0;
if(!str1) return -1;
if(!str2) return 1;
e=(const char *)str1;
f=(const char *)str2;
if(num<=0) return *e-*f;
for(i=0;*e && *f && i<=num;i++,e++,f++) if(*e!=*f) return *e-*f;
return 0;
}

int compareNStringIgnorecase(const void *str1, const void *str2,size_m num)
{
const char *e,*f;
char a,b;
int i;
if(!str1 && !str2) return 0;
if(!str1) return -1;
if(!str2) return 1;
e=(const char *)str1;
f=(const char *)str2;
if(num<=0) return *e-*f;
for(i=0;i<=num;i++,e++,f++)
{
a=*e;
b=*f;
if(a>=65 && a<=90) a+=32;
if(b>=65 && b<=90) b+=32;
if(a!=b) return *e-*f;
}
return 0;
}

int compareStringIgnorecase(const char *str1, const char *str2,bool *success)
{
const char *e,*f;
char a,b;
if(success) *success=false;
if(!str1 && !str2)
{
if(success) *success=true;
return 0;
}
if(!str1 || !str2) return -1;
e=str1;
f=str2;
while(*e && *f) 
{
a=*e;
b=*f;
if(a>=65 && a<=91) a+=32;
if(b>=65 && b<=91) b+=32;
if(a!=b) break;
e++;
f++;
}
if(success) *success=true;
return *e-*f;
}

bool equals(const char *str1,const char *str2)
{
const char *e,*f;
if(!str1 && !str2) return true;
if(!str1 || !str2) return false;
e=str1;
f=str2;
while(*e && *f)
{
if(*e!=*f) return false;
e++;
f++;
}
if(*e || *f) return false;
return true;
}
bool equalsIgnorecase(const char *str1,const char *str2)
{
const char *e,*f;
char a,b;
if(!str1 && !str2) return true;
if(!str1 || !str2) return false;
e=str1;
f=str2;
while(*e && *f)
{
a=*e;
b=*f;
if(a>=65 && a<=91) a+=32;
if(b>=65 && b<=91) b+=32;
if(a!=b) return false;
e++;
f++;
}
return true;
}
void toUppercase(char *str)
{
char *e;
if(!str) return;
e=str;
while(*e)
{ 
if(*e>=97 && *e<=122) *e-=32;
e++;
}
}
void toLowercase(char *str)
{
char *e;
if(!str) return;
e=str;
while(*e)
{ 
if(*e>=65 && *e<=91) *e+=32;
e++;
}
}
void capitalized(char *str)
{
char *e;
if(!str) return;
e=str;
if(*e>=97 && *e<=122) *e-=32;
e++;
while(*e)
{
if(*e>=65 && *e<=91) *e+=32;
e++;
}
}

bool find(const char *find, const char *src)
{
const char *e,*f;
if(!find || !src) return false;
e=src;
while(1)
{
f=find;
while(*e && *e!=*f) e++;
if(!*e && !*f) return true;
if(!*e) return false;
while(*e && *f && *e==*f)
{
e++;
f++;
}
if(!*f) return true;
}
}

bool findByChar(const char find, const char *src)
{
const char *e;
if(!src || !find) return false;
e=src;
while(*e && *e!=find) e++;
if(!*e) return false;
return true;
}

bool findByCharIgnorecase(const char find, const char *src)
{
const char *e;
char a,b;
if(!src || !find) return false;
e=src;
a=find;
if(a>=65 && a<=90) a+=32;
while(*e)
{ 
b=*e;
if(b>=65 && b<=90) b+=32;
if(a==b) return true;
e++;
}
return false;
}

bool findByCharBetweenIndex(const char find, const char *src,int from,int to)
{
const char *e,*f;
int len;
if(!src || from<0 || to<0) return false;
len=getStringLength(src);
if(from>=len || to>=len) return false;
if(from>to) return false;
e=src+from;
f=src+to;
while(e<=f && find!=*e) e++;
if(e>f) return false;
return true;
}

bool findByCharBetweenIndexIgnorecase(const char find, const char *src,int from,int to)
{
const char *e,*f;
char a,b;
int len;
if(!src || from<0 || to<0) return false;
len=getStringLength(src);
if(from>=len || to>=len) return false;
if(from>to) return false;
e=src+from;
f=src+to;
a=find;
if(a>=65 && a<=90) a+=32;
while(e<=f)
{
b=*e;
if(b>=65 && b<=90) b+=32;
if(a==b) break;
e++;
}
if(e>f) return false;
return true;
}

bool findIgnorecase(const char *find, const char *src)
{
const char *e,*f;
char a,b;
if(!find || !src) return false;
e=src;
while(1)
{
f=find;
b=*f;
if(b>=65 && b<=91) b+=32;
while(*e)
{
a=*e;
if(a>=65 && a<=91) a+=32;
if(a==b) break;
e++;
}
if(!*e && !*f) return true;
if(!*e) return false;
while(*e && *f)
{
a=*e;
if(a>=65 && a<=91) a+=32;
b=*f;
if(b>=65 && b<=91) b+=32;
if(a!=b) break;
e++;
f++;
}
if(!*f) return true;
}
}

void replace(char *find,char *rep, char *src,bool *succ)
{
char *e,*f,*g,*x,*a,*b;
int len1,len2,diff;
if(succ) *succ=false;
if(!src || !find || !rep) return;
e=src;
len1=getStringLength(find);
len2=getStringLength(rep);
while(1)
{
f=find;
while(*e && *e!=*f) e++;
if(!*e) break;
x=e;
while(*e && *f && *e==*f) 
{
e++;
f++;
}
if(!*f)
{
g=rep;
if(len2>len1)
{
diff=len2-len1;
a=e;
while(*a) a++;
b=a+diff;
while(a>=e)
{
*b=*a;
a--;
b--;
}
}
if(len2<len1)
{
diff=len1-len2;
b=e;
a=b-diff;
while(*b)
{
*a=*b;
a++;
b++;
}
*a='\0';
}
while(*g)
{
*x=*g;
g++;
x++;
}
e=x;
}
}
if(succ) *succ=true;
}

void replaceIgnorecase(char *find,char *rep, char *src,bool *succ)
{
char *e,*f,*g,*x,*a,*b,p,q;
int len1,len2,diff;
if(succ) *succ=false;
if(!src || !find || !rep) return ;
e=src;
while(1)
{
f=find;
q=*f;
if(q>=65 && q<=91) q+=32;
len1=getStringLength(find);
len2=getStringLength(rep);
while(*e)
{
p=*e;
if(p>=65 && p<=91) p+=32;
if(p==q) break;
e++;
}
if(!*e) break;
x=e;
while(*e && *f)
{
p=*e;
if(p>=65 && p<=91) p+=32;
q=*f;
if(q>=65 && q<=91) q+=32;
if(p!=q) break;
e++;
f++;
}
if(!*f)
{
if(len2>len1)
{
diff=len2-len1;
a=e;
while(*a) a++;
b=a+diff;
while(a>=e)
{
*b=*a;
a--;
b--;
}
}
else if(len2<len1)
{
diff=len1-len2;
b=e;
a=b-diff;
while(*b)
{
*a=*b;
a++;
b++;
}
*a='\0';
}
g=rep;
while(*g)
{
*x=*g;
x++;
g++;
}
e=x;
}
}
if(succ) *succ=true;
}

void replaceFirst(char *find,char *rep, char *src,bool *succ)
{
char *e,*f,*g,*a,*b,*x;
int len1,len2,diff;
if(succ) *succ=false;
if(!src || !find || !rep) return;
e=src;
len1=getStringLength(find);
len2=getStringLength(rep);
while(1)
{
f=find;
while(*e && *e!=*f) e++;
if(!*e) break;
x=e;
while(*e && *f && *e==*f) 
{
e++;
f++;
}
if(!*f)
{
if(len2>len1)
{
diff=len2-len1;
a=e;
while(*a) a++;
b=a+diff;
while(a>=e)
{
*b=*a;
a--;
b--;
}
}
if(len2<len1)
{
diff=len1-len2;
b=e;
a=b-diff;
while(*b)
{
*a=*b;
a++;
b++;
}
*a='\0';
}
g=rep;
while(*g)
{
*x=*g;
g++;
x++;
}
break;
}
}
if(succ) *succ=true;
}

void replaceFirstIgnorecase(char *find,char *rep, char *src,bool *succ)
{
char *e,*f,*g,*a,*x,*b,p,q;
int len1,len2,diff;
if(succ) *succ=true;
if(!src || !find || !rep) return;
e=src;
len1=getStringLength(find);
len2=getStringLength(rep);
while(1)
{
f=find;
q=*f;
if(q>=65 && q<=91) q+=32;
while(*e)
{
p=*e;
if(p>=65 && p<=91) p+=32;
if(p==q) break;
e++;
}
if(!*e) break;
x=e;
while(*e && *f)
{
p=*e;
q=*f;
if(p>=65 && p<=91) p+=32;
if(q>=65 && q<=91) q+=32;
if(p!=q) break;
e++;
f++;
}
if(!*f)
{
if(len2>len1)
{
diff=len2-len1;
a=e;
while(*a) a++;
b=a+diff;
while(a>=e)
{
*b=*a;
a--;
b--;
}
}
if(len2<len1)
{
diff=len1-len2;
b=e;
a=b-diff;
while(*b)
{
*a=*b;
a++;
b++;
}
*a='\0';
}
g=rep;
while(*g)
{
*x=*g;
g++;
x++;
}
break;
}
}
if(succ) *succ=true;
}

int wordCount(const char *src)
{
const char *e;
int count;
count=0;
if(!src) return count;
e=src;
while(1)
{
while(*e && *e==' ') e++;
if(!*e) break;
count++;
while(*e && *e!=' ') e++;
}
return count;
}

char * stringConcatenate(char *dst,const char *src)
{
const char *e;
char *f;
if(!src || !dst) return dst;
f=getLastAddress(dst);
for(e=src,f++;*e;*f=*e,e++,f++);
*f='\0';
return f;
}

char * stringnConcatenate(char *dst,const char *src,size_m num)
{
const char *e;
char *f;
int i;
if(!src || !dst) return dst;
if(num<=0) return dst;
f=getLastAddress(dst);
for(e=src,f++,i=0;*e && i<=num;e++,f++,i++) *f=*e;
*f='\0';
return f;
}

void ltrim(char *src)
{
char *e,*f;
if(!src) return;
for(f=src;*f && *f==' ';f++);
for(e=src;*f;*e=*f,e++,f++);
*e='\0';
}

void rtrim(char *src)
{
char *e;
if(!src) return;
for(e=src;*e;e++);
e--;
for(;e>=src && *e==' ';e--);
e++;
*e='\0';
}

void trim(char *src)
{
char *e,*f;
if(!src) return;
e=src;
f=src;
while(1)
{
for(;*f && *f==' ';f++);
if(!*f) break;
for(;*f && *f!=' ';*e=*f,e++,f++);
*e=' ';
e++;
}
if(e>src)
{
e--; 
*e='\0';
}
else *e='\0';
}

int lastIndexOf(const char *find, const char *src)
{
const char *e,*f,*g;
if(!src || !find) return -1;
e=src;
while(*e) e++;
e--;
f=find;
while(*f) f++;
f--;
while(1)
{
g=f;
while(e>=src && *e!=*g) e--;
if(e<src) break;
while(e>=src && g>=find && *e==*g)
{
e--;
g--;
}
if(g<find)
{
e++;
return e-src;
}
}
return -1;
}

int lastIndexOfFromIndex(char *find, const char *src, int fromIndex)
{
const char *d,*e,*f,*g;
int len,index;
if(!src || !find) return -1;
len=getStringLength(src);
if(fromIndex<0 || fromIndex>=len) return -1;
index=-1;
d=src+fromIndex;
e=d;
while(*e) e++;
e--;
f=find;
while(*f) f++;
f--;
while(1)
{
g=f;
while(e>=d && *e!=*g) e--;
if(e<d) break;
while(e>=d && g>=f && *e==*g)
{
e--;
g--;
}
if(g<find)
{
e++;
index=e-src;
break;
}
}
return index;
}

int lastIndexOfBetweenIndex(char *find, const char *src, int fromIndex,int toIndex)
{
const char *e,*f,*g,*h;
int len;
len=getStringLength(src);
if(!src || !find || fromIndex<0 || toIndex<0 || fromIndex>toIndex || fromIndex>=len || toIndex>=len) return -1;
e=src+fromIndex;
f=src+toIndex;
g=find;
while(*g) g++;
g--;
while(1)
{
h=g;
while(f>=e && *f!=*h) f--;
if(f<e) break;
while(f>=e && h>=find && *f==*h)
{
f--;
h--;
}
if(h<find) 
{
f++;
return f-src;
}
}
return -1;
}

int lastIndexOfIgnorecase(char *find, const char *src)
{
const char *e,*f,*g;
char a,b;
if(!src || !find) return -1;
e=src;
while(*e) e++;
e--;
f=find;
while(*f) f++;
f--;
while(1)
{
g=f;
b=*g;
if(b>=65 && b<=90) b+=32;
while(e>=src) 
{
a=*e;
if(a>=65 && a<=90) a+=32;
if(a==b) break;
e--;
}
if(e<src) break;
while(e>=src && g>=find) 
{
b=*g;
if(b>=65 && b<=90) b+=32;
a=*e;
if(a>=65 && a<=90) a+=32;
if(a!=b) break;
e--;
g--;
}
if(g<find)
{
e++;
return e-src;
}
}
return -1;
}

int lastIndexOfIgnorecaseFromIndex(char *find, const char *src, int fromIndex)
{
const char *e,*f,*g,*h;
char a,b;
int len;
if(!src||!find) return -1;
len=getStringLength(src);
if(fromIndex>=len||fromIndex<0) return -1;
e=src;
while(*e) e++;
e--;
h=src+fromIndex;
f=find;
while(*f) f++;
f--;
while(1)
{
g=f;
b=*g;
if(b>=65 && b<=90) b+=32;
while(e>=h)
{
a=*e;
if(a>=65 && a<=90) a+=32;
if(a==b) break;
e--;
} 
if(e<h) break;
while(e>=h && g>=find)
{
b=*g;
if(b>=65 && b<=90) b+=32;
a=*e;
if(a>=65 && a<=90) a+=32;
e--;
g--;
}
if(g<find)
{
e++;
return e-src;
}
}
return -1;
}

int lastIndexOfIgnorecaseBetweenIndex(char *find, const char *src, int fromIndex,int toIndex)
{
const char *e,*f,*g,*h;
char a,b;
int len;
if(!src||!find) return -1;
len=getStringLength(src);
if(fromIndex<0 || toIndex<0 || fromIndex>=len || toIndex>=len) return -1;
e=src+toIndex;
h=src+fromIndex;
f=find;
while(*f) f++;
f--;
while(1)
{
g=f;
b=*g;
if(b>=65 && b<=90) b+=32;
while(e>=h)
{
a=*e;
if(a>=65 && a<=90) a+=32;
if(a==b) break;
e--;
}
if(e<h) break;
while(e>=h && g>=find)
{
b=*g;
if(b>=65 && b<=90) b+=32;
a=*e;
if(a>=65 && a<=90) a+=32;
if(a!=b) break;
e--;
g--;
}
if(g<find)
{
e++;
return e-src;
}
}
return -1;
}

char charAt(const char *src,int index)
{
int len;
if(!src) return '\0';
len=getStringLength(src);
if(index<0 || index>=len) return '\0';
return src[index];
}

void * locateChar(const void *src,int value,size_m size)
{
const char *n;
unsigned char a;
bool found;
if(!src) return NULL;
int i;
n=(const char *)src;
found=false;
a=(unsigned char)value;
for(i=0;i<size && *n;n++,i++)
{ 
if(a==*n)
{
found=true;
break;
}
}
if(found) return (void*)n;
else return NULL;
}

char * substringFromChar(const char *src,char from)
{
char *subStr,a,*g;
const char *e,*f;
if(!src || !*src) return NULL;
f=src;
while(*f) f++;
e=src;
while(*e)
{
a=*e;
if(a>=65 && a<=90) a+=32;
if(a==from) break;
e++;
}
if(!*e) return NULL;
subStr=(char*)malloc(sizeof(char)*(f-e+1));
g=subStr;
while(*e)
{
*g=*e;
e++;
g++;
}
*g='\0';
return subStr;
}

char * substringFromIndex(const char *src,int from)
{
const char *e;
char *subString,*f;
int len;
len=getStringLength(src);
if(!src || from<0 || from>len) return NULL;
e=src+from;
subString=(char*)malloc(sizeof(char)*(len-from+1));
f=subString;
while(*e)
{
*f=*e;
f++;
e++;
}
*f='\0';
return subString;
}

char * substringBetweenIndex(const char *src,int from,int to)
{
const char *e,*f;
char *substring,*g;
int len;
if(!src || from<0 || to<0 || from>to) return NULL;
len=getStringLength(src);
if(from>len || to>len) return NULL;
e=src+from;
f=src+to;
substring=(char*)malloc(sizeof(char)*(to-from+2));
g=substring;
while(e<=f)
{
*g=*e;
e++;
g++;
}
*g='\0';
return substring;
}

bool startsWith(const char *suffix,const char *src)
{
const char *e,*f;
if(!suffix || !src) return false;
e=src;
f=suffix;
while(*e && *f && *e==*f)
{
e++;
f++;
}
if(!*f) return true;
return false;
}

bool startsWithIgnorecase(const char *suffix,const char *src)
{
const char *e,*f;
char a,b;
if(!src || !suffix) return false;
e=src;
f=suffix;
while(*e && *f)
{
a=*e;
b=*f;
if(a>=65 && a<=90) a+=32;
if(b>=64 && b<=90) b+=32;
if(a!=b) break;
e++;
f++;
}
if(!*f) return true;
return false;
}

bool startsWithFromIndex(const char *suffix,const char *src,int fromIndex)
{
const char *e,*f;
if(!src || !suffix || fromIndex<0 || fromIndex>=getStringLength(src)) return false;
e=src+fromIndex;
f=suffix;
while(*e && *f && *e==*f)
{
e++;
f++;
}
if(!*f) return true;
return false;
}

bool startsWithFromIndexIgnorecase(const char *suffix,const char *src,int fromIndex)
{
const char *e,*f;
char a,b;
if(!src || !suffix || fromIndex<0 || fromIndex>=getStringLength(src)) return false;
e=src+fromIndex;
f=suffix;
while(*e && *f)
{
a=*e;
b=*f;
if(a>=65 && a<=90) a+=32;
if(b>=65 && b<=90) b+=32;
if(a!=b) break;
e++;
f++;
}
if(!*f) return true;
return false;
}

bool endsWith(const char *prefix,const char *src)
{
const char *e,*f;
int srcLen,pLen;
if(!src || !prefix) return false;
srcLen=getStringLength(src);
if(srcLen<=0) return false;
pLen=getStringLength(prefix);
if(pLen<=0) return false;
e=src+(srcLen-1);
f=prefix+(pLen-1);
while(e>=src && f>=prefix && *e==*f)
{
e--;
f--;
}
if(f<prefix) return true;
return false;
}

bool endsWithIgnorecase(const char *prefix,const char *src)
{
const char *e,*f;
char a,b;
int srcLen,pLen;
if(!src || !prefix) return false;
srcLen=getStringLength(src);
if(srcLen<=0) return false;
pLen=getStringLength(prefix);
if(pLen<=0) return false;
e=src+(srcLen-1);
f=prefix+(pLen-1);
while(e>=src && f>=prefix)
{
a=*e;
b=*f;
if(a>=65 && a<=90) a+=32;
if(b>=65 && b<=90) b+=32;
if(a!=b) break;
e--;
f--;
}
if(f<prefix) return true;
return false;
}

bool isEmpty(const char *str)
{
if(!str) return true;
if(getStringLength(str)<=0) return true;
return false;
}

bool isBlank(const char *str)
{
const char *e;
if(isEmpty(str)) return true;
e=str;
while(*e && *e==' ') e++;
if(!*e) return true;
return false;
}

int indexOf(const char *find, const char *src)
{
const char *e,*f;
int index;
if(!find || !src) return -1;
if(getStringLength(find)<=0 || getStringLength(src)<=0) return -1;
index=-1;
e=src;
while(1)
{
f=find;
while(*e && *e!=*f) e++;
if(!*e) break;
index=e-src;
while(*e && *f && *e==*f)
{
e++;
f++;
}
if(!*f) break;
}
return index;
}

int indexOfFromIndex(const char *find, const char *src,int fromIndex)
{
const char *e,*f,*a;
int index;
if(!src || !find) return -1;
if(fromIndex<0 || fromIndex>getStringLength(src))  return -1;
if(getStringLength(src)<=0 || getStringLength(find)<=0) return -1;
index=-1;
e=src+fromIndex;
while(1)
{
f=find;
while(*e && *e!=*f) e++;
if(!*e) break;
a=e;
while(*e && *f && *e==*f)
{
e++;
f++;
}
if(!*f) 
{
index=a-src;
break;
}
}
return index;
}
int indexOfBetweenIndex(const char *find, const char *src, int fromIndex, int toIndex)
{
const char *e,*f,*a,*b;
int index,sLen,fLen;
sLen=getStringLength(src);
fLen=getStringLength(find);
if(!src || !find) return -1;
if(fromIndex<0 || fromIndex>=sLen)  return -1;
if(toIndex<0 || toIndex>=sLen) return -1;
if(getStringLength(src)<=0 || getStringLength(find)<=0) return -1;
index=-1;
e=src+fromIndex;
f=src+toIndex;
while(1)
{
a=find;
while(e<=f && *e!=*a) e++;
if(e>f) break;
b=e;
while(e<=f && *a && *e==*a)
{
e++;
a++;
}
if(!*a)
{
index=b-src;
break;
}
}
return index;
}
int indexOfIgnorecase(const char *find, const char *src)
{
const char *e,*f;
char a,b;
int index;
if(!src || !find || getStringLength(src)<=0 || getStringLength(find)<=0) return -1;
e=src;
while(1)
{
f=find;
b=*f;
if(b>=65 && b<=90) b+=32;
while(*e)
{
a=*e;
if(a>=65 && a<=90) a+=32;
if(a==b) break;
e++;
}
if(!*e) break;
index=e-src;
while(*f && *e)
{
a=*e;
b=*f;
if(a>=65 && a<=90) a+=32;
if(b>=65 && b<=90) b+=32;
if(a!=b) break;
e++;
f++;
}
if(!*f) break;
}
return index;
}

int indexOfFromIndexIgnorecase(const char *find, const char *src,int fromIndex)
{
const char *e,*f,*a;
char b,c;
int index;
if(!src || !find) return -1;
if(fromIndex<0 || fromIndex>getStringLength(src))  return -1;
if(getStringLength(src)<=0 || getStringLength(find)<=0) return -1;
index=-1;
e=src+fromIndex;
while(1)
{
f=find;
c=*f;
if(c>=65 && c<=90) c+=32;
while(*e)
{
b=*e;
if(b>=65 && b<=90) b+=32;
if(b==c) break; 
e++;
}
if(!*e) break;
a=e;
while(*e && *f)
{
b=*e;
c=*f;
if(b>=65 && b<=90) b+=32;
if(c>=65 && c<=90) c+=32;
if(b!=c) break;
e++;
f++;
}
if(!*f) 
{
index=a-src;
break;
}
}
return index;
}
int indexOfBetweenIndexIgnorecase(const char *find, const char *src, int fromIndex, int toIndex)
{
const char *e,*f,*a,*b;
char p,q;
int index,sLen,fLen;
sLen=getStringLength(src);
fLen=getStringLength(find);
if(!src || !find) return -1;
if(fromIndex<0 || fromIndex>=sLen)  return -1;
if(toIndex<0 || toIndex>=sLen) return -1;
if(getStringLength(src)<=0 || getStringLength(find)<=0) return -1;
index=-1;
e=src+fromIndex;
f=src+toIndex;
while(1)
{
a=find;
q=*a;
if(q>=65 && q<=90) q+=32; 
while(e<=f) 
{
p=*e;
if(p>=65 && p<=90) p+=32;
if(p==q) break;
e++;
}
if(e>f) break;
b=e;
while(e<=f && *a)
{
p=*e;
if(p>=65 && p<=90) p+=32;
q=*a;
if(q>=65 && q<=90) q+=32;
if(p!=q) break;
e++;
a++;
}
if(!*a)
{
index=b-src;
break;
}
}
return index;
}

char * intConversion(int num)
{
int x,dc,y,i;
char *str;
x=num;
if(x<0) x*=-1;
dc=1;
y=1;
while(x>9)
{
y*=10;
dc++;
x/=10;
}
str=(char*)malloc(sizeof(char)*dc+2);
x=num;
i=0;
if(x<0)
{ 
x*=-1;
str[i++]='-';
}
while(y>0)
{
str[i++]=48+x/y;
x%=y;
y/=10;
}
str[i]='\0';
return str;
}

void * memoryCopy(void *destination, const void * source, size_m size)
{
int x;
char *a,*b;
if(!source || !destination) return destination;
if(size<=0) return destination;
x=0;
a=(char*)source;
b=(char*)destination;
while(x<size)
{
*(b+x)=*(a+x);
x++;
}
return destination;
}

void * memoryMove(void *destination, const void * source, size_m size)
{
int x;
char *a,*b;
if(!destination || !source) return destination;
if(size<=0) return destination;
x=0;
a=(char*)source;
b=(char*)destination;
while(x<size)
{
if(destination==(a+x)) a=(char*)source;
*b=*a;
a++;
b++;
x++;
}
return destination;
}

const char * findFirstChar(const char * str, int character)
{
const char *e;
if(!str) return NULL;
for(e=str;*e && *e!=character;e++);
if(!*e) return NULL;
return e;
}


#endif