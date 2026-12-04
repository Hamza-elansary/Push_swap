/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hael-ans <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 17:29:02 by hael-ans          #+#    #+#             */
/*   Updated: 2026/12/03 16:52:53 by hael-ans         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "../push_swap.h"

size_t count_ops(size_t ops[RRR+1])
{
	size_t count;
	size_t i;

	count = 0;
	i = 0;
	while (i <= RRR)
	{
		count += ops[i];
		i++;
	}
	return (count);
}


void	print_bench(int flags[BENCH_IDX + 1], float disorder,
		size_t ops[RRR + 1])
{
	char	*flag[4] = {"Simple", "Medium", "Complex", "Adaptive"};
	char	*strategy[3] = {"O(n²)","O(n√n)","O(n log n)"};
	int		strate;
	int		i;

	strate = 0;
	i = 0;
	count_ops(ops);
	if (flags[SIMPLE_IDX])
		i = 0, strate = 0;
	else if (flags[MEDIUM_IDX])
		i = 1, strate = 1;
	else if (flags[COMPLEX_IDX])
		i = 2, strate = 2;
	else
	{
		i = 3;
		if (disorder < 20.0f)
			strate = 0;
		else if (disorder < 50.0f)
			strate = 1;
		else
			strate = 2;
	}
	ft_printf(2, "[bench] disorder  :\t%f\n", disorder);
	ft_printf(2, "[bench] strategy  :\t%s / %s\n", flag[i], strategy[strate]);
	ft_printf(2, "[bench] total_ops :\t%d\n", (int)count_ops(ops));
	ft_printf(2, "[bench] sa : %d sb : %d ss : %d pa : %d pb : %d\n",(int)ops[0], (int)ops[1], (int)ops[2], (int)ops[3], (int)ops[4]);
	ft_printf(2, "[bench] ra : %d rb : %d rr : %d rra : %d rrb : %d rrr : %d\n",(int)ops[5], (int)ops[6], (int)ops[7], (int)ops[8], (int)ops[9], (int)ops[10]);
}

