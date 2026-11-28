/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_input.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hael-ans <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 15:40:27 by hael-ans          #+#    #+#             */
/*   Updated: 2026/11/28 20:28:50 by hael-ans         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "push_swap.h"

int check_flags(char **str, int *bench)
{
	int	i;
	int res;
	int count;

	count = 0;
	i= 1;
	res = 8;
	while (str[i])
	{
		if (ft_comp(str[i], "--simple") == 1)
			res = 1, count++;
		else if (ft_comp(str[i], "--medium") == 1)
			res = 2, count++;
		else if (ft_comp(str[i] , "--complex") ==  1)
			res = 4, count++;
		else if (ft_comp(str[i], "--adaptive") == 1)
			res = 8, count++;
		else if (ft_comp(str[i], "--bench") == 1)
			*bench = 16;
		i++;
	}
	if (count > 1)
		return 0;
	return (res);
}
int	check_input(int argc, char **str, lst_node **stack_a, int *flag_bench)
{
	if (ft_strtrim(argc,  str, stack_a) == 0)
		return 0;
	if (check_duplicate(*stack_a) == 0)
		return 0;
	return (check_flags(str, flag_bench));
}
