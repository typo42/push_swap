/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ops_rotate.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: enoguman <enoguman@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/18 21:27:57 by username          #+#    #+#             */
/*   Updated: 2026/12/18 21:28:59 by enoguman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	ra(t_stack *a, t_stats *stats)
{
	stack_rotate(a);
	stats->ra++;
	write(1, "ra\n", 3);
}

void	rb(t_stack *b, t_stats *stats)
{
	stack_rotate(b);
	stats->rb++;
	write(1, "rb\n", 3);
}

void	rr(t_stack *a, t_stack *b, t_stats *stats)
{
	stack_rotate(a);
	stack_rotate(b);
	stats->rr++;
	write(1, "rr\n", 3);
}
