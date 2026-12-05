/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_len_hex.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anarbia <anarbia@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/02 21:15:30 by hael-ans          #+#    #+#             */
/*   Updated: 2026/12/05 16:03:37 by hael-ans         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "../push_swap.h"

unsigned long long	ft_len_hex(unsigned long long hex)
{
	unsigned long long	count;
	unsigned long long	save_hex;

	count = 1;
	save_hex = hex;
	while (save_hex >= 16)
	{
		save_hex /= 16;
		count *= 16;
	}
	return (count);
}
