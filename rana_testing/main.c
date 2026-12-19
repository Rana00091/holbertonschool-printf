
#include "main.h"
 
/**
 * main - Simple test for _printf.
 *
 * Return: Always 0.
 */
int main(void)
{
	int len;
 
	_printf("Letter: %c\n", 'R');
	_printf("Word: %s\n", "Holberton");
	_printf("Number: %d\n", 305);
	_printf("Negative: %d\n", -42);
	_printf("Binary of 5: %b\n", 5);
	_printf("Percent: %%\n");
 
	len = _printf("Hello\n");
	_printf("Hello returned %d\n", len);
 
	return (0);
}
