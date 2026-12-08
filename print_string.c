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
	int i = 0;

	if (str == NULL)
	{
		char s[7] = "(null)";
		while (s[i] != '\0')
			{
				_putchar(s[i]);
				i++;
			}
		return (i);
	}
	
	while (str[count] != '\0')
		{
			_putchar(str[count]);
			count++;
		}
	return (count);
}
