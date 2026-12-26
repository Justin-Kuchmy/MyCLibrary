# mini-libc

A small C project reimplementing common C standard library functions from scratch. **This is a learning exercise, not a production library.** The goal is to understand how these functions work, not to match libc's speed or robustness.

## Goals

- Understand how these functions behave at the byte level, including return values and edge cases
- Practice pointers, `const`, and `restrict` correctness
- Compare behavior against the real libc implementations

## Non-goals

- Performance. The code favors clarity over speed, so there are no SIMD tricks, word-at-a-time copying, or other optimizations that real libc implementations use.
- Production use. For real projects, use your system's libc.
- Full coverage of the standard library.

## Test output

Each line compares my implementation against glibc on the same input. A mismatch is flagged with `<-- DIFF`, so a clean run has none.

```
./test | grep DIFF    # no output = every case matches
```

<details>
<summary>Full output</summary>

```
--- strlen ---
empty                      mine: 0  libc: 0
single char                mine: 1  libc: 1
normal                     mine: 5  libc: 5
with spaces                mine: 11  libc: 11
punctuation                mine: 10  libc: 10
embedded null              mine: 5  libc: 5
multiple nulls             mine: 3  libc: 3
--- memcmp ---
equal                      mine:  0  libc:  0  
first differs              mine: -1  libc: -1  
last differs               mine:  1  libc:  1  
middle differs             mine:  1  libc:  1  
n = 0                      mine:  0  libc:  0  
diff after n               mine:  0  libc:  0  
embedded null              mine: -1  libc: -1  
high byte                  mine:  1  libc:  1  
high byte reverse          mine: -1  libc: -1  
multi diff                 mine: -1  libc: -1  
multi diff reverse         mine:  1  libc:  1  
--- memchr ---
found middle               mine:   2  libc:   2  
found first byte           mine:   0  libc:   0  
found last byte            mine:   4  libc:   4  
not found                  mine:  -1  libc:  -1  
find the \0                mine:   5  libc:   5  
\0 outside n               mine:  -1  libc:  -1  
past embedded null         mine:   4  libc:   4  
match after n              mine:  -1  libc:  -1  
n = 0                      mine:  -1  libc:  -1  
high byte                  mine:   1  libc:   1  
int > 255 as c             mine:   2  libc:   2  
--- strchr ---
first of repeats           mine:   2  libc:   2  
single match               mine:   4  libc:   4  
not found                  mine:  -1  libc:  -1  
find the \0                mine:   5  libc:   5  
empty string               mine:  -1  libc:  -1  
alphabet 'g'               mine:   6  libc:   6  
--- strrchr ---
last of repeats            mine:   3  libc:   3  
single match               mine:   0  libc:   0  
not found                  mine:  -1  libc:  -1  
find the \0                mine:   5  libc:   5  
empty string               mine:  -1  libc:  -1  
alphabet 'r'               mine:  23  libc:  23  
--- memcpy ---
non-overlapping            mine: ret=0   [hello, world!.......]  libc: ret=0   [hello, world!.......]  
n = 0                      mine: ret=0   [abc.................]  libc: ret=0   [abc.................]  
1 byte                     mine: ret=0   [xbc.................]  libc: ret=0   [xbc.................]  
overlap (UB!)              mine: ret=2   [hehello.............]  libc: ret=2   [hehello.............]  
--- memmove ---
same ptr                   mine: ret=0   [hello...............]  libc: ret=0   [hello...............]  
overlap dst > src          mine: ret=2   [hehello.............]  libc: ret=2   [hehello.............]  
overlap dst < src          mine: ret=0   [llolo...............]  libc: ret=0   [llolo...............]  
non-overlapping            mine: ret=10  [hello...............]  libc: ret=10  [hello...............]  
n = 0                      mine: ret=1   [hello...............]  libc: ret=1   [hello...............]  
--- memset ---
10 x 'c'                   mine: ret=0   [cccccccccc..........]  libc: ret=0   [cccccccccc..........]  
n = 0                      mine: ret=0   [hello...............]  libc: ret=0   [hello...............]  
zero fill                  mine: ret=0   [....................]  libc: ret=0   [....................]  
int > 255 as c             mine: ret=0   [aaaaa...............]  libc: ret=0   [aaaaa...............]  
--- strcpy / stpcpy ---
strcpy                     mine: ret=0   [hi..................]  libc: ret=0   [hi..................]  
strcpy empty src           mine: ret=0   [....................]  libc: ret=0   [....................]  
stpcpy                     mine: ret=5   [hello...............]  libc: ret=5   [hello...............]  
stpcpy chained             mine: ret=4   [abcd................]  libc: ret=4   [abcd................]  
--- strncpy / stpncpy ---
strncpy pads               mine: ret=0   [hi..................]  libc: ret=0   [hi..................]  
strncpy truncates          mine: ret=0   [helxxxxx............]  libc: ret=0   [helxxxxx............]  
strncpy n = 0              mine: ret=0   [xxxxxxxx............]  libc: ret=0   [xxxxxxxx............]  
stpncpy pads               mine: ret=2   [hi..................]  libc: ret=2   [hi..................]  
stpncpy truncates          mine: ret=3   [helxxxxx............]  libc: ret=3   [helxxxxx............]  
stpncpy exact fit          mine: ret=5   [helloxxx............]  libc: ret=5   [helloxxx............]  
--- strcat ---
strcat                     mine: ret=0   [helloworld..........]  libc: ret=0   [helloworld..........]  
strcat empty src           mine: ret=0   [hello...............]  libc: ret=0   [hello...............]  
strcat empty dst           mine: ret=0   [world...............]  libc: ret=0   [world...............]  
--- strcmp ---
equal                      mine:  0  libc:  0  
a is prefix of b           mine: -1  libc: -1  
b is prefix of a           mine:  1  libc:  1  
both empty                 mine:  0  libc:  0  
embedded null              mine:  0  libc:  0  
high vs low byte           mine:  1  libc:  1  
--- strncmp ---
n = 0                      mine:  0  libc:  0  
diff at n (ignored)        mine:  0  libc:  0  
n huge, equal              mine:  0  libc:  0  
n huge, prefix             mine: -1  libc: -1  
embedded null              mine:  0  libc:  0  
high vs low byte           mine:  1  libc:  1  
--- strstr ---
found at start             mine: [hello...............] libc: [hello...............] 
found at end               mine: [llo.................] libc: [llo.................] 
empty needle               mine: [hello...............] libc: [hello...............] 
partial then real          mine: [aab.................] libc: [aab.................] 
not found                  mine: [....................] libc: [....................] 
found middle               mine: [lo world............] libc: [lo world............] 
--- strcasestr ---
mixed case                 mine: [World...............] libc: [World...............] 
needle upper               mine: [world...............] libc: [world...............] 
empty needle               mine: [hello...............] libc: [hello...............] 
partial then real          mine: [wor.................] libc: [wor.................] 
not found                  mine: [....................] libc: [....................] 
needle longer              mine: [....................] libc: [....................] 
high bit char              mine: [caf.................] libc: [caf.................] 
high bit needle            mine: [....................] libc: [....................] 
utf8-ish bytes             mine: [....................] libc: [....................] 
```

</details>

Notes:
- `memcmp`/`strcmp`/`strncmp` compare only the sign of the result, since libc may return any positive or negative number.
- `ret=` is the returned pointer shown as an offset into the buffer. `-1` means `NULL`.
- The `memcpy` overlap case is undefined behavior, so a match there is not meaningful.