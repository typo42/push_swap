/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   sort_medium.c                                     :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: username <username@student.42tokyo.jp>    #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/12/12 18:47:32 by username         #+#    #+#              */
/*   Updated: 2026/12/15 00:53:28 by username        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	sort_medium_chunk_based(t_stack *a, t_stack *b, t_stats *stats)
{
	size_t	width;

	width = calculate_chunk_width(a->size);
	push_chunks(a, b, width, stats);
	return_chunks(a, b, stats);
}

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

void	push_chunks(t_stack *a, t_stack *b, size_t width, t_stats *stats)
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

size_t	stack_find_max_offset_in_chunk(const t_stack *b, size_t remaining_in_chunk)
{
	size_t	current_position;
	size_t	max_offset;
	t_node	*current;
	size_t	max_rank;

	current = b->head;
	max_rank = current->rank;
	current_position = 0;
	max_offset = 0;
	while (current_position < remaining_in_chunk)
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

void	stack_return_chunk_max(t_stack *a, t_stack *b, t_stats *stats)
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

void	return_chunks(t_stack *a, t_stack *b, t_stats *stats)
{
	while (b->size)
		stack_return_chunk_max(a, b, stats);
}
