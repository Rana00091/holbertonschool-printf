#include <unistd.h>

/**
 * print_decimal_digits - Prints unsigned decimal digits.
 * @n: Number to print.
 *
 * Return: Number of printed characters, or -1 on error.
 */
static int print_decimal_digits(unsigned int n)
{
	int count = 0, result;
	char digit;

	if (n >= 10)
	{
		result = print_decimal_digits(n / 10);
		if (result < 0)
			return (-1);
		count += result;
	}

	digit = '0' + (n % 10);
	if (write(1, &digit, 1) != 1)
		return (-1);

	return (count + 1);
}

/**
 * print_number - Prints a signed decimal integer.
 * @n: Integer to print.
 *
 * Return: Number of printed characters, or -1 on error.
 */
int print_number(int n)
{
	unsigned int value;
	int count = 0, result;
	char minus = '-';

	if (n < 0)
	{
		if (write(1, &minus, 1) != 1)
			return (-1);
		count++;
		value = 0U - (unsigned int)n;
	}
	else
	{
		value = (unsigned int)n;
	}

	result = print_decimal_digits(value);
	if (result < 0)
		return (-1);

	return (count + result);
}
