#include <unistd.h>

/**
 * print_unsigned - Prints an unsigned decimal integer.
 * @n: Number to print.
 *
 * Return: Number of characters, or -1 on error.
 */
int print_unsigned(unsigned int n)
{
	char buffer[32];
	int i = 0, count = 0;

	do {
		buffer[i++] = '0' + (n % 10);
		n /= 10;
	} while (n != 0);

	count = i;

	while (i > 0)
	{
		i--;
		if (write(1, &buffer[i], 1) != 1)
			return (-1);
	}

	return (count);
}
