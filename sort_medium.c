/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_medium.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: enoguman <enoguman@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 18:47:32 by username          #+#    #+#             */
/*   Updated: 2026/12/18 21:19:01 by enoguman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static size_t	calculate_chunk_width(size_t size)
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

static void	push_chunks(t_stack *a, t_stack *b, size_t width, t_stats *stats)
{
	size_t	chunk;
	size_t	remaining_in_chunk;

	chunk = 0;
	while (a->size)
	{
		if (a->size < width)
			remaining_in_chunk = a->size;
		else
			remaining_in_chunk = width;
		while (remaining_in_chunk > 0)
		{
			if ((a->head->rank >= width * chunk)
				&& (a->head->rank < width * (chunk + 1)))
			{
				pb(a, b, stats);
				remaining_in_chunk--;
			}
			else
			{
				ra(a, stats);
			}
		}
		chunk++;
	}
}

static size_t	stack_find_max_offset_in_chunk(const t_stack *b, size_t n)
{
	size_t	current_position;
	size_t	max_offset;
	t_node	*current;
	size_t	max_rank;

	current = b->head;
	max_rank = current->rank;
	current_position = 0;
	max_offset = 0;
	while (current_position < n)
	{
		if (current->rank > max_rank)
		{
			max_rank = current->rank;
			max_offset = current_position;
		}
		current = current->next;
		current_position++;
	}
	return (max_offset);
}

static void	stack_return_chunk_max(t_stack *a, t_stack *b, t_stats *stats)
{
	size_t	rotations_n;
	size_t	max_offset;

	max_offset = stack_find_max_offset_in_chunk(b, b->size);
	if (max_offset <= b->size / 2)
		rotations_n = max_offset;
	else
		rotations_n = b->size - max_offset;
	while (rotations_n > 0)
	{
		if (max_offset <= b->size / 2)
			rb(b, stats);
		else
			rrb(b, stats);
		rotations_n--;
	}
	pa(a, b, stats);
}

void	sort_medium_chunk_based(t_stack *a, t_stack *b, t_stats *stats)
{
	size_t	width;

	width = calculate_chunk_width(a->size);
	push_chunks(a, b, width, stats);
	while (b->size)
		stack_return_chunk_max(a, b, stats);
}
