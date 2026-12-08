# _printf

## Description

This project is a custom implementation of the C standard library function `printf()`.

The goal is to create a function called `_printf()` that produces output according to a format string and handles different conversion specifiers.

The function writes output to the standard output (`stdout`) and returns the number of characters printed (excluding the null byte used to end output strings).

## Prototype

```c
int _printf(const char *format, ...);
```

## Requirements

- All files are compiled on Ubuntu 20.04 LTS.
- Compilation is performed using `gcc`.
- Code must follow the Betty style guidelines.
- Global variables are not allowed.
- No more than 5 functions per file.
- Header files must contain include guards.
- All function prototypes must be declared in `main.h`.

## Supported Conversion Specifiers

### Mandatory

| Specifier | Description |
|---|---|
| `%c` | Prints a character |
| `%s` | Prints a string |
| `%%` | Prints the percent sign |
| `%d` | Prints a decimal integer |
| `%i` | Prints an integer |

### Optional

| Specifier | Description |
|---|---|
| `%b` | Converts an unsigned integer to binary |
| `%u` | Prints an unsigned integer |
| `%o` | Prints an unsigned integer in octal |
| `%x` | Prints an unsigned integer in lowercase hexadecimal |
| `%X` | Prints an unsigned integer in uppercase hexadecimal |

## Flowchart

The following flowchart illustrates the execution flow of
the `_printf` function, including format parsing,
specifier handling, and character counting.

![printf flowchart](Flowchart.png)

## Project Structure

```text
holbertonschool-printf/
│
├── main.h
├── _printf.c
├── _putchar.c
├── print_char.c
├── print_string.c
├── print_number.c
├── README.md
│
└── tests/
```

*Additional files may be added depending on the implemented conversion specifiers.*

## Compilation

Compile the project using:

```bash
gcc -Wall -Werror -Wextra -pedantic -std=gnu89 -Wno-format *.c
```

## Usage

Example:

```c
#include "main.h"

int main(void)
{
    _printf("Hello, %s!\n", "World");
    _printf("Character: %c\n", 'A');
    _printf("Number: %d\n", 42);
    _printf("Percent: %%\n");

    return (0);
}
```

Expected output:

```text
Hello, World!
Character: A
Number: 42
Percent: %
```

## Authorized Functions and Macros

- `write`
- `malloc`
- `free`
- `va_start`
- `va_end`
- `va_copy`
- `va_arg`

## Team

- **Jude Bin Gadeer**
- **Rana Alhewaity**

## Authors

This project was developed as part of the Holberton School curriculum.
