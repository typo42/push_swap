/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strnstr.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: giarovoi <8361011@gmail.com>               +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/21 23:42:44 by giarovoi          #+#    #+#             */
/*   Updated: 2026/10/31 13:34:16 by giarovoi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strnstr(const char *haystack, const char *needle, size_t len)
{
	size_t	i;
	size_t	k;
	size_t	needle_len;

	k = 0;
	needle_len = ft_strlen(needle);
	if (needle_len == 0)
		return ((char *) haystack);
	while (k != len && *haystack)
	{
		i = 0;
		while (k + i < len && haystack[i] == needle[i])
		{
			i++;
			if (i == needle_len)
				return ((char *) haystack);
		}
		k++;
		haystack++;
	}
	return (NULL);
}
