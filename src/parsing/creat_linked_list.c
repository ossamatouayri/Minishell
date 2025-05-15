/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   creat_linked_list.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ostouayr <ostouayr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/07 14:28:24 by ostouayr          #+#    #+#             */
/*   Updated: 2025/05/15 18:38:21 by ostouayr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

void creat_linked_list(t_cmdl **cmds, char **cmd_args, char *line)
{
	int i;
	char **arr;
	t_cmdl *node;
	int len;

	i = 0;
	len = count_words(line ,"&|<>()");
	while (i < len)
	{
		arr = ft_split_with_quotes(cmd_args[i], ' ');
		if (*arr)
		{
			node = ft_lstnew(arr);
			ft_lstadd_back(cmds, node);
		}
		i++;
	}
}

void recreat_linked_list(t_cmdl **cmds,char *line,  char **cmd_args)
{
	int i;
	char **arr;
	t_cmdl *node;
	t_cmdl *tmp;
	int len;

	i = 0;
	*cmds = NULL;
	len = count_words(line , "&|<>()");
	while (i < len)
	{
		arr = ft_split_with_quotes(cmd_args[i], ' ');
		if (*arr)
		{
			if (i && check_redirections(cmd_args[i - 1]))
				node = ft_lstnew_newlst(arr + 1, cmd_args[i]);
			else
				node = ft_lstnew_newlst(arr, ".");
			if (check_redirections(*arr))
			{
				arr = ft_split_with_quotes(cmd_args[i + 1], ' ');
				tmp = ft_lstnew_newlst(arr, cmd_args[i]);
				ft_lstadd_back(&node, tmp);
			}
			ft_lstadd_back(cmds, node);
		}
		i++;
	}
	transform_linked_list(cmds);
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
	save = NULL;
	while (node)
	{
		if (node->next && save && node->type == e_file
			&& (node->next->type == e_cmd || node->next->type == e_builtin))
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
