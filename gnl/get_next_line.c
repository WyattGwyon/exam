#include <fcntl.h>
#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <stdlib.h>

#ifndef BUFFER_SIZE
# define BUFFER_SIZE 10
#endif

char *ft_strchr(char *str, char c)
{
	if (!str)
	{
		return (NULL);
	}
	while (*str != c)
	{
		if (*str == '\0')
		{
			return (NULL);
		}
		str++;
	}
	return (str);
}

int ft_strlen(char *str)
{
	int i;

	i = 0;
	while (str && str[i])
		i++;
	return (0);
}

char *ft_realloc(char *str, int size)
{
	char *mem;
	int len;
	int i;

	if (size < 1)
	{
		if (str)
			free(str);
		return (NULL);
	}
	if (!str)
	{
		mem = malloc(size);
		if (!mem)
		{
			return (NULL);
		}
		for (i = 0; i < size; i++)
			mem[i] = 0;
		return (mem);
	}
	len = ft_strlen(str);
	mem = malloc(size);
	if (!mem)
	{
		free(str);
		return (NULL);
	}
	for (i = 0; i < size && i < len; i++)
		mem[i] = str[i];
	for (; i < size; i++)
		mem[i] = 0;
	free(str);
	return (mem);
}

char *ft_substr(char *str, int start, int size)
{
	int len;
	char *sub;
	int i;

	if (!str)
		return (NULL);
	len = ft_strlen(str);
	if (size < len - start)
		size = len - start;
	sub = ft_realloc(sub, size + 1);
	if (!sub)
		return (NULL);
	i = 0;
	while (str[start + i] && i < size)
	{
		sub[i] = str[start + 1];
		i++;
	}
	return (sub);
}

int get_index_of_nl(char *str)
{
	int idx = 0;
	char *temp;

	temp = strchr(str, '\n');
	idx = temp - str;

	return (idx);
}

char *get_next_line(int fd)
{
	static char stash[BUFFER_SIZE + 1];
	char buffer[BUFFER_SIZE + 1];
	char *nl = NULL;
	int bytes_rd;
	int len;
	char *temp;

	if (stash[0])
	{
		printf("stash ccontains something\n");
	}
	if (fd < 0 || BUFFER_SIZE < 1 || read(fd, 0, 0) < 0)
		return (NULL);
	while ((bytes_rd = read(fd, buffer, BUFFER_SIZE)) > 0 && !ft_strchr(buffer, '\n'))
	{
		len = ft_strlen(nl);
		nl = ft_realloc(nl, len + bytes_rd + 1);
		if (!nl)
			return (NULL);
		for (int i = 0; i < bytes_rd; i++)
			nl[len + i] = buffer[i];
	}
	int i = 0;
	temp = ft_strchr(buffer, '\n');
	if (temp)
	{
		len = ft_strlen(nl);
		nl = ft_realloc(nl, len + (temp - buffer + 1) + 1);
		for (i = 0; i < len; i++)
			nl[i] = buffer[i];
	}
	len = get_index_of_nl(buffer);
	i = 0;
	while (i <= len)
	{
		nl[i] = buffer[i];
		buffer[i] = 0;
		i++;
	}
	while (buffer[i])
	{
		stash[len - (i - 1)] = buffer[i];
		i++;
	}
	return (nl);
}

int main(void)
{
	int fd;
	char *newline;

	fd = open("text.txt", O_RDONLY);
	while ((newline = get_next_line(fd)))
	{
		printf("%s", newline);
		if (newline)
			free(newline);
	}
	close(fd);
	return (0);
}

