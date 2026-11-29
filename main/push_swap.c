/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hael-ans <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 15:38:45 by hael-ans          #+#    #+#             */
/*   Updated: 2026/11/29 00:11:37 by hael-ans         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "push_swap.h"
int get_flags(int *ops_bench, int flags, lst_node **stack_a, lst_node **stack_b)
{
	int error;

	error = 0;
	if (flags == 1)
		error = selection(stack_a, stack_b);
	else if (flags == 2)
		error = ft_printf(1, "medium : OK\n");
	else if (flags == 4)
		error = ft_printf(1, "complex : OK\n");
	else if (flags == 8)
		error = ft_printf(1, "adaptive : OK\n");
	if (error == 0)
		return (0);
	if (*ops_bench == 16)
		if (bench(*stack_a, flags) == 0)
			return (0);
	return (1);
}

int 	push_swap(int argc, char **argv)
{
	lst_node	*stack_a;
	lst_node	*stack_b;
	int			ops_bench;
	int			flags;

	ops_bench = 0;
	stack_a = NULL;
	stack_b = NULL;
	flags = check_input(argc, argv, &stack_a, &ops_bench);
	if (flags == 0)
	{
		free_stack(&stack_a);
		return (0);
	}
	if (get_flags(&ops_bench,flags, &stack_a, &stack_b) == 0 )
	{
		free_stack(&stack_a);
		free_stack(&stack_b);
	}
	print_stack(stack_a,stack_b);
	free_stack(&stack_a);
	return (1);
}
