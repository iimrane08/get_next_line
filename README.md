*This project has been created as part of the 42 curriculum by aisabri.*

# get_next_line

## Description

**get_next_line** is a C function that returns one line at a time from a file descriptor.

```c
char *get_next_line(int fd);
```

- Each call returns the next line read from `fd`, **including the terminating `\n`**
  (except for the last line if the file does not end with a newline).
- It returns `NULL` when there is nothing left to read or when an error occurs.
- It works on regular files as well as on other file descriptors such as standard input.
- The size of the read buffer is set at compile time with `BUFFER_SIZE`.

The goal of the project is to learn about **static variables**, **file descriptors**,
`read()`, and careful **dynamic memory management** in C.

Allowed external functions: `read`, `malloc`, `free`.
Forbidden: `libft`, `lseek()`, global variables.

### Files

| File | Purpose |
|------|---------|
| `get_next_line.c` | Main function |
| `get_next_line_utils.c` | Helper functions |
| `get_next_line.h` | Prototype, includes, `BUFFER_SIZE` default |
| `get_next_line_bonus.c` | Bonus: multiple file descriptors, one static variable |
| `get_next_line_utils_bonus.c` | Bonus helpers |
| `get_next_line_bonus.h` | Bonus header |

## Instructions

### Compilation

The function is not a standalone program, so compile it together with your own `main`:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c
```

`BUFFER_SIZE` can be changed freely. If the flag is omitted, a default value defined
in `get_next_line.h` is used:

```bash
cc -Wall -Wextra -Werror get_next_line.c get_next_line_utils.c main.c
```

Bonus:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line_bonus.c get_next_line_utils_bonus.c main.c
```

### Usage example

```c
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include "get_next_line.h"

int main(void)
{
    int     fd = open("file.txt", O_RDONLY);
    char    *line;

    while ((line = get_next_line(fd)) != NULL)
    {
        printf("%s", line);
        free(line);
    }
    close(fd);
    return (0);
}
```

The caller is responsible for freeing each returned line.

### Testing

Describe here how you tested your project, for example:
- Different `BUFFER_SIZE` values (1, small, large, very large)
- Empty file, file with only `\n`, no trailing newline, very long lines
- Reading from standard input
- Invalid file descriptor
- Memory leaks check (e.g. with `valgrind`)

## Algorithm

> Replace this section with a detailed explanation and justification of **your** algorithm.
> Make sure you can explain every point below in your own words during the defense.

Suggested points to cover:

1. **Where the leftover data is stored.** What is kept in the static variable, and why
   a static variable is needed here.
2. **How the reading loop works.** When `read()` is called, when it stops, and why
   you stop as soon as a `\n` is found (read as little as possible).
3. **How a line is extracted.** How you find the `\n`, how you build the returned
   line, and how you keep the remainder for the next call.
4. **Memory management.** Who allocates, who frees, and what happens to the stored
   data at end of file or on error.
5. **Edge cases.** Behavior at EOF, on `read()` errors, with an empty file, and when
   the last line has no `\n`.
6. **Why this design.** Why you chose this approach (data structure, buffer handling)
   and its trade-offs with respect to `BUFFER_SIZE`.
7. **Bonus (if done).** How state is kept separately for each file descriptor while
   using a single static variable.

## Resources

### References

- `man 2 read`
- `man 3 malloc` / `man 3 free`
- 

### Use of AI

> Be honest and specific. State which tasks AI was used for and which parts of the
> project it concerned. Example of the expected level of detail:

- *Used to understand the concept of static variables (explanations only, no code).*
- *Used to generate a list of edge cases to test.*
- *Used to help structure this README.*
- *No AI was used to write the code of the project.*
