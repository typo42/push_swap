/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   ft_itoa.c                                         :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: giarovoi <8361011@gmail.com>              #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/10/24 23:11:46 by giarovoi         #+#    #+#              */
/*   Updated: 2026/10/24 23:37:58 by giarovoi        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static int	count_chars(long l)
{
	int	len;

	len = 0;
	if (l < 0)
	{
		len++;
		l *= -1;
	}
	while (l >= 10)
	{
		l /= 10;
		len++;
	}
	len++;
	return (len);
}

char	*ft_itoa(int n)
{
	char	*str;
	int		len;
	long	l;

	l = n;
	len = count_chars(l);
	str = malloc(len + 1);
	if (str == NULL)
		return (NULL);
	str[len--] = '\0';
	if (l < 0)
	{
		str[0] = '-';
		l *= -1;
	}
	while (l >= 10)
	{
		str[len--] = l % 10 + '0';
		l /= 10;
	}
	str[len] = l + '0';
	return (str);
}
