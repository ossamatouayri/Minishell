/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   f_expand_commands.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ostouayr <ostouayr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/19 16:10:17 by ostouayr          #+#    #+#             */
/*   Updated: 2025/06/19 17:42:56 by ostouayr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

void	f_expand_commands(t_cmdl **cmds, t_envp *envlst)
{
	t_cmdl	*node;

	node = *cmds;
	while (node)
	{
		if (!ft_strcmp(node->content[0], "<<"))
			node = node->next;
		else if (search_for_dollar(node->content))
		{
			node->content = expand_values(node->content, envlst);
			if (!check_quotes(node->content))
			{
				if (node->type == e_builtin || node->builtin_type == e_export)
					node->content = echeck_for_spliting(node->content);
				else
					node->content = check_for_spliting(node->content);
			}
		}
		node = node->next;
	}
}
