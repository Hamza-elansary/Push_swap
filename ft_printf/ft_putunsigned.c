/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putunsigned.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anarbia <anarbia@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/04 09:33:51 by hael-ans          #+#    #+#             */
/*   Updated: 2026/12/05 16:05:10 by hael-ans         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "../push_swap.h"

int	ft_putunsigned(int fd, unsigned int nbr)
{
	unsigned int	count;
	int				sing;

	sing = 0;
	count = ft_len_int(nbr);
	while (count > 0)
	{
		if (ft_putchar(fd, nbr / count + 48) == -1)
			return (-1);
		nbr %= count;
		count /= 10;
		sing++;
	}
	return (sing);
}
