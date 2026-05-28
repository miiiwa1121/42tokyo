/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtsubasa <mtsubasa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/03 15:00:02 by mtsubasa          #+#    #+#             */
/*   Updated: 2025/07/04 20:59:55 by mtsubasa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	get_target_from_b(t_stack *stack_b, int data)
{
	t_node	*temp;
	int		target;
	int		b_max_data;
	int		b_min_data;
	int		stack_b_size;

	temp = stack_b->top;
	b_max_data = get_max_data(stack_b);
	b_min_data = get_min_data(stack_b);
	stack_b_size = get_stack_size (stack_b);
	if (data > b_max_data || data < b_min_data)
		return (b_max_data);
	target = b_min_data;
	while (stack_b_size > 0)
	{
		if (temp->data < data && temp->data > target)
			target = temp->data;
		temp = temp->next;
		stack_b_size--;
	}
	return (target);
}

int	get_target_from_a(t_stack *stack_a, int data)
{
	t_node	*temp;
	int		target;
	int		a_max_data;
	int		a_min_data;
	int		stack_a_size;

	temp = stack_a->top;
	a_max_data = get_max_data(stack_a);
	a_min_data = get_min_data(stack_a);
	stack_a_size = get_stack_size (stack_a);
	if (data > a_max_data)
		return (a_min_data);
	if (data < a_min_data)
		return (a_min_data);
	target = a_max_data;
	while (stack_a_size > 0)
	{
		if (temp->data > data && temp->data < target)
			target = temp->data;
		temp = temp->next;
		stack_a_size--;
	}
	return (target);
}

void	rotate_to_min_at_top(t_stack *stack)
{
	int	min;
	int	min_index;
	int	len;

	min = get_min_data(stack);
	min_index = get_index_from_data(stack, min);
	len = get_stack_size (stack);
	if (min_index <= len / 2)
	{
		while (stack->top->data != min)
			ra(stack);
	}
	else
	{
		while (stack->top->data != min)
			rra(stack);
	}
}

bool	sort(t_stack *stack_a, t_stack *stack_b)
{
	t_command	*optimal_command;

	if (!pb(stack_a, stack_b))
		return (false);
	if (!pb(stack_a, stack_b))
		return (false);
	while (get_stack_size (stack_a) > 3)
	{
		both_stack_index_init(stack_a, stack_b);
		optimal_command = search_optimal_command_push_to_b(stack_a, stack_b);
		do_command(*optimal_command, stack_a, stack_b);
		if (!pb(stack_a, stack_b))
			return (false);
	}
	sort_len_3(stack_a);
	while (get_stack_size (stack_b) > 0)
	{
		both_stack_index_init(stack_a, stack_b);
		optimal_command = search_optimal_command_push_to_a(stack_a, stack_b);
		do_command(*optimal_command, stack_a, stack_b);
		if (!pa(stack_a, stack_b))
			return (false);
	}
	rotate_to_min_at_top(stack_a);
	return (true);
}
