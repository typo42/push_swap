/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   sort_utils.c                                      :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: username <username@student.42tokyo.jp>    #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/12/07 18:33:49 by username         #+#    #+#              */
/*   Updated: 2026/12/15 16:30:49 by username        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

double	compute_disorder(const t_stack *a)
{
	t_node	*current;
	t_node	*later;
	size_t	pairs_count;
	size_t	disorder_count;

	if (a->size < 2)
		return (0.0);
	pairs_count = 0;
	disorder_count = 0;
	current = a->head;
	while (current->next)
	{
		later = current->next;
		while (later)
		{
			pairs_count++;
			if (current->value > later->value)
				disorder_count++;
			later = later->next;
		}
		current = current->next;
	}
	return ((double)(disorder_count) / pairs_count);
}

t_strategy	select_strategy(t_strategy requested_strategy, double disorder)
{
	if (requested_strategy == ADAPTIVE)
	{
		if (disorder < 0.2)
			return (SIMPLE);
		else if (disorder < 0.5)
			return (MEDIUM);
		else
			return (COMPLEX);
	}
	else
		return (requested_strategy);
}

void	sort(t_stack *a, t_stack *b, t_strategy strategy, t_stats *stats)
{
	if (strategy == SIMPLE)
	{
		sort_simple_min_extraction(a, b, stats);
		return ;
	}
	rank_stack(a);
	if (strategy == MEDIUM)
		sort_medium_chunk_based(a, b, stats);
	else
		sort_complex_radix_lsd(a, b, stats);
}
