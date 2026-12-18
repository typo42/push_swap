/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ops_push_swap.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: enoguman <enoguman@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/18 20:34:23 by username          #+#    #+#             */
/*   Updated: 2026/12/18 21:18:57 by enoguman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	pa(t_stack *a, t_stack *b, t_stats *stats)
{
	stack_push(a, b);
	stats->pa++;
	write(1, "pa\n", 3);
}

void	pb(t_stack *a, t_stack *b, t_stats *stats)
{
	stack_push(b, a);
	stats->pb++;
	write(1, "pb\n", 3);
}

void	sa(t_stack *a, t_stats *stats)
{
	stack_swap(a);
	stats->sa++;
	write(1, "sa\n", 3);
}

void	sb(t_stack *b, t_stats *stats)
{
	stack_swap(b);
	stats->sb++;
	write(1, "sb\n", 3);
}

void	ss(t_stack *a, t_stack *b, t_stats *stats)
{
	stack_swap(a);
	stack_swap(b);
	stats->ss++;
	write(1, "ss\n", 3);
}
