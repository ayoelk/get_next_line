*This project has been created as part of the 42 curriculum by ayelkadi*

## Description

get_next_line is a project of the 42 common core. The goal is to code a function that reads a file descriptor and returns one line at a time.

```c
char *get_next_line(int fd);
```

Each call returns the next line, including the `\n` at the end (except for the last line if the file does not end with a `\n`). When there is nothing left to read, or if an error occurs, the function returns `NULL`. It works with files, with the standard input, and with any value of `BUFFER_SIZE`.

The project teaches how to use `read()` with a fixed-size buffer, how to keep data between two calls with a static variable, and how to manage memory without leaks.

## Instructions

### Files

- `get_next_line.c` → the `get_next_line` function and its helpers
- `get_next_line_utils.c` → string helpers (`ft_strlen`, `ft_linelen`, `ft_strjoin`, `ft_strlcpy`, `ft_strlcat`)
- `get_next_line.h` → prototypes, includes and a default `BUFFER_SIZE` of 42

### Compiling

There is no Makefile for this project. Compile the files together with your own main, with the flags `-Wall -Wextra -Werror`. The buffer size can be chosen with `-D BUFFER_SIZE=n`:

```sh
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c -o gnl
```

If `-D BUFFER_SIZE` is not given, the value from the header (42) is used.

### Using the function

Include the header in your code:

```c
#include "get_next_line.h"
```

Then call `get_next_line` in a loop until it returns `NULL`. Each line is allocated with `malloc`, so it must be freed after use:

```c
line = get_next_line(fd);
while (line)
{
	printf("%s", line);
	free(line);
	line = get_next_line(fd);
}
```

## Algorithm

The function uses a static variable called `stash`. It keeps the characters that were already read from the file but not returned yet. This is needed because `read()` does not stop at the end of a line: one buffer can contain the end of a line and the beginning of the next one. The extra part must be kept somewhere until the next call.

Each call to `get_next_line` works in three steps:

1. **Reading (`ft_read`)**: while the stash does not contain a `\n`, it reads `BUFFER_SIZE` bytes into a buffer and adds them at the end of the stash with `ft_strjoin`. The old stash is freed each time. The loop stops when a `\n` is found, when `read` returns 0 (end of file), or when it returns -1 (error: the stash is freed and the function returns `NULL`).
2. **Extracting the line (`ft_substr`)**: it copies the stash from the beginning up to the first `\n` included (or up to the end if there is no `\n`). This new string is the line that is returned.
3. **Keeping the rest (`ft_rest`)**: it creates a new stash with only what comes after the `\n`, and frees the old one. If nothing is left, the stash becomes `NULL`.

If the stash is empty after reading, it means the whole file has been returned: the stash is freed, set to `NULL`, and the function returns `NULL`.

This approach was chosen because:

- **The function only reads what it needs**: it stops as soon as a full line is in the stash. It never loads the whole file in memory, so it also works with the standard input.
- **It does not depend on `BUFFER_SIZE`**: with `BUFFER_SIZE=1` it reads one byte at a time, and with a very big buffer several lines can already be in the stash, so the next calls return them without calling `read` again.
- **Memory is easy to follow**: each helper frees what it replaces, and every error frees the stash. The user only has to free the returned line.

### Limits

- With a very small `BUFFER_SIZE` and very long lines, the whole stash is copied again at each read, so it gets slow on lines of tens of thousands of characters.
- Only one file descriptor is handled at a time, because there is only one static stash.

## Resources

### Documentation

- The man pages from the terminal (`man 2 read`, `man 2 open`), to understand how `read()` behaves and what it returns
- The man pages for `malloc` and `free`
- Valgrind (`valgrind --leak-check=full`), to check that there are no memory leaks

### Use of AI

AI (Claude) was used to test my code (compiling with different `BUFFER_SIZE` values) and to format this README. The code and the explanations were written by me.