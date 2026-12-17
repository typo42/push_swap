/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   sort_medium.c                                     :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: username <username@student.42tokyo.jp>    #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/12/12 18:47:32 by username         #+#    #+#              */
/*   Updated: 2026/12/15 02:18:59 by username        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
** Changes compared to the first version (only the return phase):
** - stack_return_chunk_max now looks for the maximum in the whole of b
**   (not only in the current chunk);
** - it rotates b towards the maximum by the shorter way: rb if the maximum
**   is in the upper half, rrb otherwise;
** - after pa, b is no longer rotated back: rotating back only added
**   useless moves (about 11800 -> 8400 operations for 500 numbers);
** - return_chunks was removed and its loop moved into
**   sort_medium_chunk_based, because the Norm allows at most
**   5 functions per file;
** - remaining_in_chunk was renamed to n to keep lines under 80 columns.
** - push_chunks: only the indentation of the && line was fixed (Norm).
** calculate_chunk_width is unchanged.
*/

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
