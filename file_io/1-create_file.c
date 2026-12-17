
#include "main.h"
#include <fcntl.h>
#include <unistd.h>

/**
 * create_file - creates a file and writes text into it
 * @filename: name of the file to create
 * @text_content: NULL-terminated string to write
 *
 * Return: 1 on success, -1 on failure
 */
int create_file(const char *filename, char *text_content)
{
	int fd;
	int i;
	ssize_t written;
	ssize_t total;

	if (filename == NULL)
		return (-1);

	fd = open(filename, O_WRONLY | O_CREAT | O_TRUNC, 0600);
	if (fd == -1)
		return (-1);

	if (text_content == NULL)
	{
		close(fd);
		return (1);
	}

	i = 0;
	while (text_content[i] != '\0')
		i++;

	total = 0;
	while (total < i)
	{
		written = write(fd, text_content + total, i - total);
		if (written <= 0)
		{
			close(fd);
			return (-1);
		}
		total += written;
	}

	if (close(fd) == -1)
		return (-1);

	return (1);
}

