/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayelkadi <ayelkadi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/10 15:24:31 by ayelkadi          #+#    #+#             */
/*   Updated: 2026/11/16 16:18:03 by ayelkadi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

int ft_backn(char *str)
{
	int i;
	i = 0;
	if(str[i] == NULL)
	{
		return(0);
	}
	while(str[i])
	{
		if(str[i] != '\n')
		{
			i++;
		}
		if(str[i] == '\n')
		{
			return(1);
		}
	}
	return(0);
}

size_t	ft_linelen(const char *str)
{
	size_t	i;

	i = 0;
	while (str[i] != '\0' && str[i] != '\n')
	{
		i++;
	}
	return (i);
}

char	*ft_substr(char const *s)
{
	int i;
	char *str;

	i = 0;
	str = malloc(ft_linelen(s) + 2);

	
	while(s[i] && s[i]!= '\n')
	{
		str[i] = s[i];
		i++;
	}
	if(s[i] == '\n')
		{
		str[i] = s[i];
		i++;
		}
	str[i] = '\0';
	
	return(str);
}

static char *ft_rest(char *str)
{
	int i;
	int j;
	int c;
	int k;
	char *rest;

	j = 0;
	i = 0;
	c = i;
	
	while(str[i] != '\n')
	{
		i++;
	}
	i++;
	k = i;
	while(str[k] != '\0')
	{
		c++;
		k++;
	}
	rest = malloc(c + 1);
	while(str[i] != '\0')
	{
		rest[j] = str[i];
		i++;
		j++;
	}
	rest[j] = '\0';
	return(rest);
	

}

char	*get_next_line(int fd)
{
	static char *stash;
	char * cpy;
	int g;
	char * res;

	cpy = malloc(BUFFER_SIZE + 1);

	while(ft_backn(stash) == 0)
	{
		g = read(fd,cpy,BUFFER_SIZE);
		cpy[g] = '\0';
		stash = ft_strjoin(stash,cpy);
	}
	res = ft_substr(stash);
	stash = ft_rest(stash);
	return(res);
}


