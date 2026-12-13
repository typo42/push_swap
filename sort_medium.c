/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   sort_medium.c                                     :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: username <username@student.42tokyo.jp>    #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/12/12 18:47:32 by username         #+#    #+#              */
/*   Updated: 2026/12/14 01:04:49 by username        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

size_t	calculate_chunk_width(size_t size)
{
	size_t	width;

	if (size == 0)
		return (0);
	width = 1;
	while (1)
	{
		if (width > SIZE_MAX / width)
			return (width);
		if (width * width >= size)
			return (width);
		width++;
	}
}

static void	push_by_range(t_stack *a, t_stack *b, size_t range, t_stats *st)
{
	size_t	i;

	i = 0;
	while (a->size)
	{
		if (a->head->rank <= i)
		{
			pb(a, b, st);
			i++;
			if (a->size && a->head->rank > i + range)
				rr(a, b, st);
			else
				rb(b, st);
		}
		else if (a->head->rank <= i + range)
		{
			pb(a, b, st);
			i++;
		}
		else
			ra(a, st);
	}
}

static size_t	max_position(const t_stack *b)
{
	t_node	*cur;
	size_t	pos;

	cur = b->head;
	pos = 0;
	while (cur->rank != b->size - 1)
	{
		cur = cur->next;
		pos++;
	}
	return (pos);
}

static void	return_max_to_a(t_stack *a, t_stack *b, t_stats *st)
{
	size_t	pos;
	size_t	down;

	while (b->size)
	{
		pos = max_position(b);
		down = b->size - pos;
		while (pos > 0 && pos <= down)
		{
			rb(b, st);
			pos--;
		}
		while (pos > down && down > 0)
		{
			rrb(b, st);
			down--;
		}
		pa(a, b, st);
	}
}

void	sort_medium_chunk_based(t_stack *a, t_stack *b, t_stats *stats)
{
	size_t	range;

	range = calculate_chunk_width(a->size) * 3 / 2;
	push_by_range(a, b, range, stats);
	return_max_to_a(a, b, stats);
}
