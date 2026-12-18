/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: enoguman <enoguman@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/18 21:17:27 by username          #+#    #+#             */
/*   Updated: 2026/12/18 21:18:58 by enoguman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	parse_options(const char *str, t_options *options)
{
	if (ft_strncmp(str, "--simple", 9) == 0)
		options->requested_strategy = SIMPLE;
	else if (ft_strncmp(str, "--medium", 9) == 0)
		options->requested_strategy = MEDIUM;
	else if (ft_strncmp(str, "--complex", 10) == 0)
		options->requested_strategy = COMPLEX;
	else if (ft_strncmp(str, "--adaptive", 11) == 0)
		options->requested_strategy = ADAPTIVE;
	else if (ft_strncmp(str, "--bench", 8) == 0)
		options->benchmark_mode = 1;
	else
		return (0);
	return (1);
}

int	parse_int(const char *str, int *result)
{
	long	calc;
	int		sign;

	calc = 0;
	sign = 1;
	if (*str == '-' || *str == '+')
	{
		if (*str++ == '-')
			sign = -sign;
	}
	if (!(*str >= '0' && *str <= '9'))
		return (0);
	while (*str >= '0' && *str <= '9')
	{
		calc = calc * 10 + (*str - '0');
		if (calc * sign < INT_MIN || calc * sign > INT_MAX)
			return (0);
		str++;
	}
	if (*str == '\0')
	{
		*result = (int)(calc * sign);
		return (1);
	}
	return (0);
}
