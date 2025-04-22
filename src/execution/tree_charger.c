/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tree_charger.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aabouriz <aabouriz@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/07 00:05:22 by ostouayr          #+#    #+#             */
/*   Updated: 2025/04/19 18:34:00 by aabouriz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	tree_charger(t_ex_tree **tree, t_cmdl *cmds)
{
	t_cmdl	*iter;
	t_cmdl	*node;
	int		b_counter;

	iter = cmds;
	t_cmdl = NULL;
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
