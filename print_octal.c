#include <unistd.h>

/**
 * print_octal - Prints an unsigned integer in octal.
 * @n: Number to print.
 *
 * Return: Number of characters, or -1 on error.
 */
int print_octal(unsigned int n)
{
	char buffer[32];
	int i = 0, count;

	do {
		buffer[i++] = '0' + (n % 8);
		n /= 8;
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
