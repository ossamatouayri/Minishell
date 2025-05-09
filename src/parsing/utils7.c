/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils7.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aabouriz <aabouriz@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/07 14:28:24 by ostouayr          #+#    #+#             */
/*   Updated: 2025/05/09 19:35:42 by aabouriz         ###   ########.fr       */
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
		join = ft_malloc(len);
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

int count_array_length(char **arr)
{
	int i;

	i = 0;
	while (arr[i])
		i++;
	return (i);
}

char **join_array(char **cmd, char **options)
{
	char **command;
	int i;
	int size1;
	int j;
	int size2;

	size1 = count_array_length(cmd);
	size2 = count_array_length(options);
	command = ft_malloc((size1 + size2 + 1) * sizeof(char *));
	if (!command)
		return (NULL);
	i = 0;
	while (i < size1)
	{
		command[i] = cmd[i];
		i++;
	}
	j = 0;
	while (j < size2)
	{
		command[i] = options[j];
		j++;
		i++;
	}
	command[i] =  NULL;
	return (command);
}
void transform_linked_list(t_cmdl **cmds)
{
	t_cmdl *node;
	t_cmdl *tmp;
	t_cmdl *save;

	node = *cmds;
	while (node)
	{
		if (node->next && node->type == e_file && (node->next->type == e_cmd || node->next->type == e_builtin))
		{
			tmp = node->next;
			save->content = join_array(save->content, tmp->content);
			node->next = tmp->next;
			// free(tmp);
		}
		else if (node->next && (node->type == e_cmd || node->type == e_builtin) && node->next->type == e_redirect)
		{
			save = node;
		}
		node = node->next;
	}
}
