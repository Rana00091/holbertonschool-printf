#include "main.h"
#include <sys/syscall.h>

static int calls;

/**
 * write - Counts each call, then prints as usual.
 * @fd: Where to write.
 * @buf: Characters to write.
 * @n: Number of characters.
 *
 * Return: Number of characters written, or -1 on error.
 */
ssize_t write(int fd, const void *buf, size_t n)
{
	calls++;
	return (syscall(SYS_write, fd, buf, n));
}

/**
 * main - Compares one write per character with a buffer.
 *
 * Return: Always 0.
 */
int main(void)
{
	char buffer[5] = {'o', 'u', 'r', 's', '\n'};
	int without, with;

	calls = 0;
	_printf("ours\n");
	without = calls;

	calls = 0;
	write(1, buffer, 5);
	with = calls;

	_printf("Without buffer: %d calls\n", without);
	_printf("With buffer: %d calls\n", with);

	return (0);
}
