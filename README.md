*This project has been created as part of the 42 curriculum by ral-saye.*

# get_next_line

## Description

The **get_next_line** project is part of the 42 curriculum. Its goal is to create a function that reads and returns a file one line at a time.

The function reads from a file descriptor and returns a line each time it is called. It includes the newline character (`\n`) when one is present. If the final line does not end with a newline, it returns the remaining content.

The project introduces important concepts in C programming, including:
- File descriptors and the `read()` function.
- Dynamic memory allocation using `malloc()` and `free()`.
- Static variables.
- String manipulation and memory management.

## Instructions

### Compilation

Compile the source files with your preferred buffer size:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 main.c get_next_line.c get_next_line_utils.c
```

You can change `BUFFER_SIZE` to test different reading sizes.

### Execution

Run the compiled program:

```bash
./a.out
```

The function can read from a file or standard input, depending on the file descriptor passed to it.

Example usage:

```c
int fd = open("test.txt", O_RDONLY);
char *line;

while ((line = get_next_line(fd)) != NULL)
{
    printf("%s", line);
    free(line);
}
close(fd);
```

Make sure to include the appropriate headers:

```c
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "get_next_line.h"
```

## Algorithm

The implementation uses a **static variable** to preserve unread content between function calls.

The algorithm works in the following steps:

1. **Reading:** The `read_and_store()` function reads data from the file descriptor in chunks of `BUFFER_SIZE` bytes. It continues reading until it finds a newline character (`\n`) or reaches the end of the file.

2. **Storing:** Each newly read chunk is joined to the previously stored content. This allows the function to handle lines longer than the buffer size.

3. **Extracting:** The `extract_line()` function searches for the first newline character and extracts the content up to and including it. If no newline exists, it extracts all remaining content.

4. **Updating:** The `update_saved()` function keeps the content after the extracted newline in the static variable. This content will be used during the next function call.

5. **Returning:** The extracted line is returned to the caller. When there is no more content to read, the function returns `NULL`.

### Why this algorithm?

Reading the file in fixed-size chunks makes it possible to handle lines of any length without knowing their size in advance.

Using a static variable is essential because its value persists between function calls. It allows the function to remember data that was read but does not belong to the current line.

This approach avoids losing unread content and ensures that each line is returned separately, even when a single `read()` operation contains multiple lines.

## Resources

### Documentation and references

- [42 get_next_line subject](https://cdn.intra.42.fr/pdf/pdf/960/get_next_line.en.pdf)
- [Linux `read()` manual](https://man7.org/linux/man-pages/man2/read.2.html)
- [Linux `malloc()` manual](https://man7.org/linux/man-pages/man3/malloc.3.html)
- [Linux `open()` manual](https://man7.org/linux/man-pages/man2/open.2.html)
- [C reference – Static variables](https://en.cppreference.com/w/c/language/static.html)

### AI Usage

AI tools were used as a learning aid during the development of this project.

They helped with:
- Understanding the requirements of the get_next_line project.
- Explaining file descriptors, static variables, and dynamic memory allocation.
- Understanding the reading, storing, extracting, and updating algorithm.
- Identifying and debugging errors in the implementation.
- Reviewing the logic of helper functions and memory management.

The implementation was developed and tested by the student, with AI assistance used to clarify concepts and troubleshoot problems.