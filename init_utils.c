/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: enoguman <enoguman@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/18 21:17:08 by username          #+#    #+#             */
/*   Updated: 2026/12/18 21:18:53 by enoguman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

t_options	options_init(void)
{
	t_options	options;

	options.requested_strategy = ADAPTIVE;
	options.benchmark_mode = 0;
	return (options);
}

t_stack	stack_init(void)
{
	t_stack	stack;

	stack.head = NULL;
	stack.tail = NULL;
	stack.size = 0;
	return (stack);
}

t_stats	stats_init(void)
{
	t_stats	stats;

	stats.sa = 0;
	stats.sb = 0;
	stats.ss = 0;
	stats.pa = 0;
	stats.pb = 0;
	stats.ra = 0;
	stats.rb = 0;
	stats.rr = 0;
	stats.rra = 0;
	stats.rrb = 0;
	stats.rrr = 0;
	return (stats);
}
