/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils7.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ostouayr <ostouayr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/07 14:28:24 by ostouayr          #+#    #+#             */
/*   Updated: 2025/05/08 21:43:54 by ostouayr         ###   ########.fr       */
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

int is_operator_for_options(char *cmd)
{
	if (!cmd)
		return (0);
	if (!ft_strncmp(cmd, "&&", 3) || !ft_strncmp(cmd, "||", 3))
		return (1);
	return (0);
}

void transform_linked_list(t_cmdl **cmds)
{
	t_cmdl **node;
	t_cmdl *tmp;

	node = cmds;
	while (*node)
	{
		if (check_redirections((*node)->next->content[0]))
			tmp = *node;
		if (check_redirections((*node)->content[0]) && !check_redirections((*node)->next->next->content[0]))
		{
			tmp->content = add_to_array(tmp->content, (*node)->next->next->content);
			(*node)->next = (*node)->next->next;

		}
	}
}
