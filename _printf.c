# include "main.h"

/**
 * _printf - Parses a format string and prints the requested output.
 * @format: Format string containing ordinary characters and specifiers.
 *
 * Return: Number of characters printed, or -1 on error if implemented.
 */
int _printf(const char *format, ...)
{
	int count = 0;
	va_list ap;

	if (format ==  NULL)
		return (0);

	va_start(ap, format);

	while (*format)
		{
			if (*format == '%')
			{
				format++;

				switch(*format)
					{
						case 'c':
							{
								char c = va_arg(ap, int);
								print_char(c);
								break;
							}
						case 's':
							{
								char s = va_arg(ap, char *);
								print_string(s);
								break;
							}
						case 'd':
							{
								int d = va_arg(ap, int);
								print_char(d);
								break;
							}
						case 'u':
							{
								int u = va_arg(ap, int);
								print_unsigned(d);
								break;
							}
						case 'o':
							{
								int o = va_arg(ap, int);
								print_octal(o);
								break;
							}
						case 'b':
							{
								int b = va_arg(ap, int);
								print_binary(b);
								break;
							}
						case 'x':
							{
								int b = va_arg(ap, int);
								print_binary(b);
								break;
							}
						default :
							{
								_putchar(*format);
								break;
							}
						
					}
			}
			count++;
		}
	va_end(ap);
}
