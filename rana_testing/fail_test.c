#include "main.h"
#include <sys/syscall.h>

static int calls;
static int fail_from;

/**
 * write - Prints as usual, but fails from a chosen call.
 * @fd: Where to write.
 * @buf: Characters to write.
 * @n: Number of characters.
 *
 * Return: Number of characters written, or -1 on error.
 */
ssize_t write(int fd, const void *buf, size_t n)
{
	calls++;
	if (fail_from != 0 && calls >= fail_from)
		return (-1);
	return (syscall(SYS_write, fd, buf, n));
}

/**
 * main - Checks what _printf returns when writing fails.
 *
 * Return: Always 0.
 */
int main(void)
{
	int number, string, unknown;

	calls = 0;
	fail_from = 1;
	number = _printf("%d", 305);

	calls = 0;
	string = _printf("%s", "hello");

	calls = 0;
	fail_from = 2;
	unknown = _printf("%!");

	fail_from = 0;
	_printf("\n");
	_printf("Number returned %d\n", number);
	_printf("String returned %d\n", string);
	_printf("Unknown returned %d\n", unknown);

	return (0);
}
