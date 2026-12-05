
#ifndef LIB_H
#define LIB_H

#define _GNU_SOURCE

#include <stddef.h>
//#include <string.h>
//#include <strings.h>
//#include <ctype.h>
#include <stdio.h>

/* =========================================
   STRING MANIPULATION
   ========================================= */

size_t my_strlen(const char *s)
{
    const char *p = s;
    size_t size = 0;

    while (*p++)
        size++;

    return size;
}

char *my_stpcpy(char *restrict dst, const char *restrict src)
{

}

char *my_strcpy(char *restrict dst, const char *restrict src)
{

    
}

char *my_strcat(char *restrict dst, const char *restrict src)
{

}

char *my_strncpy(char *restrict dst, const char *restrict src, size_t dsize)
{

}

char *my_stpncpy(char *restrict dst, const char *restrict src, size_t dsize)
{

}

int my_strcmp(const char *s1, const char *s2)
{

}

int my_strncmp(const char *s1, const char *s2, size_t n)
{

}

char *my_strchr(const char *s, int c)
{

}

char *my_strrchr(const char *s, int c)
{

}

char *my_strstr(const char *haystack, const char *needle)
{

}

char *my_strcasestr(const char *haystack, const char *needle)
{

}

/* =========================================
   MEMORY MANIPULATION
   ========================================= */

void *my_memcpy(void *restrict dest, const void *restrict src, size_t n)
{
  unsigned char *d = dest;
  const unsigned char *s = src;

  for(size_t i = 0; i < n; i++) 
  {
    d[i] = s[i];
  }
  return d;

}

void *my_memmove(void *dest, const void *src, size_t n)
{
  char* d = dest;
  const char* s = src;

  if (d > s)
  {
    for (size_t i = n; i > 0; i--)
    {
     d[i-1] = s[i-1];
    }
  }
  else
  {
    for (size_t i = 0; i < n; i++)
    {
      d[i] = s[i];
    }
  }
  return d;
}

void *my_memset(void *s, int c, size_t n)
{
  char *p = s;
  for(size_t i = 0; i < n; i++)
  {
    p[i] = c;
  }
  return p;
}

int my_memcmp(const void *s1, const void *s2, size_t n)
{
  const unsigned char* a = s1;
  const unsigned char* b = s2;
  
  for(size_t i = 0; i < n; i++)
  { 
    if (a[i] != b[i])
    {
      return (a[i] - b[i]); 
    }
  }
  return 0;
}

void *my_memchr(const void *s, int c, size_t n)
{
  const unsigned char* p = s;
  
  for (size_t i = 0; i <n; i++)
  {
    if(p[i] == (unsigned char)c)
    {
      return (void *)(&p[i]);
    }
  }
  return NULL;
}

/* =========================================
   INPUT / OUTPUT
   ========================================= */

int my_getchar(void)
{

}

int my_putchar(int c)
{

}

int my_puts(const char *s)
{

}

char *my_fgets(char *restrict s, int size, void *stream)
{

}

/* =========================================
   MEMORY MANAGEMENT
   ========================================= */

void *my_malloc(size_t size)
{

}

void *my_calloc(size_t nmemb, size_t size)
{

}

void *my_realloc(void *ptr, size_t size)
{

}

void my_free(void *ptr)
{

}

#endif
