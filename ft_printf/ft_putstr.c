/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putstr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anarbia <anarbia@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/02 21:36:17 by hael-ans          #+#    #+#             */
/*   Updated: 2026/12/05 16:05:01 by hael-ans         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "../push_swap.h"

int	ft_putstr(int fd, char *str)
{
	size_t		i;
	int			sing;

	i = 0;
	if (!str)
	{
		str = "(null)";
	}
	while (str[i])
	{
		sing = ft_putchar(fd, str[i]);
		if (sing == -1)
			return (-1);
		i++;
	}
	return (i);
}
