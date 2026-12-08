#include "main.h"

/**
 * print_binary - Prints an unsigned integer in binary format.
 * @n: Unsigned integer value for the %b specifier.
 *
 * Return: Number of characters printed.
 */
int print_binary(unsigned int n)
{
	char buffer[32];
	int i = 0;
	int count = 0;

	do 
		{
			buffer[i] = '0' + (n % 2);
			n = n / 2;
			i++;
		} while (n != 0);
	count =  i;
	
	while (i > 0)
		{
			i--;

			if (_putchar(buffer[i]) != 1)
				return (-1);
		}
	return (count);
}
