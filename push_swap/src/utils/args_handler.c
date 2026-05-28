/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   args_handler.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtsubasa <mtsubasa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/05 16:29:14 by mtsubasa          #+#    #+#             */
/*   Updated: 2025/07/05 16:42:19 by mtsubasa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	count_split_args(char **split_array)
{
	int	i;

	i = 0;
	if (!split_array)
		return (0);
	while (split_array[i])
		i++;
	return (i);
}

void	free_split_args(char **args)
{
	int	i;

	if (!args)
		return ;
	i = 0;
	while (args[i])
	{
		free(args[i]);
		i++;
	}
	free(args);
}

char	**prepare_args(int ac, char **av, int *arg_count)
{
	char	**args;

	if (ac == 2)
	{
		args = ft_split(av[1], ' ');
		*arg_count = count_split_args(args);
		return (args);
	}
	else
	{
		*arg_count = ac - 1;
		return (av + 1);
	}
}
