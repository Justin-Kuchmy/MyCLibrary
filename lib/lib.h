#ifndef LIB_H
#define LIB_H
#include <stddef.h>
#include <stdio.h>
#include <sys/param.h>
#include <ctype.h>

/* =========================================
   MEMORY MANIPULATION
   ========================================= */

void *my_memcpy(void *restrict dest, const void *restrict src, size_t n)
{
  unsigned char *d = dest;
  const unsigned char *s = src;
  if (dest > src)
  {
    for(size_t i = n; i > 0; i--)
    {
      d[i-1] = s[i-1];
    }
  }
  else
  {
    for(size_t i = 0; i < n; i++)
    {
      d[i] = s[i];
    }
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
   STRING MANIPULATION
   ========================================= */
//returns length of the string
size_t my_strlen(const char *s)
{
    const char *p = s;
    size_t size = 0;

    while (*p++)
        size++;

    return size;
}
//copies src into dst buffer, returns dst.
char *my_strcpy(char *restrict dst, const char *restrict src)
{
  int len = my_strlen(src);
  my_memcpy(dst, src, len);
  dst[len] = '\0';
  return dst;
}
//copies src into dst, returns null character at the end of dst
char *my_stpcpy(char *restrict dst, const char *restrict src)
{
  char *p;
  int len = my_strlen(src);
  p = my_memcpy(dst, src, len);
  p[len] = '\0';
  return &p[len];
}
//catenates src after dst overwriting the null character.
char *my_strcat(char *restrict dst, const char *restrict src)
{
  int big = my_strlen(dst);
  int small = my_strlen(src);
  for(int i = 0; i < small; i++)
  {
    dst[big+i] = src[i];
  }
  dst[big+small] = '\0';
  return dst;
}

//These functions copy non-null bytes from src into dst. 
char *my_strncpy(char *restrict dst, const char *restrict src, size_t dsize)
{
  char * d = dst;
  const char * s = src;
  size_t srcLen = my_strlen(src);
  size_t count = (srcLen < dsize) ? srcLen: dsize;
  for(size_t i = 0; i < count; i++)
  {
    *d++ = *s++; 
  }
  if(count == srcLen) 
  {
    for(size_t i = 0; i < dsize-count; i++)
    {
      *d++ = '\0';
    }
  }

  return dst;
}

//These functions copy non-null bytes from src into dst. 
char *my_stpncpy(char *restrict dst, const char *restrict src, size_t dsize)
{
  char *p = dst;
  const char * s = src;
  size_t srcLen = my_strlen(src);
  size_t count = (srcLen < dsize) ? srcLen: dsize;
  
  for(size_t i = 0; i < count; i++)
  {
    *p++ = *s++; 
  }
  if(count == srcLen) 
  {
    for(size_t i = 0; i < dsize-count; i++)
    {
      *p++ = '\0';
    }
  }

  return &dst[count];
}

//The strcmp() function compares the two strings s1 and s2. 
int my_strcmp(const char *s1, const char *s2)
{

  const unsigned char *a = (const unsigned char *)s1;
  const unsigned char *b = (const unsigned char *)s2;
  do
  {
    if (*a != *b)
    {
      return (*a - *b);
    }
  } while(*a++ != '\0' && *b++ != '\0');
  return 0;
}
//The strncmp() function is similar, except it compares only the first (at most) n bytes of s1 and s2.
int my_strncmp(const char *s1, const char *s2, size_t n)
{
  const unsigned char *a = (const unsigned char *)s1;
  const unsigned char *b = (const unsigned char *)s2;
  
  for(size_t i = 0; i < n; i++)
  { 
    if(*(a+i) == '\0' && *(b+i) == '\0') 
    {
      return 0;
    }
    if (*(a+i) != *(b+i))
    {
      return (*(a+i) - *(b+i)); 
    }
    
  }
  return 0;
}

//The strchr() function returns a pointer to the first occurrence of the character c in the string s.
char *my_strchr(const char *s, int c) 
{
  const char *p = s;
  while(*p != (char)c) 
  {
    if (*p == '\0') return 0;
    p++;  
  
  }
  return (char *)p;
}
//The strrchr() function returns a pointer to the last occurrence of the character c in the string s.
char *my_strrchr(const char *s, int c)
{
  const char *p = s;
  const char *u = 0;
  do
  {    
    if(*p == c) u = p;
  } while (*p++ != '\0');
  return (char *)u;
}

//The  strstr()  function finds the first occurrence of the substring needle in the string haystack.  
//The termi‐nating null bytes ('\0') are not compared.
char *my_strstr(const char *haystack, const char *needle)
{
  if (!haystack || !needle) {
        return NULL;
    }
  if (*needle == '\0') {
      return  (char *)haystack;
  }
  const char * h = haystack;
  const char * n = needle;
  const char * cPoint = h;
  while(*h != '\0')
  {
    for(;*n != '\0';)
    {
      if(*h == *n)
      {
        h++;
        n++;
        if (*n == '\0') return (char *)h-my_strlen(needle);
      }
      else
      {   
        n = needle;
        h = ++cPoint;
        if (*h == '\0') break;
      }
    }
  }
  return NULL;

}
//The strcasestr() function is like strstr(), but ignores the case of both arguments.
char *my_strcasestr(const char *haystack, const char *needle)
{
  if (!haystack || !needle) {
        return NULL;
    }
  if (*needle == '\0') {
      return  (char *)haystack;
  }
  const char * h = haystack;
  const char * n = needle;
  const char * cPoint = h;
  while(*h != '\0')
  {
      for(;*n != '\0';)
      {
        if(tolower((unsigned char)*h) == tolower((unsigned char)*n))
        {
          h++;
          n++;
          if (*n == '\0') return (char *)h-my_strlen(needle);
        }
        else
        {
          n = needle;
          h = ++cPoint;
          if (*h == '\0') break;
        }
      }
  }
  return NULL;
}

/* =========================================
   INPUT / OUTPUT
   ========================================= */

int my_getchar(void)
{
  return 0;
}

int my_putchar(int c)
{
  return 0;
}

int my_puts(const char *s)
{
  return 0;
}

char *my_fgets(char *restrict s, int size, void *stream)
{
  return "";
}

/* =========================================
   MEMORY MANAGEMENT
   ========================================= */

void *my_malloc(size_t size)
{
  return NULL;
}

void *my_calloc(size_t nmemb, size_t size)
{
  return NULL;
}

void *my_realloc(void *ptr, size_t size)
{
  return NULL;
}

void my_free(void *ptr)
{
  return;
}

#endif
