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
