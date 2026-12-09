#include "main.h"
/**
 * is_lone_percent - Checks if % is the last character in format.
 * @format: Pointer to the format string.
 *
 * Return: 1 if % is alone at the end, otherwise 0.
 */
int is_lone_percent(const char *format)
{
	if (format[0] == '%' && format[1] == '\0')
		return (1);

	return (0);
}
