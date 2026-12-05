/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   targets.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hael-ans <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 15:55:50 by hael-ans          #+#    #+#             */
/*   Updated: 2026/12/05 16:02:41 by hael-ans         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "../push_swap.h"

t_node	*find_cheapest(t_list *list)
{
	t_node	*cur;
	t_node	*best;

	best = list->head;
	cur = list->head;
	while (cur)
	{
		if (cur->total_cost < best->total_cost)
			best = cur;
		cur = cur->next;
	}
	return (best);
}

t_node	*find_next_bigger(t_list *stack_a, int num)
{
	t_node	*cur;
	t_node	*best;

	best = NULL;
	cur = stack_a->head;
	while (cur)
	{
		if (cur->num > num && (!best || cur->num < best->num))
			best = cur;
		cur = cur->next;
	}
	return (best);
}

t_node	*find_next_smaller(t_list *stack_b, int num)
{
	t_node	*cur;
	t_node	*best;

	best = NULL;
	cur = stack_b->head;
	while (cur)
	{
		if (cur->num < num && (!best || cur->num > best->num))
			best = cur;
		cur = cur->next;
	}
	return (best);
}

void	find_target(t_list *stack_a, t_list *stack_b)
{
	t_node	*cur;
	t_node	*target;

	cur = stack_a->head;
	while (cur)
	{
		target = find_next_smaller(stack_b, cur->num);
		if (!target)
			target = find_max_node(stack_b);
		cur->target_index = target->index;
		cur = cur->next;
	}
}

void	find_target_b_to_a(t_list *stack_b, t_list *stack_a)
{
	t_node	*cur;
	t_node	*target;

	cur = stack_b->head;
	while (cur)
	{
		target = find_next_bigger(stack_a, cur->num);
		if (!target)
			target = find_min_node(stack_a);
		cur->target_index = target->index;
		cur = cur->next;
	}
}
