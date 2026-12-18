/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_small.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: enoguman <enoguman@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 19:40:00 by username          #+#    #+#             */
/*   Updated: 2026/12/18 21:19:04 by enoguman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	sort_three(t_stack *a, t_stats *stats)
{
	int	first;
	int	second;
	int	third;

	first = a->head->value;
	second = a->head->next->value;
	third = a->tail->value;
	if (first > second && first > third)
		ra(a, stats);
	else if (second > first && second > third)
		rra(a, stats);
	if (a->head->value > a->head->next->value)
		sa(a, stats);
}

void	sort_small(t_stack *a, t_stack *b, t_stats *stats)
{
	if (a->size < 2)
		return ;
	if (a->size == 2)
	{
		if (a->head->value > a->head->next->value)
			sa(a, stats);
		return ;
	}
	while (a->size > 3)
		stack_push_min(a, b, stats);
	sort_three(a, stats);
	while (b->size)
		pa(a, b, stats);
}
