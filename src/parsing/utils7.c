/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils7.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ostouayr <ostouayr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/07 14:28:24 by ostouayr          #+#    #+#             */
/*   Updated: 2025/05/07 14:28:40 by ostouayr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

void expand_values(char **content)
{
	int i;
	int len;
	char *join;

	i = 1;
	while (content[i])
	{
		len = len_to_dollar(content[i]);
		join = malloc(len);
		ft_strncpy(join, content[i], len);
		i++;
	}
}

void expands_commands(t_cmdl **cmds)
{
	t_cmdl *node;

	node = *cmds;
	while (node)
	{
		if (!ft_strncmp(node->content[0], "<<", 3))
			node = node->next;
		else if (check_expand(node->content))
		{
			expand_values(node->content);
		}
		node = node->next;
	}
}
