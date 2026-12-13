/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   main.c                                            :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: giarovoi <8361011@gmail.com>              #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/12/07 18:33:57 by giarovoi         #+#    #+#              */
/*   Updated: 2026/12/07 18:47:08 by giarovoi        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	execute_on_valid_input(t_stack *a, t_stack *b, t_options *options, t_stats *stats)
{
	double		disorder;
	t_strategy	effective_strategy;

	disorder = compute_disorder(a);
	effective_strategy = select_strategy(options->strategy, disorder);
	if (disorder != 0.0 && options->strategy == ADAPTIVE && a->size <= 5)
		sort_small(a, b, stats);
	else if (disorder != 0.0)
		sort(a, b, effective_strategy, stats);
	if (options->benchmark_mode)
		report_benchmark(disorder, options->strategy, effective_strategy, stats);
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
