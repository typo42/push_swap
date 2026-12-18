/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_simple.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: enoguman <enoguman@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/18 20:31:53 by username          #+#    #+#             */
/*   Updated: 2026/12/18 21:19:03 by enoguman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	sort_simple_min_extraction(t_stack *a, t_stack *b, t_stats *stats)
{
	while (a->size)
		stack_push_min(a, b, stats);
	while (b->size)
		pa(a, b, stats);
}

static size_t	stack_find_min_offset_from_start(const t_stack *a)
{
	size_t	current_position;
	size_t	min_offset_from_start;
	t_node	*current;
	int		min;

	current = a->head;
	min = current->value;
	current_position = 0;
	min_offset_from_start = 0;
	while (current)
	{
		if (current->value < min)
		{
			min = current->value;
			min_offset_from_start = current_position;
		}
		current = current->next;
		current_position++;
	}
	return (min_offset_from_start);
}

void	stack_push_min(t_stack *a, t_stack *b, t_stats *stats)
{
	size_t	min_offset_from_end;
	size_t	min_offset_from_start;

	min_offset_from_start = stack_find_min_offset_from_start(a);
	min_offset_from_end = a->size - min_offset_from_start;
	if (min_offset_from_end < min_offset_from_start)
	{
		while (min_offset_from_end)
		{
			rra(a, stats);
			min_offset_from_end--;
		}
	}
	else
	{
		while (min_offset_from_start)
		{
			ra(a, stats);
			min_offset_from_start--;
		}
		pb(a, b, stats);
	}
}
