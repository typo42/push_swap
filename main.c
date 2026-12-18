/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: enoguman <enoguman@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 18:33:57 by username          #+#    #+#             */
/*   Updated: 2026/12/18 21:18:55 by enoguman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	execute_on_valid_input(t_stack *a, t_stack *b,
		t_options *options, t_stats *stats)
{
	double	disorder;

	disorder = compute_disorder(a);
	select_strategy(options, disorder);
	if (disorder != 0.0)
		sort(a, b, options, stats);
	if (options->benchmark_mode)
		report_benchmark(disorder, options, stats);
	stack_clear(a);
	stack_clear(b);
}

int	main(int argc, char **argv)
{
	t_stack		a;
	t_stack		b;
	t_options	options;
	t_stats		stats;
	int			index;

	options = options_init();
	index = 1;
	while (index < argc && parse_options(argv[index], &options))
		index++;
	if (index == argc)
		return (0);
	a = stack_init();
	b = stack_init();
	stats = stats_init();
	if (build_stack(&a, argc, argv, index))
	{
		execute_on_valid_input(&a, &b, &options, &stats);
		return (0);
	}
	else
	{
		write(2, "Error\n", 6);
		return (1);
	}
}
