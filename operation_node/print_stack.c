/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_stack.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hael-ans <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 14:43:05 by hael-ans          #+#    #+#             */
/*   Updated: 2026/11/29 00:12:48 by hael-ans         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "../main/push_swap.h"

void	print_stack(lst_node *a, lst_node *b)
{
	ft_printf(1, "-----------------\n");
	ft_printf(1, "STACK_A | STACK_B\n");
	ft_printf(1, "-----------------\n");
	while (a || b)
	{
		if (a)
		{
			ft_printf(1, "%d", a->content);
			a = a->next;
		}
		ft_printf(1, "\t   ");
		if (b)
		{
			ft_printf(1, "%d", b->content);
			b = b->next;
		}
		ft_printf(1, "\n");
	}
}
