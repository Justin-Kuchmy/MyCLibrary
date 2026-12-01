//#include <stdio.h>
#include "lib.h"
#include <stdio.h>
#include <string.h>

int main(void)
{
  //Strlen Tests
  printf("--------------- Strlen --------------\n");
  printf("Empty string:       %zu - %zu\n", my_strlen(""), strlen(""));
  printf("Single character:   %zu - %zu\n", my_strlen("a"), strlen("a"));
  printf("Normal string:      %zu - %zu\n", my_strlen("hello"), strlen("hello"));
  printf("Longer string:      %zu - %zu\n", my_strlen("Hello World!"), strlen("Hello World!"));
  printf("With spaces:        %zu - %zu\n", my_strlen("hello world"), strlen("hello world"));
  printf("With numbers:       %zu - %zu\n", my_strlen("123456789"), strlen("123456789"));
  printf("With punctuation:   %zu - %zu\n", my_strlen("!@#$%^&*()"), strlen("!@#$%^&*()"));
  printf("With tabs:          %zu - %zu\n", my_strlen("hello\tworld"), strlen("hello\tworld"));
  printf("With newline:       %zu - %zu\n", my_strlen("hello\nworld"), strlen("hello\nworld"));
  printf("Embedded null:      %zu - %zu\n", my_strlen("hello\0world"), strlen("hello\0world"));
  printf("Multiple nulls:     %zu - %zu\n", my_strlen("abc\0def\0ghi"), strlen("abc\0def\0ghi"));
  return 0;
}
