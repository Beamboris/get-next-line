/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bpetrovi <bpetrovi@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/17 23:59:46 by bpetrovi          #+#    #+#             */
/*   Updated: 2025/04/18 00:51:09 by bpetrovi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

static char	*ft_strrchr(const char *s, int c)
{
	int	i;

	i = 0;
	while (s[i])
		i++;
	while (i >= 0)
	{
		if (s[i] == (char)c)
			return ((char *)&s[i]);
		i--;
	}
	return (NULL);
}

static char	*get_remainder(char **line, char *buffer)
{
	int		i;
	int		a;
	char	*temp;
	char	*chunk;

	a = 0;
	i = ft_indexof(buffer, '\n');
	chunk = ft_substr(buffer, 0, i + 1);
	if (!chunk)
		return (free(*line), NULL);
	temp = ft_strjoin(*line, chunk);
	if (!temp)
		return (free(chunk), free(*line), NULL);
	free(chunk);
	free(*line);
	*line = temp;
	while (buffer[++i])
	{
		buffer[a] = buffer[i];
		buffer[i] = '\0';
		a++;
	}
	buffer[a] = '\0';
	return (*line);
}

static int	look_for_newline(char *buffer, char **line, int fd)
{
	ssize_t		bytesread;
	char		*temp;

	bytesread = 1;
	while (!ft_strrchr(buffer, '\n') && bytesread > 0)
	{
		temp = ft_strjoin(*line, buffer);
		if (!temp)
			return (free(*line), -1);
		free(*line);
		*line = temp;
		bytesread = read(fd, buffer, BUFFER_SIZE);
		if (bytesread == 0)
			break ;
		if (bytesread < 0)
			return (buffer[0] = '\0', free(*line), -1);
		buffer[bytesread] = '\0';
	}
	return (0);
}

char	*get_next_line(int fd)
{
	static char	buffer[1024][BUFFER_SIZE + 1];
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0 || fd >= 1024)
		return (NULL);
	line = ft_strdup("");
	if (!line)
		return (NULL);
	if (look_for_newline(buffer[fd], &line, fd) < 0)
		return (NULL);
	if (ft_strrchr(buffer[fd], '\n'))
		return (get_remainder(&line, buffer[fd]));
	buffer[fd][0] = '\0';
	if (line[0] == 0)
		return (free(line), NULL);
	return (line);
}

// #include <fcntl.h>
// #include <stdio.h>

// int	main(void)
// {
// 	int		fd1;
// 	int		fd2;
// 	char	*line1;
// 	char	*line2;
// 	int		i;

// 	i = 0;
// 	fd1 = open("test1.txt", O_RDONLY);
// 	fd2 = open("test2.txt", O_RDONLY);
// 	if (fd1 < 0 || fd2 < 0)
// 		return (perror("open"), 1);
// 	while (i < 5)
// 	{
// 		line1 = get_next_line(fd1);
// 		printf("%s", line1);
// 		free(line1);
// 		line2 = get_next_line(fd2);
// 		printf("%s", line2);
// 		free(line2);
// 		i++;
// 	}
// 	close(fd1);
// 	close(fd2);
// 	return (0);
// }
