/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   sort_utils.c                                      :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: username <username@student.42tokyo.jp>    #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/12/07 18:33:49 by username         #+#    #+#              */
/*   Updated: 2026/12/13 23:34:51 by username        ###   ########.fr        */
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

void	select_strategy(t_options *options, double disorder)
{
	if (options->requested_strategy == ADAPTIVE)
	{
		if (disorder < 0.2)
			options->effective_strategy = SIMPLE;
		else if (disorder < 0.5)
			options->effective_strategy = MEDIUM;
		else
			options->effective_strategy = COMPLEX;
	}
	else
		options->effective_strategy = options->requested_strategy;
}

void	sort(t_stack *a, t_stack *b, const t_options *options, t_stats *stats)
{
	if (options->requested_strategy == ADAPTIVE && a->size <= 5)
	{
		sort_small(a, b, stats);
		return ;
	}
	if (options->effective_strategy == SIMPLE)
	{
		sort_simple_min_extraction(a, b, stats);
		return ;
	}
	rank_stack(a);
	if (options->effective_strategy == MEDIUM)
		sort_medium_chunk_based(a, b, stats);
	else
		sort_complex_radix_lsd(a, b, stats);
}
