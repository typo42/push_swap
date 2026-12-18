/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   ft_strjoin.c                                      :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: giarovoi <8361011@gmail.com>              #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/10/22 22:02:21 by giarovoi         #+#    #+#              */
/*   Updated: 2026/10/22 22:26:19 by giarovoi        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strjoin(char const *s1, char const *s2)
{
	size_t	s1_len;
	size_t	s2_len;
	char	*cat;

	s1_len = ft_strlen(s1);
	s2_len = ft_strlen(s2);
	cat = malloc(s1_len + s2_len + 1);
	if (cat == NULL)
		return (NULL);
	ft_strlcpy(cat, s1, s1_len + 1);
	ft_strlcpy(cat + s1_len, s2, s2_len + 1);
	return (cat);
}
