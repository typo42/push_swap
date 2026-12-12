#include "push_swap.h"

static void    print_disorder(double disorder)
{
    double  percentage;
    int     scaled_percentage;
    int     whole;
    int     fraction;

    percentage = disorder * 100;
    scaled_percentage = (int)(percentage * 100 + 0.5);
    whole = scaled_percentage / 100;
    fraction = scaled_percentage % 100;
    ft_putstr_fd("disorder: ", 2);
    ft_putnbr_fd(whole, 2);
    ft_putchar_fd('.', 2);
    if (fraction < 10)
        ft_putchar_fd('0', 2);
    ft_putnbr_fd(fraction, 2);
    ft_putchar_fd('%', 2);
    ft_putchar_fd('\n', 2);
}

static void    print_strategy(t_strategy requested_strategy, t_strategy effective_strategy)
{
    ft_putstr_fd("strategy: ", 2);
    if (requested_strategy == ADAPTIVE)
        ft_putstr_fd("Adaptive / ", 2);
    if (effective_strategy == SIMPLE)
        ft_putstr_fd("Simple - O(n²)", 2);
    else if (effective_strategy == MEDIUM)
        ft_putstr_fd("Medium - O(n√n)", 2);
    else
        ft_putstr_fd("Complex - O(n log n)", 2);
    ft_putchar_fd('\n', 2);
}

static void print_counter(char *operation, size_t count)
{
    ft_putstr_fd(operation, 2);
    ft_putstr_fd(": ", 2);
    ps_putsize_fd(count, 2);
    ft_putchar_fd('\n', 2);
}

static void    print_count(const t_stats *stats)
{
    size_t  total_ops;

    total_ops = stats->pa + stats->pb + stats->sa + stats->sb + stats->ss 
        + stats->ra + stats->rb + stats->rr + stats->rra + stats->rrb + stats->rrr;
    ft_putstr_fd("total_ops: ", 2);
    ps_putsize_fd(total_ops, 2);
    ft_putchar_fd('\n', 2);
    print_counter("pa", stats->pa);
    print_counter("pb", stats->pb);
    print_counter("sa", stats->sa);
    print_counter("sb", stats->sb);
    print_counter("ss", stats->ss);
    print_counter("ra", stats->ra);
    print_counter("rb", stats->rb);
    print_counter("rr", stats->rr);
    print_counter("rra", stats->rra);
    print_counter("rrb", stats->rrb);
    print_counter("rrr", stats->rrr);
}

void    report_benchmark(double disorder, t_strategy requested_strategy, t_strategy effective_strategy, const t_stats *stats)
{
    print_disorder(disorder);
    print_strategy(requested_strategy, effective_strategy);
    print_count(stats);
}