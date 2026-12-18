/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: enoguman <enoguman@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/18 20:30:14 by username          #+#    #+#             */
/*   Updated: 2026/12/18 21:19:11 by enoguman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	stack_append(t_stack *stack, int value)
{
	t_node	*new;

	new = malloc(sizeof(t_node));
	if (new == NULL)
		return (0);
	new->value = value;
	new->next = NULL;
	if (stack->size == 0)
		stack->head = new;
	else
		stack->tail->next = new;
	stack->tail = new;
	stack->size++;
	return (1);
}

void	stack_clear(t_stack *stack)
{
	t_node	*current;
	t_node	*next;

	current = stack->head;
	while (current != NULL)
	{
		next = current->next;
		free(current);
		current = next;
	}
	stack->head = NULL;
	stack->tail = NULL;
	stack->size = 0;
}

static int	stack_contains(const t_stack *stack, int value)
{
	t_node	*current;

	current = stack->head;
	while (current != NULL)
	{
		if (current->value == value)
			return (1);
		current = current->next;
	}
	return (0);
}

int	build_stack(t_stack *a, int argc, char **argv, int index)
{
	int	value;

	while (index < argc)
	{
		if (!parse_int(argv[index], &value)
			|| stack_contains(a, value)
			|| !stack_append(a, value))
		{
			stack_clear(a);
			return (0);
		}
		index++;
	}
	return (1);
}

void	rank_stack(t_stack *a)
{
	t_node	*current;
	t_node	*other;
	size_t	rank;

	current = a->head;
	while (current)
	{
		rank = 0;
		other = a->head;
		while (other)
		{
			if (other->value < current->value)
				rank++;
			other = other->next;
		}
		current->rank = rank;
		current = current->next;
	}
}
