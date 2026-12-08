#include <unistd.h>
#include <limits.h>
#include "../main.h"

int print_number(int n);
int print_unsigned(unsigned int n);
int print_octal(unsigned int n);
int print_hex(unsigned int n, int uppercase);

/**
 * main - Tests numeric printing functions.
 *
 * Return: Always 0.
 */
int main(void)
{
	print_number(0);
	write(1, "\n", 1);

	print_number(12345);
	write(1, "\n", 1);

	print_number(-12345);
	write(1, "\n", 1);

	print_number(INT_MIN);
	write(1, "\n", 1);

	print_number(INT_MAX);
	write(1, "\n", 1);

	print_unsigned(4294967295U);
	write(1, "\n", 1);

	print_octal(64);
	write(1, "\n", 1);

	print_hex(255, 0);
	write(1, "\n", 1);

	print_hex(255, 1);
	write(1, "\n", 1);

	print_hex(0, 0);
	write(1, "\n", 1);

	return (0);
}
