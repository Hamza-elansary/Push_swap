/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_duplicate.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anarbia <anarbia@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 16:58:39 by hael-ans          #+#    #+#             */
/*   Updated: 2026/12/05 15:47:12 by anarbia          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


int	check_duplicate(t_list *lst)
{
	t_node	*save_node_i;
	t_node	*save_node_j;

	if (!lst)
		return (-1);
	save_node_i = lst->head;
	while (save_node_i)
	{
		save_node_j = save_node_i->next;
		while (save_node_j)
		{
			if (save_node_i->num == save_node_j->num)
				return (-1);
			save_node_j = save_node_j->next;
		}
		save_node_i = save_node_i->next;
	}
	return (0);
}
