/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtsubasa <mtsubasa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/03 14:39:52 by mtsubasa          #+#    #+#             */
/*   Updated: 2025/07/05 19:35:54 by mtsubasa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static bool	has_duplicates(int *array, int len, int data)
{
	int	index;

	index = 0;
	while (index < len)
	{
		if (array[index] == data)
			return (true);
		index++;
	}
	return (false);
}

int	initialize_stack_from_array(int arg_count, t_stack *stack_a, int *data)
{
	int	index;

	index = 0;
	while (index < arg_count)
	{
		if (!push(stack_a, data[arg_count - index - 1]))
		{
			free_stack(stack_a);
			free(data);
			error_print_exit();
		}
		index++;
	}
	return (0);
}

static void	parse_arguments_to_array(int arg_count, char **av, int *data)
{
	int	parsed_value;
	int	index;

	index = 0;
	while (index < arg_count)
	{
		if (!push_swap_atoi(av[index], &parsed_value)
			|| has_duplicates(data, index, parsed_value))
		{
			free(data);
			free_split_args(av);
			error_print_exit();
		}
		data[index] = parsed_value;
		index++;
	}
}

static void	run_push_swap(int len_data, char **args)
{
	t_stack	stack_a;
	t_stack	stack_b;
	int		*data;

	data = malloc(sizeof(int) * len_data);
	if (data == NULL)
		error_print_exit();
	parse_arguments_to_array(len_data, args, data);
	stack_init(&stack_a, &stack_b);
	initialize_stack_from_array(len_data, &stack_a, data);
	free(data);
	if (len_data > 1)
		push_swap(len_data, &stack_a, &stack_b);
	free_stack(&stack_a);
	free_stack(&stack_b);
}

int	main(int ac, char **av)
{
	int		arg_count;
	char	**args;

	if (ac <= 1)
		return (0);
	args = prepare_args(ac, av, &arg_count);
	if (!args || arg_count == 0)
	{
		if (ac == 2)
			free_split_args(args);
		return (0);
	}
	run_push_swap(arg_count, args);
	if (ac == 2)
		free_split_args(args);
	return (0);
}
