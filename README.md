*This project has been created as part of the 42 curriculum by aisabri.*

# get_next_line

## Description

**get_next_line** is a C function that reads and returns one line at a time from a file descriptor.

```c
char    *get_next_line(int fd);
```

The function allows you to read a file or standard input one line at a time, without reading the entire content at once.

Each call returns:
- A line including the terminating `\n` character, if present.
- The last line without `\n` if the file ends without a newline.
- `NULL` when there is nothing left to read or an error occurs.

The main objective of this project is to understand **static variables**, **file descriptors**, the `read()` system call, and dynamic memory management in C.

## Instructions

### Files

The mandatory part consists of three files:

| File | Description |
|---|---|
| `get_next_line.c` | Contains the main function and reading algorithm. |
| `get_next_line_utils.c` | Contains helper functions for string manipulation. |
| `get_next_line.h` | Contains function prototypes, required headers, and the default `BUFFER_SIZE`. |

### Compilation

This project is a function, not a standalone executable. You need to compile it with a `main.c` file to test it.

Compile with a custom buffer size:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c
```

Compile without defining `BUFFER_SIZE`:

```bash
cc -Wall -Wextra -Werror get_next_line.c get_next_line_utils.c main.c
```

If `BUFFER_SIZE` is not defined during compilation, the default value specified in `get_next_line.h` will be used.

You can change the buffer size to test different reading conditions:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=1 get_next_line.c get_next_line_utils.c main.c
```

### Usage Example

```c
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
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

## Algorithm

The implementation uses a **static variable called `stash`** to preserve unread data between function calls.

The algorithm is divided into three main operations:

### 1. Reading and storing data

The `read_to_stash()` function reads data from the file descriptor using a temporary buffer allocated with `malloc()`.

- It reads `BUFFER_SIZE` bytes at a time.
- The received data is added to the existing stash using `ft_strjoin()`.
- Reading continues until a newline is found or the end of the file is reached.
- If an error occurs, allocated memory is freed.

This approach avoids reading the entire file when only one line is needed.

### 2. Extracting the line

The `extract_line()` function searches for the first newline character in the stash.

- It calculates the length of the next line.
- It allocates enough memory for that line.
- It copies the characters into a new string.
- The returned string includes `\n` when one exists.

### 3. Preserving the remaining data

The `trim_stash()` function removes the line that has just been extracted.

- It searches for the first newline.
- It keeps the remaining characters after that newline.
- It creates a new stash containing the unread data.
- If no remaining data exists, it frees the stash and returns `NULL`.

### 4. Repeating the process

Every call to `get_next_line()` performs these operations:

1. Read data into the stash if no newline is available.
2. Extract the next line.
3. Remove the extracted line from the stash.
4. Return the line to the caller.

The static variable preserves the remaining data between calls, allowing the next call to continue reading from where the previous one stopped.

### Why this algorithm?

Using a static variable allows the function to retain its reading state without using global variables.

Keeping unread data in a stash avoids losing characters when `read()` retrieves more data than necessary for the current line.

Separating reading, extraction, and trimming into different helper functions also makes the implementation easier to understand and maintain.

## Resources

### Documentation

- [read() - Linux Manual](https://man7.org/linux/man-pages/man2/read.2.html)
- [malloc() - Linux Manual](https://man7.org/linux/man-pages/man3/malloc.3.html)
- [free() - Linux Manual](https://man7.org/linux/man-pages/man3/free.3.html)
- [open() - Linux Manual](https://man7.org/linux/man-pages/man2/open.2.html)
- [Static Variables in C](https://en.cppreference.com/w/c/language/storage_duration.html)
- [42 Get Next Line Subject](https://cdn.intra.42.fr/pdf/pdf/230496/en.subject.pdf)

### AI Usage

AI was used as a learning and assistance tool for:

- Clarifying concepts related to file descriptors, static variables, and memory management.
- Understanding the behavior of `read()` and buffer sizes.
- Reviewing the README structure and documentation.
