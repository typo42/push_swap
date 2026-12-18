/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_complex.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: enoguman <enoguman@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/18 21:18:01 by username          #+#    #+#             */
/*   Updated: 2026/12/18 21:19:00 by enoguman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	push_zero_bit_rotate_one_bit(t_stack *a, t_stack *b,
		size_t bit_index, t_stats *stats)
{
	size_t	n;
	size_t	i;

	n = a->size;
	i = 0;
	while (i < n)
	{
		if ((a->head->rank >> bit_index) & 1)
			ra(a, stats);
		else
			pb(a, b, stats);
		i++;
	}
}

static void	return_all_nodes(t_stack *a, t_stack *b, t_stats *stats)
{
	while (b->size)
		pa(a, b, stats);
}

void	sort_complex_radix_lsd(t_stack *a, t_stack *b, t_stats *stats)
{
	size_t	bit_index;
	size_t	max_rank;

	if (a->size < 2)
		return ;
	max_rank = a->size - 1;
	bit_index = 0;
	while (max_rank > 0)
	{
		push_zero_bit_rotate_one_bit(a, b, bit_index, stats);
		return_all_nodes(a, b, stats);
		bit_index++;
		max_rank >>= 1;
	}
}
