
#define _GNU_SOURCE
#include "lib.h"
#include <stddef.h>
#include <stdio.h>
#include <string.h>

/* ---------- helpers ---------- */

/*only check the sign -/+/0 for testing memcmp */
static int sgn(int x) { return (x > 0) - (x < 0); }

/* A way to convert pointer references to indexes */
static ptrdiff_t off(const void *p, const void *base)
{
  return p ? (ptrdiff_t)((const char *)p - (const char *)base) : -1;
}

/* Render first n bytes of a buffer: printable as-is, everything else as '.' */
static void render(char *dst, const char *buf, size_t n)
{
  size_t size = my_strlen(buf);
  for (size_t i = 0; i < n; i++) {
    if (i < size) {
      dst[i] = (buf[i] >= 32 && buf[i] < 127) ? buf[i] : '.'; 
    }
    else {
      dst[i] = '.';
    }
  }
  dst[n] = '\0';
}

/* ---------- comparison macros ---------- */

/* Value-returning (strlen etc). fmt is the printf format for the result. */
#define CMP(label, fmt, mine, ref, ...) \
  printf("%-26s mine: " fmt "  libc: " fmt "\n", label, mine(__VA_ARGS__), ref(__VA_ARGS__))

/* memcmp/strcmp style: compares only the sign. */
#define CMP_SGN(label, mine, ref, ...) do { \
  int m_ = sgn(mine(__VA_ARGS__)), r_ = sgn(ref(__VA_ARGS__)); \
  printf("%-26s mine: %2d  libc: %2d  %s\n", label, m_, r_, m_ == r_ ? "" : "<-- DIFF"); \
} while (0)

/* Pointer-returning on a read-only buffer (memchr, strrchr...): prints offset into buf, -1 = NULL.
   args after buf are passed as mine(buf, ...). */
#define CMP_PTR(label, buf, mine, ref, ...) do { \
  ptrdiff_t m_ = off(mine(buf, __VA_ARGS__), buf), r_ = off(ref(buf, __VA_ARGS__), buf); \
  printf("%-26s mine: %3td  libc: %3td  %s\n", label, m_, r_, m_ == r_ ? "" : "<-- DIFF"); \
} while (0)

/* Buffer-writing functions. (memcpy, strcpy, memset...).
   The macro declares `buf` for you (one for mine, one for libc).
   Write `buf` in your args wherever the function needs it, as many times as needed:
     CMP_BUF("strcat",  my_strcat,  strcat,  "hello", buf, "world");
     CMP_BUF("memmove", my_memmove, memmove, "hello", buf + 2, buf, 5);
   Prints the return index, first 20 bytes ('.' = unprintable), and DIFF on mismatch. */
#define CMP_BUF(label, mine, ref, init, ...) do { \
  char bm_[64], br_[64], sm_[21], sr_[21]; /* saved copies of each result + printable text */ \
  ptrdiff_t rm_, rr_; /* return offsets, kept outside the { } blocks */ \
  { char buf[64] = init; rm_ = off(mine(__VA_ARGS__), buf); memcpy(bm_, buf, sizeof buf); } /* mine's buffer */ \
  { char buf[64] = init; rr_ = off(ref(__VA_ARGS__),  buf); memcpy(br_, buf, sizeof buf); } /* libc's buffer */ \
  render(sm_, bm_, 20); render(sr_, br_, 20); \
  int same_ = (rm_ == rr_) && memcmp(bm_, br_, sizeof bm_) == 0; \
  printf("%-26s mine: ret=%-3td [%s]  libc: ret=%-3td [%s]  %s\n", \
         label, rm_, sm_, rr_, sr_, same_ ? "" : "<-- DIFF"); \
} while (0)

// Calls both functions, renders up to 20 chars of each result (NULL -> ""),
//and prints whether both the returned pointers and rendered text match.
#define CMP_STR(label, mine, ref, ...) do { \
  const char *m_ = mine(__VA_ARGS__); \
  const char *r_ = ref(__VA_ARGS__); \
  char bm_[21]; \
  char br_[21]; \
  const char * mStr = m_ ? m_ : ""; \
  const char * rStr = r_ ? r_ : ""; \
  render(bm_, mStr, 20); \
  render(br_, rStr, 20); \
  int same_ = (m_ == r_) && memcmp(bm_, br_, sizeof bm_) == 0; \
  printf("%-26s mine: [%s] libc: [%s] %s\n", label, bm_, br_, same_? "" : "<-- DIFF"); \
} while (0)



/* ---------- tests ---------- */

static void test_strlen(void)
{
  puts("--- strlen ---");
  CMP("empty",            "%zu", my_strlen, strlen, "");
  CMP("single char",      "%zu", my_strlen, strlen, "a");
  CMP("normal",           "%zu", my_strlen, strlen, "hello");
  CMP("with spaces",      "%zu", my_strlen, strlen, "hello world");
  CMP("punctuation",      "%zu", my_strlen, strlen, "!@#$%^&*()");
  CMP("embedded null",    "%zu", my_strlen, strlen, "hello\0world");
  CMP("multiple nulls",   "%zu", my_strlen, strlen, "abc\0def\0ghi");
}

static void test_memcmp(void)
{
  puts("--- memcmp ---");
  CMP_SGN("equal",              my_memcmp, memcmp, "hello", "hello", 6);
  CMP_SGN("first differs",      my_memcmp, memcmp, "aello", "hello", 5);
  CMP_SGN("last differs",       my_memcmp, memcmp, "hellp", "hello", 5);
  CMP_SGN("middle differs",     my_memcmp, memcmp, "hezlo", "hello", 5);
  CMP_SGN("n = 0",              my_memcmp, memcmp, "abc", "xyz", 0);
  CMP_SGN("diff after n",       my_memcmp, memcmp, "hello", "helxo", 3);
  CMP_SGN("embedded null",      my_memcmp, memcmp, "ab\0cd", "ab\0ce", 5);
  CMP_SGN("high byte",          my_memcmp, memcmp, "\xff", "\x01", 1);
  CMP_SGN("high byte reverse",  my_memcmp, memcmp, "\x01", "\xff", 1);
  CMP_SGN("multi diff",         my_memcmp, memcmp, "helzz", "hxlaa", 5);
  CMP_SGN("multi diff reverse", my_memcmp, memcmp, "hxlaa", "helzz", 5);
}

static void test_memchr(void)
{
  puts("--- memchr ---");
  CMP_PTR("found middle",       "hello", my_memchr, memchr, 'l', 5);
  CMP_PTR("found first byte",   "hello", my_memchr, memchr, 'h', 5);
  CMP_PTR("found last byte",    "hello", my_memchr, memchr, 'o', 5);
  CMP_PTR("not found",          "hello", my_memchr, memchr, 'z', 5);
  CMP_PTR("find the \\0",       "hello", my_memchr, memchr, '\0', 6);
  CMP_PTR("\\0 outside n",      "hello", my_memchr, memchr, '\0', 5);
  CMP_PTR("past embedded null", "ab\0cd", my_memchr, memchr, 'd', 5);
  CMP_PTR("match after n",      "hello", my_memchr, memchr, 'o', 3);
  CMP_PTR("n = 0",              "hello", my_memchr, memchr, 'h', 0);
  CMP_PTR("high byte",          "a\xff" "b", my_memchr, memchr, '\xff', 3);
  CMP_PTR("int > 255 as c",     "hello", my_memchr, memchr, 'l' + 256, 5);
}

static void test_strrchr_and_strchr(void)
{
  puts("--- strchr ---");
  CMP_PTR("first of repeats",   "hello", my_strchr, strchr, 'l');
  CMP_PTR("single match",       "hello", my_strchr, strchr, 'o');
  CMP_PTR("not found",          "hello", my_strchr, strchr, 'q');
  CMP_PTR("find the \\0",       "hello", my_strchr, strchr, '\0');
  CMP_PTR("empty string",       "",      my_strchr, strchr, 'a');
  CMP_PTR("alphabet 'g'",       "abcdefghijklmnopqgrstuvwxyz", my_strchr, strchr, 'g');

  puts("--- strrchr ---");
  CMP_PTR("last of repeats",    "hello", my_strrchr, strrchr, 'l');
  CMP_PTR("single match",       "hello", my_strrchr, strrchr, 'h');
  CMP_PTR("not found",          "hello", my_strrchr, strrchr, 'z');
  CMP_PTR("find the \\0",       "hello", my_strrchr, strrchr, '\0');
  CMP_PTR("empty string",       "",      my_strrchr, strrchr, 'a');
  CMP_PTR("alphabet 'r'",       "abcdefghijklmnopqrstuvwrxyz", my_strrchr, strrchr, 'r');

}

static void test_memcpy(void)
{
  puts("--- memcpy ---");
  CMP_BUF("non-overlapping",    my_memcpy, memcpy, "",      buf, "hello, world!", 14);
  CMP_BUF("n = 0",              my_memcpy, memcpy, "abc",   buf, "xyz", 0);
  CMP_BUF("1 byte",             my_memcpy, memcpy, "abc",   buf, "xyz", 1);
  CMP_BUF("overlap (UB!)",      my_memcpy, memcpy, "hello", buf + 2, buf, 6);
}

static void test_memmove(void)
{
  puts("--- memmove ---");
  CMP_BUF("same ptr",           my_memmove, memmove, "hello", buf, buf, 5);
  CMP_BUF("overlap dst > src",  my_memmove, memmove, "hello", buf + 2, buf, 5);
  CMP_BUF("overlap dst < src",  my_memmove, memmove, "hello", buf, buf + 2, 3);
  CMP_BUF("non-overlapping",    my_memmove, memmove, "hello", buf + 10, buf, 5);
  CMP_BUF("n = 0",              my_memmove, memmove, "hello", buf + 1, buf, 0);
}

static void test_memset(void)
{
  puts("--- memset ---");
  CMP_BUF("10 x 'c'",           my_memset, memset, "",      buf, 'c', 10);
  CMP_BUF("n = 0",              my_memset, memset, "hello", buf, 'x', (0));
  CMP_BUF("zero fill",          my_memset, memset, "hello", buf, 0, 5);
  CMP_BUF("int > 255 as c",     my_memset, memset, "hello", buf, 'a' + 256, 5);
}

static void test_strcpy_family(void)
{
  puts("--- strcpy / stpcpy ---");
  CMP_BUF("strcpy",             my_strcpy, strcpy, "xxxxxxxx", buf, "hi");
  CMP_BUF("strcpy empty src",   my_strcpy, strcpy, "xxxxxxxx", buf, "");
  CMP_BUF("stpcpy",             my_stpcpy, stpcpy, "xxxxxxxx", buf, "hello");
  CMP_BUF("stpcpy chained",     my_stpcpy, stpcpy, "",         my_stpcpy(buf, "ab"), "cd");

  puts("--- strncpy / stpncpy ---");
  CMP_BUF("strncpy pads",       my_strncpy, strncpy, "xxxxxxxx", buf, "hi", 6);
  CMP_BUF("strncpy truncates",  my_strncpy, strncpy, "xxxxxxxx", buf, "hello", (3));
  CMP_BUF("strncpy n = 0",      my_strncpy, strncpy, "xxxxxxxx", buf, "hello", (0));
  CMP_BUF("stpncpy pads",       my_stpncpy, stpncpy, "xxxxxxxx", buf, "hi", 6);
  CMP_BUF("stpncpy truncates",  my_stpncpy, stpncpy, "xxxxxxxx", buf, "hello", (3));
  CMP_BUF("stpncpy exact fit",  my_stpncpy, stpncpy, "xxxxxxxx", buf, "hello", 5);

  puts("--- strcat ---");
  CMP_BUF("strcat",             my_strcat, strcat, "hello", buf, "world");
  CMP_BUF("strcat empty src",   my_strcat, strcat, "hello", buf, "");
  CMP_BUF("strcat empty dst",   my_strcat, strcat, "",      buf, "world");
}

static void test_strcmp(void)
{
  puts("--- strcmp ---");
  CMP_SGN("equal",              my_strcmp, strcmp, "hello", "hello");
  CMP_SGN("a is prefix of b",   my_strcmp, strcmp, "hello", "hello!");
  CMP_SGN("b is prefix of a",   my_strcmp, strcmp, "hello!", "hello");
  CMP_SGN("both empty",         my_strcmp, strcmp, "", "");
  CMP_SGN("embedded null",      my_strcmp, strcmp, "ab\0cd", "ab\0ce");
  CMP_SGN("high vs low byte",   my_strcmp, strcmp, "\xff", "\x01");
}

static void test_strncmp(void)
{
  puts("--- strncmp ---");
  CMP_SGN("n = 0",              my_strncmp, strncmp, "abc", "xyz", 0);
  CMP_SGN("diff at n (ignored)", my_strncmp, strncmp, "hello", "hella", 4);
  CMP_SGN("n huge, equal",      my_strncmp, strncmp, "abc", "abc", 100);
  CMP_SGN("n huge, prefix",     my_strncmp, strncmp, "abc", "abcd", 100);
  CMP_SGN("embedded null",      my_strncmp, strncmp, "ab\0cd", "ab\0ce", 5);
  CMP_SGN("high vs low byte",   my_strncmp, strncmp, "\xff", "\x01", 1);
}

static void test_strstr(void)
{
  puts("--- strstr ---");
  CMP_STR("found at start",      my_strstr, strstr, "hello", "hel");
  CMP_STR("found at end",        my_strstr, strstr, "hello", "llo");
  CMP_STR("empty needle",        my_strstr, strstr, "hello", "");
  CMP_STR("partial then real",   my_strstr, strstr, "aaab", "aab");
  CMP_STR("not found",           my_strstr, strstr, "hello", "xyz");
  CMP_STR("found middle",        my_strstr, strstr, "hello world", "lo w");
}

static void test_strcasestr(void)
{
  puts("--- strcasestr ---");
  CMP_STR("mixed case",          my_strcasestr, strcasestr, "helloWorld", "wor");
  CMP_STR("needle upper",        my_strcasestr, strcasestr, "hello world", "WORLD");
  CMP_STR("empty needle",        my_strcasestr, strcasestr, "hello", "");
  CMP_STR("partial then real",   my_strcasestr, strcasestr, "wowor", "WOR");
  CMP_STR("not found",           my_strcasestr, strcasestr, "hello", "xyz");
  CMP_STR("needle longer",       my_strcasestr, strcasestr, "hi", "HIGHER");
  CMP_STR("high bit char",       my_strcasestr, strcasestr, "caf\x80", "CAF\x80");
  CMP_STR("high bit needle",     my_strcasestr, strcasestr, "abc\xff", "FF");
  CMP_STR("utf8-ish bytes",      my_strcasestr, strcasestr, "na\xc3\xafve", "\xc3\x9f");

}

int main(void)
{
  
  test_strlen();
  test_memcmp();
  test_memchr();
  test_strrchr_and_strchr();
  test_memcpy();
  test_memmove();
  test_memset();
  test_strcpy_family();
  test_strcmp();
  test_strncmp(); 
  test_strstr();
  test_strcasestr();
 
  return 0;
}


