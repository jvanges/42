# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Project context

42 school project "Get Next Line" (subject version 14.3): implement
`char *get_next_line(int fd)` returning one line per call, `\n` included
(`NULL` at EOF or on error). Allowed external functions: `read`, `malloc`,
`free` only. libft, `lseek()` and global variables are forbidden — all
helpers are reimplemented locally in `*_utils*.c`.

There is **no Makefile** (none required by the subject); compilation is done
directly with `cc`.

## Commands

Compile the mandatory part (BUFFER_SIZE can be 1, 42, 9999, 10000000…; default 42 without -D):

```sh
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c your_main.c
```

Compile the bonus part (never link mandatory and bonus objects together —
they share symbol names by design):

```sh
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line_bonus.c get_next_line_utils_bonus.c your_main.c
```

Run the test programs (test files are not graded but are kept norm-clean):

```sh
# mandatory: read a file (or stdin with no argument) line by line with markers
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c tests/main_test.c -o test && ./test tests/fixtures/normal.txt

# bonus: alternate reads on two fds to verify per-fd state is preserved
cc -Wall -Wextra -Werror -D BUFFER_SIZE=3 get_next_line_bonus.c get_next_line_utils_bonus.c tests/main_test_bonus.c -o testb && ./testb tests/fixtures/normal.txt tests/fixtures/ten_lines.txt
```

Useful validation loops used on this project:

```sh
# byte-identical output vs original file across buffer sizes
for BS in 1 7 42 9999 10000000; do ...; done   # see git history / README for the harness

# leak check (valgrind)
valgrind -q --leak-check=full --errors-for-leak-kinds=all ./test tests/fixtures/normal.txt

# norminette (40-school style checker; may need: pip install norminette in a venv)
norminette get_next_line*.c get_next_line*.h
```

## Architecture

Single-function library, deliberately small. Both parts (mandatory and bonus)
share the same three-step pipeline, executed on every call:

1. `read_to_stash()` — loops `read(fd, buf, BUFFER_SIZE)` and accumulates in a
   static `stash` string **until a `\n` appears in the stash or read() reaches
   EOF/error**. This loop condition (`bytes_read > 0 && !ft_strchr(stash, '\n')`)
   is what guarantees "read as little as possible per call" as required by the
   subject.
2. `extract_line()` — copies the first line (up to and including `\n` if
   present) into a new allocation returned to the caller.
3. `update_stash()` — strips the consumed line from the stash and keeps only
   the leftover; frees the stash entirely when nothing remains.

### Key invariants — do not break these when editing

- **The static `stash` persists between calls**: without it, bytes read past
  a newline would be lost. In the bonus the single static variable is an array
  `static char *stash[MAX_FD]` (4096 slots) indexed by fd — this is what
  satisfies both bonus constraints at once (one static, multiple fds). fd
  values `>= MAX_FD` or `< 0` return NULL immediately.
- **Memory ownership chain**: every returned line is heap-allocated and the
  *caller* must `free()` it. `ft_strjoin(s1, s2)` always frees `s1` (even on
  malloc failure) and treats `s1 == NULL` as an empty string — call sites rely
  on this to stay under the 25-line norm limit. `update_stash()` frees the old
  stash. Error paths (`read()` returning -1, malloc failures) free everything
  before returning NULL so valgrind stays clean.
- **Norm constraints** (checked by norminette, failure = grade 0): functions
  ≤ 25 lines, ≤ 5 functions per file, ≤ 80 columns, tabs for indentation,
  variable declarations grouped at the top of each function, mandatory 42
  file header. Avoid introducing `for` loops or multiple declarations per line.
- Returned lines keep their trailing `\n` except at EOF without one.

## Edge cases already tested (tests/fixtures/)

Empty file, file without trailing newline, file of only newlines, single line,
long line (5000 chars, larger than BUFFER_SIZE), many short lines, stdin, fd on
a directory (read() returns -1), invalid fd. Keep behavior byte-identical to
the original file when concatenating all returned lines.
