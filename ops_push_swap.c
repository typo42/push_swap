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

void    sa(t_stack *a, t_stats *stats)
{
    stack_swap(a);
    stats->sa++;
    write(1, "sa\n", 3); 
}

void    sb(t_stack *b, t_stats *stats)
{
    stack_swap(b);
    stats->sb++;
    write(1, "sb\n", 3); 
}

void    ss(t_stack *a, t_stack *b, t_stats *stats)
{
    stack_swap(a);
    stack_swap(b);
    stats->ss++;
    write(1, "ss\n", 3);
}
