/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayelkadi <ayelkadi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/10 15:24:31 by ayelkadi          #+#    #+#             */
/*   Updated: 2026/11/26 18:46:15 by ayelkadi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static int	ft_backn(char *str)
{
	int	i;

	i = 0;
	if (str == NULL)
		return (0);
	while (str[i])
	{
		if (str[i] == '\n')
			return (1);
		i++;
	}
	return (0);
}

static char	*ft_substr(char const *s)
{
	int		i;
	char	*str;

	i = 0;
	str = malloc(ft_linelen(s) + 2);
	if (str == NULL)
		return (NULL);
	while (s[i] && s[i] != '\n')
	{
		str[i] = s[i];
		i++;
	}
	if (s[i] == '\n')
	{
		str[i] = s[i];
		i++;
	}
	str[i] = '\0';
	return (str);
}

static char	*ft_rest(char *str)
{
	int		i;
	int		j;
	char	*rest;

	i = 0;
	while (str[i] && str[i] != '\n')
		i++;
	if (str[i] == '\0' || str[i + 1] == '\0')
	{
		free(str);
		return (NULL);
	}
	i++;
	rest = malloc(ft_strlen(str + i) + 1);
	if (rest == NULL)
	{
		free(str);
		return (NULL);
	}
	j = 0;
	while (str[i])
		rest[j++] = str[i++];
	rest[j] = '\0';
	free(str);
	return (rest);
}

static char	*ft_read(int fd, char *stash)
{
	char	*cpy;
	ssize_t	g;

	cpy = malloc(BUFFER_SIZE + 1);
	g = 1;
	if (cpy == NULL)
		g = -1;
	while (g > 0 && ft_backn(stash) == 0)
	{
		g = read(fd, cpy, BUFFER_SIZE);
		if (g < 0)
			break ;
		cpy[g] = '\0';
		stash = ft_strjoin(stash, cpy);
		if (stash == NULL)
			break ;
	}
	free(cpy);
	if (g < 0)
	{
		free(stash);
		return (NULL);
	}
	return (stash);
}

char	*get_next_line(int fd)
{
	static char	*stash;
	char		*res;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	stash = ft_read(fd, stash);
	if (stash == NULL)
		return (NULL);
	if (stash[0] == '\0')
	{
		free(stash);
		stash = NULL;
		return (NULL);
	}
	res = ft_substr(stash);
	if (res == NULL)
	{
		free(stash);
		stash = NULL;
		return (NULL);
	}
	stash = ft_rest(stash);
	return (res);
}
