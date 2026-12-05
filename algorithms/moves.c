/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   moves.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hael-ans <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 15:55:01 by hael-ans          #+#    #+#             */
/*   Updated: 2026/12/05 15:55:03 by hael-ans         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

void	execute_rotations(t_list *stack_a, t_list *stack_b, t_node *cheapest,
			size_t ops[RRR + 1])
{
	while (cheapest->cost_a > 0 && cheapest->cost_b > 0)
	{
		rotate_rr(stack_a, stack_b, ops);
		cheapest->cost_a--;
		cheapest->cost_b--;
	}
	while (cheapest->cost_a < 0 && cheapest->cost_b < 0)
	{
		rotate_rrr(stack_a, stack_b, ops);
		cheapest->cost_a++;
		cheapest->cost_b++;
	}
}

void	execute_moves(t_list *stack_a, t_list *stack_b, t_node *cheapest,
			size_t ops[RRR + 1])
{
	execute_rotations(stack_a, stack_b, cheapest, ops);
	rotate_num(cheapest->cost_a, stack_a, 'a', ops);
	rotate_num(cheapest->cost_b, stack_b, 'b', ops);
	push_pb(stack_b, stack_a, ops);
}

void	execute_moves_b(t_list *stack_a, t_list *stack_b, t_node *cheapest,
			size_t ops[RRR + 1])
{
	execute_rotations(stack_a, stack_b, cheapest, ops);
	rotate_num(cheapest->cost_a, stack_a, 'a', ops);
	rotate_num(cheapest->cost_b, stack_b, 'b', ops);
	push_pa(stack_b, stack_a, ops);
}
