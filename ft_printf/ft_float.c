/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_float.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anarbia <anarbia@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 15:29:24 by hael-ans          #+#    #+#             */
/*   Updated: 2026/12/05 16:03:29 by hael-ans         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "../push_swap.h"

int	ft_float(int fd, float number)
{
	int	scaled;
	int	integer;
	int	fraction;

	scaled = (int)(number * 100);
	integer = scaled / 100;
	fraction = scaled % 100;
	ft_putnbr(fd, integer);
	ft_putchar(fd, '.');
	if (fraction < 10)
		ft_putchar(fd, '0');
	ft_putnbr(fd, fraction);
	ft_putchar(fd, '%');
	return (1);
}
