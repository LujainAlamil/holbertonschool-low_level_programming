
#include <stdio.h>
#include <stdarg.h>
#include <stddef.h>
#include "variadic_functions.h"

/**
 * print_separator - prints separator when needed
 * @printed: indicates if a value was printed
 */
static void print_separator(int *printed)
{
	if (*printed)
		printf(", ");
	*printed = 1;
}

/**
 * print_string - prints a string or (nil)
 * @str: string to print
 */
static void print_string(char *str)
{
	if (str == NULL)
	{
		printf("(nil)");
		return;
	}
	printf("%s", str);
}

/**
 * print_all - prints anything according to the format
 * @format: list of types of arguments
 */
void print_all(const char * const format, ...)
{
	va_list args;
	unsigned int i = 0;
	int printed = 0;
	char c;
	int num;
	double f;
	char *str;

	va_start(args, format);

	while (format != NULL && format[i] != '\0')
	{
		switch (format[i])
		{
		case 'c':
			print_separator(&printed);
			c = va_arg(args, int);
			printf("%c", c);
			break;
		case 'i':
			print_separator(&printed);
			num = va_arg(args, int);
			printf("%d", num);
			break;
		case 'f':
			print_separator(&printed);
			f = va_arg(args, double);
			printf("%f", f);
			break;
		case 's':
			print_separator(&printed);
			str = va_arg(args, char *);
			print_string(str);
			break;
		}
		i++;
	}

	va_end(args);
	printf("\n");
}

