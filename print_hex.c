#include <unistd.h>

/**
 * print_hex - Prints an unsigned integer in hexadecimal.
 * @n: Number to print.
 * @uppercase: Use uppercase letters when nonzero.
 *
 * Return: Number of characters, or -1 on error.
 */
int print_hex(unsigned int n, int uppercase)
{
	const char *digits;
	char buffer[32];
	int i = 0, count;

	digits = uppercase ? "0123456789ABCDEF" : "0123456789abcdef";

	do {
		buffer[i++] = digits[n % 16];
		n /= 16;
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
