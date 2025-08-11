# get_next_line

## 42 Project: get_next_line

This project is part of the 42 curriculum. The goal is to implement a function, `get_next_line`, that reads a line from a file descriptor, handling input of unknown length and buffering efficiently. The function should be able to read from any file descriptor—such as files, standard input, or pipes—returning one line at a time, including the newline character (`\n`) if present.

---

## Table of Contents

- [Project Overview](#project-overview)
- [Function Prototype](#function-prototype)
- [Implementation Details](#implementation-details)
- [Allowed Functions](#allowed-functions)
- [Compilation](#compilation)
- [Testing](#testing)
- [Bonus Part](#bonus-part)
- [Author](#author)

---

## Project Overview

The challenge is to create a function that returns the next line from a file descriptor each time it is called. The function must:

- Read from any valid file descriptor.
- Return the line, including the newline character if it exists.
- Manage its own static buffer to handle incomplete lines between calls.
- Be memory-efficient and robust.

This function is often used as a utility in larger projects for reading input easily and efficiently.

---

## Function Prototype

```c
char *get_next_line(int fd);
```

- **fd**: The file descriptor to read from.
- **Return**: The next line from the file, including the newline character if present. Returns `NULL` at EOF or error.

---

## Implementation Details

- **Buffering**: You must use a buffer of size `BUFFER_SIZE`, defined at compile time.
- **Static Variables**: Use static variables to preserve information between function calls (for each file descriptor, if supporting the bonus).
- **Memory Management**: Allocate memory for each line dynamically. The caller is responsible for freeing the returned pointer.

---

## Allowed Functions

You may use:
- `read`
- `malloc`
- `free`
- `close`

Other standard functions (like `strchr`, `strdup`, etc.) must be re-implemented if needed.

---

## Compilation

To compile with a specific `BUFFER_SIZE` (e.g., 42):

```sh
gcc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c -o gnl
```

---

## Testing

You can test your implementation with various files and file descriptors, including edge cases such as empty files, files without a final newline, very large lines, etc.

---

## Bonus Part

For the bonus, support reading from multiple file descriptors simultaneously. Each call to `get_next_line(fd)` must continue reading the correct line from each `fd`.

---

## Author

- [Arthur-SCF](https://github.com/Arthur-SCF)

---

**This project is a fundamental exercise in file I/O, memory management, and buffer handling in C. Mastering it is essential for later 42 projects!**
