/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   f_expand_commands.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ostouayr <ostouayr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/19 16:10:17 by ostouayr          #+#    #+#             */
/*   Updated: 2025/06/19 16:11:38 by ostouayr         ###   ########.fr       */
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
				node->content = check_for_spliting(node->content);
		}
		node = node->next;
	}
}
