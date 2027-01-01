#include "string.h"
#include <stddef.h>

void * memcpy(void *dest, const void *src, size_t n){

}
void * memset(void *dest, int value, size_t n){

}
void * memmove(void *dest, const void *src, size_t n){

}
int memcmp(const void *s1, const void *s2, size_t n){

}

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
