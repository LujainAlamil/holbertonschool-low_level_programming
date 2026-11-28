
#include <stdio.h>
#include <stdarg.h>
#include <stddef.h>
#include "variadic_functions.h"

/**
 * print_all - prints anything according to the format
 * @format: list of types of arguments
 */
void print_all(const char * const format, ...)
{
	va_list args;
	int i = 0, printed = 0, valid;
	char type, c, *str;
	int num;
	double f;

	va_start(args, format);

	while (format != NULL && format[i] != '\0')
	{
		type = format[i];
		valid = 1;

		switch (type)
		{
		case 'c':
			c = va_arg(args, int);
			break;
		case 'i':
			num = va_arg(args, int);
			break;
		case 'f':
			f = va_arg(args, double);
			break;
		case 's':
			str = va_arg(args, char *);
			break;
		default:
			valid = 0;
		}

		if (valid)
		{
			if (printed)
				printf(", ");

			switch (type)
			{
			case 'c':
				printf("%c", c);
				break;
			case 'i':
				printf("%d", num);
				break;
			case 'f':
				printf("%f", f);
				break;
			case 's':
				if (str == NULL)
					printf("(nil)");
				else
					printf("%s", str);
				break;
			}
			printed = 1;
		}
		i++;
	}

	va_end(args);
	printf("\n");
}

