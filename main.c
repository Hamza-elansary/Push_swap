/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: login1 <login1@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/07 12:00:00 by login1            #+#    #+#             */
/*   Updated: 2026/12/03 17:26:01 by hael-ans         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	main(int argc, char **argv)
{
	t_list	stack_a;
	t_list	stack_b;
	int		flags[BENCH_IDX + 1];

	if (argc < 2)
		return (0);
	ft_bzero(&stack_a, sizeof(t_list));
	ft_bzero(&stack_b, sizeof(t_list));
	ft_bzero(flags, sizeof(flags));
	if (parse_input(argc, argv, &stack_a, flags) < 0)
	{
		ft_lstclear(&stack_a);
		ft_printf(2, "Error\n");
		return (1);
	}
	if (check_duplicate(&stack_a) == -1)
	{
		ft_lstclear(&stack_a);
		ft_printf(2, "Error\n");
		return (1);
	}
	if (stack_a.size > 0)
		print_algorithm(&stack_a, &stack_b, flags);
	ft_lstclear(&stack_a);
	ft_lstclear(&stack_b);
	return (0);
} 
