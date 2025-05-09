/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils1.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aabouriz <aabouriz@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/14 18:05:46 by ostouayr          #+#    #+#             */
/*   Updated: 2025/05/09 19:58:05 by aabouriz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

// void	handdle_builtins(char **cmd_args)
// {
// 	if (ft_strncmp(cmd_args[0], "pwd", 4) == EQUAL)
// 		b_pwd();
// 	if (ft_strncmp(cmd_args[0], "exit", 5) == EQUAL)
// 	{
// 		if (cmd_args[1] != NULL)
// 			b_exit(TRUE, ft_atoi(cmd_args[1]));
// 		else
// 			b_exit(FALSE, 0);
// 	}
// }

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
int check_redirections(char *content)
{
	if (!content)
		return (0);
	if (!ft_strncmp(content, ">", 2) || !ft_strncmp(content, ">>", 3) ||
		!ft_strncmp(content, "<", 2) || !ft_strncmp(content, "<<", 3))
		return (1);
	return (0);
}
// char *ft_join_all(char **arr)
// {
// 	int i;
// 	char *join;

// 	i = 0;
// 	while (arr[i])
// 	{
// 		join = ft_strjoin(join, arr[i]);
// 		if (arr[i + 1])
// 			join = ft_strjoin(join " ");
// 		i++;
// 	}
// 	return (join);
// }
// void join_command_components(char **cmds)
// {

// }
void recreat_linked_list(t_cmdl **cmds,char *line,  char **cmd_args)
{
	int i;
	char **arr;
	// char *join_all;
	t_cmdl *node;
	t_cmdl *tmp;
	int len;

	i = 0;
	//ft_lstclear(cmds, ft_free_matrix); // shall be removed and replaced by cmds = NULL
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
