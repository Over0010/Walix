#include "string.h"
#include <stddef.h>

void * memcpy(void *dest, const void *src, size_t n){

  unsigned char *d = (unsigned char *)dest;
  const unsigned char *s = (const unsigned char *)src;

  for (size_t i=0 ; i<n ; i++){
    d[i] = s[i];
  }

  return dest;

}
void * memset(void *dest, int value, size_t n){

  unsigned char *d = (unsigned char *)dest;
  
  for(size_t i=0 ; i<n ; i++){
    d[i] = (unsigned char )value;
  }

  return dest;
}
void * memmove(void *dest, const void *src, size_t n){

  unsigned char *d = (unsigned char *)dest;
  const unsigned char *s = (const unsigned char *)src;

  if( d < s){
    for(size_t i=0; i<n ;i++){
      d[i] = s[i];
    }
  }else if( d > s){
    for(size_t i=n; i>0 ; i--){
      d[i-1] = s[i-1];
    }
  }

  return dest;

}
int memcmp(const void *s1, const void *s2, size_t n){

}

//calculate lenght of the string
size_t strlen(const char *s){

  for(size_t len = 0; *s != '\0'; s++){
    len++;
  }
  return len;
}
int strcmp(const char *s1, const char *s2){

}
int strncmp(const char *s1, const char *s2, size_t n){

}
char * strcpy(char *dest, const char *src){
  
}
