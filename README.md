*This project has been created as part of the 42 curriculum by aisabri.*

# get_next_line

## Description

**get_next_line** is a C function that reads and returns one line at a time from a file descriptor.

```c
char    *get_next_line(int fd);
```

- Each call returns the next line read from `fd`, including the terminating `\n`, except when the last line does not end with a newline.
- Returns `NULL` when there is nothing left to read or when an error occurs.
- Works with regular files and other file descriptors, including standard input.
- The read buffer size is defined at compile time using `BUFFER_SIZE`.

The goal of this project is to understand **static variables**, **file descriptors**, the `read()` system call, and dynamic memory management in C.

### Allowed Functions

- `read()`
- `malloc()`
- `free()`

**Forbidden:**
- `libft`
- `lseek()`
- Global variables

## Files

| File | Description |
|---|---|
| `get_next_line.c` | Main function |
| `get_next_line_utils.c` | Helper functions |
| `get_next_line.h` | Function prototype, includes and default `BUFFER_SIZE` |
| `get_next_line_bonus.c` | Bonus implementation supporting multiple file descriptors |
| `get_next_line_utils_bonus.c` | Bonus helper functions |
| `get_next_line_bonus.h` | Bonus header |

## Instructions

### Compilation

The project is a function, not a standalone program. Compile it together with your own `main.c`.

**Mandatory:**

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 \
get_next_line.c get_next_line_utils.c main.c
```

You can change `BUFFER_SIZE` to any positive value.

If `BUFFER_SIZE` is not specified, the default value defined in `get_next_line.h` will be used.

```bash
cc -Wall -Wextra -Werror \
get_next_line.c get_next_line_utils.c main.c
```

**Bonus:**

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 \
get_next_line_bonus.c get_next_line_utils_bonus.c main.c
```

### Usage Example

```c
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "get_next_line.h"

int main(void)
{
    int     fd;
    char    *line;

    fd = open("file.txt", O_RDONLY);
    if (fd < 0)
        return (1);

    while ((line = get_next_line(fd)) != NULL)
    {
        printf("%s", line);
        free(line);
    }

    close(fd);
    return (0);
}
```

**Important:** The caller is responsible for freeing every line returned by `get_next_line()`.

## Testing

The project should be tested with different input scenarios and buffer sizes.

### Test Cases

- Different `BUFFER_SIZE` values (1, 10, 42, 1024, etc.).
- Empty files.
- Files containing only newline characters.
- Files without a trailing newline.
- Very long lines.
- Multiple consecutive lines.
- Reading from standard input.
- Invalid file descriptors.
- Reading from multiple file descriptors (bonus).
- Memory leaks and invalid memory access.

### Memory Checking

If Valgrind is available, use:

```bash
valgrind --leak-check=full --show-leak-kinds=all ./a.out
```

## Algorithm

Consider covering the following points:

1. **Static Variable:** Explain where leftover data is stored and why a static variable is necessary.
2. **Reading Loop:** Explain how `read()` works, when the reading loop stops, and why reading stops when a newline is found.
3. **Line Extraction:** Explain how the newline is located, how the returned line is created, and how the remaining data is preserved for the next call.
4. **Memory Management:** Explain how memory is allocated and freed, including what happens at EOF and when an error occurs.
5. **Edge Cases:** Explain how your implementation handles empty files, invalid file descriptors, read errors, EOF, and lines without a trailing newline.
6. **Design Decisions:** Explain your approach to buffer handling and the impact of different `BUFFER_SIZE` values.
7. **Bonus:** Explain how your implementation manages multiple file descriptors using a single static variable.

## Resources

### References

- [`read()` - Linux Manual](https://man7.org/linux/man-pages/man2/read.2.html)
- [`malloc()` - Linux Manual](https://man7.org/linux/man-pages/man3/malloc.3.html)
- [`free()` - Linux Manual](https://man7.org/linux/man-pages/man3/free.3.html)
- [42 Get Next Line Subject](https://cdn.intra.42.fr/pdf/pdf/230496/en.subject.pdf)

### Testing Tools

- [Tripouille/gnlTester](https://github.com/Tripouille/gnlTester)

### Use of AI

AI assistance was used for:

- Understanding C concepts related to static variables, file descriptors and dynamic memory management.
- Identifying edge cases and testing scenarios.
- Reviewing and improving the structure and formatting of this README.

No AI-generated code was used in the project.

---
