/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   ft_split.c                                        :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: giarovoi <8361011@gmail.com>              #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/10/22 23:30:32 by giarovoi         #+#    #+#              */
/*   Updated: 2026/10/24 22:56:53 by giarovoi        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static size_t	count_words(char const *s, char c)
{
	size_t	count;

	count = 0;
	while (*s && *s == c)
		s++;
	while (*s)
	{
		if ((s[0] != c) && (s[1] == c || s[1] == '\0'))
			count++;
		s++;
	}
	return (count);
}

static void	free_array(char **array)
{
	size_t	i;

	i = 0;
	while (array[i])
	{
		free(array[i]);
		i++;
	}
	free(array);
}

static char	**add_word(char **array, size_t i, char const *s, size_t len)
{
	char	*word;

	word = ft_substr(s, 0, len);
	if (word == NULL)
	{
		free_array(array);
		return (NULL);
	}
	array[i] = word;
	return (array);
}

static char	**fill_array(char **array, size_t count, char const *s, char c)
{
	size_t		i;
	size_t		len;
	char const	*start;

	i = 0;
	while (*s && *s == c)
		s++;
	while (i < count)
	{
		len = 0;
		start = s;
		while (*s && *s != c)
		{
			len++;
			s++;
		}
		if (add_word(array, i, start, len) == NULL)
			return (NULL);
		i++;
		while (*s && *s == c)
			s++;
	}
	return (array);
}

char	**ft_split(char const *s, char c)
{
	char	**array;
	size_t	count;

	count = count_words(s, c);
	array = ft_calloc((count + 1), sizeof(char *));
	if (array == NULL)
		return (NULL);
	array = fill_array(array, count, s, c);
	return (array);
}
