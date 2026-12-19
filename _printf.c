#include "main.h"

/**
 * _printf - Parses a format string and prints the requested output.
 * @format: Format string containing ordinary characters and specifiers.
 *
 * Return: Number of characters printed, or -1 on error.
 */
int _printf(const char *format, ...)
{
	int count = 0;
	int printed = 0;
	va_list ap;

	if (format == NULL)
		return (-1);

	va_start(ap, format);

	while (*format)
	{
		if (*format != '%')
		{
			/*to print normall char*/
			if (_putchar(*format) == -1)
			{
				va_end(ap);
				return (-1);
			}
			count++;
			format++;
			continue;
		}

		if (*(format + 1) == '\0')
		{
			va_end(ap);
			return (-1);
		}

		format++;
		
		switch (*format)
		{
			case 'c':
				printed = print_char(va_arg(ap, int));
				break;
			case 's':
				printed = print_string(va_arg(ap, char *));
				break;
			case 'd':
			case 'i':
				printed = print_number(va_arg(ap, int));
				break;
			case 'u':
				printed = print_unsigned(va_arg(ap, unsigned int));
				break;
			case 'o':
				printed = print_octal(va_arg(ap, unsigned int));
				break;
			case 'b':
				printed = print_binary(va_arg(ap, unsigned int));
				break;
			case 'x':
				printed = print_hex(va_arg(ap, unsigned int), 0);
				break;
			case 'X':
				printed = print_hex(va_arg(ap, unsigned int), 1);
				break;
			case '%':
			    printed = _putchar('%');
			    break;
			default:
				/*to handel any weird input after % #Fixed*/
				printed = _putchar('%');
				if (printed != -1)
				{
					if (_putchar(*format) == -1)
						printed = -1;
					else
						printed = 2;
				}break;

				/*#bug*/
				/**printed = _putchar('%');
				*if (printed != -1)
				*	printed += _putchar(*format);
				*break;*/
		}
		/*error if no printed */
		if (printed < 0)
		{
			va_end(ap);
			return (-1);
		}

		count += printed;
		format++;
	}

	va_end(ap);
	return (count);
}
