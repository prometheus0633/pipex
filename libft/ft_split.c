/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/25 10:51:55 by obouchou          #+#    #+#             */
/*   Updated: 2025/03/01 09:51:59 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static int	is_delimiter(char c, const char *delim)
{
	while (*delim)
	{
		if (c == *delim)
			return (1);
		delim++;
	}
	return (0);
}

static int	countwords(const char *str, const char *delim)
{
	int	len;

	len = 0;
	while (*str)
	{
		while (*str && is_delimiter(*str, delim))
			str++;
		if (*str)
		{
			len++;
			while (*str && !is_delimiter(*str, delim))
				str++;
		}
	}
	return (len);
}

static size_t	ft_len_sep(const char *str, const char *delim)
{
	size_t	i;

	i = 0;
	while (str[i] && !is_delimiter(str[i], delim))
		i++;
	return (i);
}

static char	**free_split(char **strs, size_t i)
{
	size_t	j;

	j = 0;
	while (j < i)
	{
		free(strs[j]);
		j++;
	}
	free(strs);
	return (NULL);
}

char	**ft_split(const char *s, const char *delim)
{
	char	**strs;
	int		i;
	int		len;

	i = 0;
	strs = malloc(sizeof(char *) * (countwords(s, delim) + 1));
	if (!s || !delim || !(strs))
		return (NULL);
	while (*s)
	{
		while (*s && is_delimiter(*s, delim))
			s++;
		if (*s)
		{
			len = ft_len_sep(s, delim);
			strs[i] = malloc(len + 1);
			if (!(strs[i]))
				return (free_split(strs, i));
			ft_memcpy(strs[i], s, len);
			strs[i++][len] = '\0';
			s += len;
		}
	}
	strs[i] = NULL;
	return (strs);
}
