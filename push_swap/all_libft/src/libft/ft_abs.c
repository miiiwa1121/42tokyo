/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_abs.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtsubasa <mtsubasa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/28 17:41:24 by mtsubasa          #+#    #+#             */
/*   Updated: 2025/06/28 17:49:48 by mtsubasa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include <limits.h>

int	ft_abs(int nbr)
{
	if (nbr == INT_MIN)
		return (0);
	if (nbr < 0)
		return (-nbr);
	return (nbr);
}
