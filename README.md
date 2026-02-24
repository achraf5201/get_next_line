# get_next_line

get_next_line is a function that reads a line from a file descriptor.
The returned line includes the terminating newline character (`\n`),
except if the end of file is reached and it does not end with one.

---

## Description

The purpose of this project is to learn how to read from a file descriptor
efficiently, manage static variables, and handle memory allocation properly.

Each call to `get_next_line()` returns the next line from the given
file descriptor.

⚠️ Bonus part is NOT included.

---

## Function Prototype

```c
char *get_next_line(int fd);
