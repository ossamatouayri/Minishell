/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tree_charger.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blessed <blessed@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/07 00:05:22 by ostouayr          #+#    #+#             */
/*   Updated: 2025/04/23 14:54:16 by blessed          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

void	tree_charger(t_ex_tree **tree, t_cmdl *cmds)
{
	t_cmdl	*iter;
	t_cmdl	*node;
	int		b_counter;

	iter = cmds;
	node = NULL;
	b_counter = 0;
	while (iter)
	{
		if (!ft_strncmp(iter->content[0], "(", 2))
			b_counter++;
		if (!ft_strncmp(iter->content[0], ")", 2))
			b_counter--;
		if (!b_counter && (!ft_strncmp(iter->content[0], "||", 3) || !ft_strncmp(iter->content[0], "&&", 3)))
			node = iter;
		iter = iter->next;
	}

}
