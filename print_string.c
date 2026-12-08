#include "main.h"

/**
 * print_string - Prints a string conversion.
 * @str: String retrieved for the %s specifier.
 *
 * Return: Number of characters printed.
 */
int print_string(char *str)
{
	int count = 0;

	if (str == NULL)
		return (0);
	
	while (str[count] != '\0')
		{
			_putchar(str[count]);
			count++;
		}
	return (count);
}
