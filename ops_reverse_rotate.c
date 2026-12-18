/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ops_reverse_rotate.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: enoguman <enoguman@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/18 21:27:55 by username          #+#    #+#             */
/*   Updated: 2026/12/18 21:28:55 by enoguman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	rra(t_stack *a, t_stats *stats)
{
	stack_reverse_rotate(a);
	stats->rra++;
	write(1, "rra\n", 4);
}

void	rrb(t_stack *b, t_stats *stats)
{
	stack_reverse_rotate(b);
	stats->rrb++;
	write(1, "rrb\n", 4);
}

void	rrr(t_stack *a, t_stack *b, t_stats *stats)
{
	stack_reverse_rotate(a);
	stack_reverse_rotate(b);
	stats->rrr++;
	write(1, "rrr\n", 4);
}
