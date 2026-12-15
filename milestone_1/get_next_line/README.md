*This project has been created as part of the 42 curriculum by jvan-ges.*

# Get Next Line

## Description

Get Next Line is a 42 school project whose goal is to implement a C function
that returns the next line read from a file descriptor:

```c
char *get_next_line(int fd);
```

Each call to `get_next_line()` returns one full line (including the trailing
`\n`, except when the end of file is reached without one). When there is
nothing left to read, or when an error occurs, the function returns `NULL`.

The project introduces a key C concept: **static variables**, which retain
their value between function calls. This is required because `read()` consumes
data in fixed-size chunks (`BUFFER_SIZE` bytes) that rarely line up with line
boundaries — the bytes read "too far" must be kept somewhere for the next call.

The bonus version manages **multiple file descriptors at once** using a single
static variable (an array of stashes indexed by fd), so calls can alternate
between several open files without losing track of each reading state.

## Instructions

The project is not a standalone program; it is a function to be compiled with
your own code. Compile the mandatory part with:

```sh
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c your_main.c
```

- `BUFFER_SIZE` can be set to any positive value (1, 42, 9999, 10000000, …).
  If the `-D BUFFER_SIZE` flag is omitted, a default value of 42 is used.
- To compile the **bonus** version instead, use the `_bonus` files:
  `get_next_line_bonus.c` and `get_next_line_utils_bonus.c`
  with `get_next_line_bonus.h`.

Example of usage:

```c
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include "get_next_line.h"

int	main(void)
{
	int		fd;
	char	*line;

	fd = open("file.txt", O_RDONLY);
	while ((line = get_next_line(fd)) != NULL)
	{
		printf("%s", line);
		free(line);
	}
	close(fd);
	return (0);
}
```

**Important:** the caller is responsible for `free()`-ing every returned line.

A test program is provided in `tests/` (not part of the submission):

```sh
cc -Wall -Wextra -Werror -D BUFFER_SIZE=1 get_next_line.c get_next_line_utils.c tests/main_test.c -o test
./test tests/fixtures/normal.txt
```

## Algorithm

### How it works

The implementation revolve around three steps, performed at every call:

1. **`read_to_stash()`** — Accumulate data in the `stash` (a static string)
   by calling `read()` in a loop with chunks of `BUFFER_SIZE` bytes, until the
   stash contains a `\n` (a full line is now available) or `read()` reaches
   the end of the file (returns 0) or fails (returns -1). Only what is needed
   is read — reading stops as soon as a complete line is available.
2. **`extract_line()`** — Copy the first line of the stash (up to and
   including its `\n`, if any) into a freshly allocated string, which is
   returned to the caller.
3. **`update_stash()`** — Remove that line from the stash and keep only the
   leftover (the bytes read "too far"), which will serve as the starting point
   of the next call. If nothing remains, the stash is freed and reset to
   `NULL`.

### Justification of the design choices

- **A static `char *` stash (rather than a fixed-size buffer):** a line can be
  arbitrarily long (longer than `BUFFER_SIZE`), so a dynamic string that grows
  by concatenation handles any line length with any buffer size.
- **Reading only until a newline is found:** the subject asks to read as
  little as possible per call; the loop condition `bytes_read > 0 &&
  !ft_strchr(stash, '\n')` guarantees that.
- **The stash persists across calls via `static`:** without it, the bytes
  after the newline would be lost, and the next call would return the wrong
  content.
- **All allocations are freed:** `ft_strjoin()` frees the old stash on every
  concatenation, `update_stash()` frees the consumed part, and the error paths
  (`read()` returning -1, `malloc()` failing) free everything before returning
  `NULL`. Verified leak-free with Valgrind.
- **Bonus — one static variable, multiple fds:** the single static variable is
  an array `static char *stash[MAX_FD]` indexed by the file descriptor. Each
  fd gets its own independent stash, so interleaved calls on fds 3, 4, 5… each
  keep their own reading state.

## Resources

- `man 2 read` — the only system call used in this project; understanding its
  three return cases (bytes read, 0 at EOF, -1 on error) is the foundation of
  the algorithm.
- *The C Programming Language* (Kernighan & Ritchie) — sections on storage
  classes (`static`) and pointers.
- 42 documentation and peer discussions about static variables and memory
  management (no libft functions allowed, all helpers were rewritten).

### Use of AI

AI was used to help write this README and to reformat my functions so they
comply with the 42 Norm. The implementation of the functions themselves was
written by me.
