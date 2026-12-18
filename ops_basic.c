/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ops_basic.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: enoguman <enoguman@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 14:32:07 by username          #+#    #+#             */
/*   Updated: 2026/12/18 21:28:47 by enoguman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	stack_push(t_stack *dst, t_stack *src)
{
	t_node	*temp;

	if (src->size == 0)
		return ;
	temp = src->head;
	src->head = src->head->next;
	src->size--;
	if (src->size == 0)
		src->tail = NULL;
	temp->next = dst->head;
	dst->head = temp;
	if (dst->size == 0)
		dst->tail = temp;
	dst->size++;
}

void	stack_swap(t_stack *stack)
{
	t_node	*first;
	t_node	*second;

	if (stack->size < 2)
		return ;
	if (stack->size == 2)
		stack->tail = stack->head;
	first = stack->head;
	second = stack->head->next;
	first->next = second->next;
	stack->head = second;
	stack->head->next = first;
}

void	stack_rotate(t_stack *stack)
{
	t_node	*second;

	if (stack->size < 2)
		return ;
	second = stack->head->next;
	stack->tail->next = stack->head;
	stack->tail = stack->head;
	stack->tail->next = NULL;
	stack->head = second;
}

void	stack_reverse_rotate(t_stack *stack)
{
	t_node	*current;
	t_node	*last;

	if (stack->size < 2)
		return ;
	current = stack->head;
	while (current->next->next != NULL)
		current = current->next;
	last = current->next;
	current->next = NULL;
	stack->tail = current;
	last->next = stack->head;
	stack->head = last;
}
