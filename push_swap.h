/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   push_swap.h                                       :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: giarovoi <8361011@gmail.com>              #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/12/02 16:49:11 by giarovoi         #+#    #+#              */
/*   Updated: 2026/12/07 18:33:43 by giarovoi        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include "libft/libft.h"
# include <stdio.h>
# include <stdlib.h>
# include <stddef.h>
# include <unistd.h>
# include <limits.h>
# include <stdint.h>

typedef struct s_node
{
	int				value;
	size_t			rank;
	struct s_node	*next;
}	t_node;

typedef struct s_stack
{
	t_node	*head;
	t_node	*tail;
	size_t	size;
}	t_stack;

typedef struct s_parse_result
{
	int	value;
	int	ok;
}	t_parse_result;

typedef enum e_strategy
{
	SIMPLE,
	MEDIUM,
	COMPLEX,
	ADAPTIVE
}	t_strategy;

typedef struct s_options
{
	t_strategy	strategy;
	int			benchmark_mode;
}	t_options;

typedef struct s_stats
{
	size_t	sa;
	size_t	sb;
	size_t	ss;
	size_t	pa;
	size_t	pb;
	size_t	ra;
	size_t	rb;
	size_t	rr;
	size_t	rra;
	size_t	rrb;
	size_t	rrr;
}	t_stats;

void		ps_putsize_fd(size_t n, int fd);
t_options	options_init(void);
t_stack		stack_init(void);
t_stats		stats_init(void);
t_strategy	select_strategy(t_strategy requested_strategy, double disorder);
void		sort(t_stack *a, t_stack *b, t_strategy strategy, t_stats *stats);
void		report_benchmark(double disorder, t_strategy requested_strategy, t_strategy effective_strategy, const t_stats *stats);
void		stack_push(t_stack *dst, t_stack *src);
void		stack_swap(t_stack *stack);
void		stack_rotate(t_stack *stack);
void		stack_reverse_rotate(t_stack *stack);
void		pa(t_stack *a, t_stack *b, t_stats *stats);
void		pb(t_stack *a, t_stack *b, t_stats *stats);
void		sa(t_stack *a, t_stats *stats);
void		sb(t_stack *b, t_stats *stats);
void		ss(t_stack *a, t_stack *b, t_stats *stats);
void		ra(t_stack *a, t_stats *stats);
void		rb(t_stack *b, t_stats *stats);
void		rr(t_stack *a, t_stack *b, t_stats *stats);
void		rra(t_stack *a, t_stats *stats);
void		rrb(t_stack *b, t_stats *stats);
void		rrr(t_stack *a, t_stack *b, t_stats *stats);
int			stack_append(t_stack *stack, int value);
void		stack_clear(t_stack *stack);
int			stack_contains(const t_stack *stack, int value);
int			build_stack(t_stack *a, int argc, char **argv, int index);
int			parse_options(const char *str, t_options *options);
int			parse_int(const char *str, int *result);
double		compute_disorder(const t_stack *a);
size_t		stack_find_min_offset_from_start(const t_stack *a);
void		stack_push_min(t_stack *a, t_stack *b, t_stats *stats);
void		sort_simple_min_extraction(t_stack *a, t_stack *b, t_stats *stats);
void		rank_stack(t_stack *a);
size_t		calculate_chunk_width(size_t size);
void		push_chunks(t_stack *a, t_stack *b, size_t width, t_stats *stats);
size_t		stack_find_max_offset_in_chunk(const t_stack *b, size_t remaining_in_chunk);
void		stack_return_chunk_max(t_stack *a, t_stack *b, size_t remaining_in_chunk, t_stats *stats);
void		return_chunks(t_stack *a, t_stack *b, size_t width, t_stats *stats);
void		sort_medium_chunk_based(t_stack *a, t_stack *b, t_stats *stats);
void		push_zero_bit_rotate_one_bit(t_stack *a, t_stack *b, size_t bit_index, t_stats *stats);
void		return_all_nodes(t_stack *a, t_stack *b, t_stats *stats);
void		sort_complex_radix_lsd(t_stack *a, t_stack *b, t_stats *stats);

#endif
