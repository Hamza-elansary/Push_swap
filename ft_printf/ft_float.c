/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_float.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hael-ans <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 15:29:24 by hael-ans          #+#    #+#             */
/*   Updated: 2026/12/04 09:37:43 by hael-ans         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

/*int ft_float(int fd, float number)
{
	int value;
	value = (int)(number * 10000.0f + 0.5f);
	ft_putnbr(fd, value / 100);
	ft_putchar(fd, '.');
	if (value % 100 < 10)
		ft_putchar(fd, '0');
	ft_putnbr(fd, value % 100);
	ft_putchar(fd, '%');
	return 1;
return (1);
}
*/

int ft_float(int fd, float number){
	int value;

	value = (int)(number * 10000) / 10000;
	ft_putnbr(fd, value);
	value = (int)(number * 10000) % 10000;
	if(value >= '0' && value <= '9')
	{
	 	ft_putstr(fd, ".0");
		ft_putnbr(fd,value);
	}
	
		else
	{
	 	ft_putchar(fd, '.');
		ft_putnbr(fd, value);
	}
	 
	ft_putchar(fd, '%');
	return 1;
}
