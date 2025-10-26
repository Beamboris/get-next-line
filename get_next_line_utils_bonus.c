/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bpetrovi <bpetrovi@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/17 23:58:29 by bpetrovi          #+#    #+#             */
/*   Updated: 2025/04/18 00:50:15 by bpetrovi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

static int	ft_strlen(const char *s)
{
	int	i;

	i = 0;
	while (s[i])
		i++;
	return (i);
}

char	*ft_strdup(const char *s1)
{
	size_t	i;
	size_t	a;
	char	*ptr;

	i = 0;
	a = 0;
	while (s1[i])
		i++;
	ptr = malloc(i * sizeof(char) + 1);
	if (!ptr)
		return (NULL);
	while (a < i)
	{
		ptr[a] = s1[a];
		a++;
	}
	ptr[a] = '\0';
	return (ptr);
}

char	*ft_strjoin(char const *s1, char const *s2)
{
	size_t	length;
	char	*s3;
	int		i;
	int		j;

	j = 0;
	i = 0;
	length = ft_strlen(s1) + ft_strlen(s2);
	s3 = malloc((length + 1) * sizeof(char));
	if (!s3)
		return (NULL);
	while (s1[i])
	{
		s3[i] = s1[i];
		i++;
	}
	while (s2[j])
	{
		s3[i] = s2[j];
		i++;
		j++;
	}
	s3[i] = '\0';
	return (s3);
}

char	*ft_substr(char const *s, unsigned int start, size_t len)
{
	size_t	i;
	size_t	s_len;
	char	*string;

	if (!s)
		return (NULL);
	i = 0;
	s_len = ft_strlen(s);
	if (start >= s_len)
		return (ft_strdup(""));
	if (start + len > s_len)
		len = s_len - start;
	string = malloc((len + 1) * sizeof(char));
	if (!string)
		return (NULL);
	while (i < len && s[start])
		string[i++] = s[start++];
	string[i] = '\0';
	return (string);
}

int	ft_indexof(char *s, char d)
{
	int	i;

	i = 0;
	while (s[i])
	{
		if (s[i] == d)
			return (i);
		i++;
	}
	return (-1);
}
