/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ostouayr <ostouayr@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/07 00:05:22 by ostouayr          #+#    #+#             */
/*   Updated: 2025/03/14 16:41:36 by ostouayr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

void	handdle_builtins(char **cmd_args)
{
	if (ft_strncmp(cmd_args[0], "pwd", 4) == EQUAL)
		b_pwd();
	if (ft_strncmp(cmd_args[0], "exit", 5) == EQUAL)
	{
		if (cmd_args[1] != NULL)
			b_exit(TRUE, ft_atoi(cmd_args[1]));
		else
			b_exit(FALSE, 0);
	}
}
void creat_linked_list(t_cmdl **list,char **cmd_args,  char *line)
{
	int i;
	char **arr;
	t_cmdl *node;

	i = 0;
	while (i < count_words(line , "&|<>()"))
	{
		arr = ft_split(cmd_args[i], ' '); // a add a linked list and then i split command by spaces so
		node = ft_lstnew(arr);
		ft_lstadd_back(list, node);
		i++;
	}
}

// int count_array_elements(char **array)
// {
// 	int i = 0;
// 	while ()
// }
int	main(int ac, char **av, char **envp)
{
	char	*line;
	char	**cmd_args;
	t_cmdl *cmds;
	(void)ac;
	(void)av;
	(void)envp;

	cmds = NULL;
	while (1)
	{
		line = readline("minishell$ ");
		if (!line)
		{
			rl_clear_history(); // clear the history
			exit(EXIT_SUCCESS);
		}
		add_history(line); // will make you able to navegate the previous cmds through up and down arrows
		cmd_args = split(line, "&|<>()"); // this function is used to split the line based on the operators
		if (cmd_args)
		{
			creat_linked_list(&cmds, cmd_args, line);
			while (cmds)
			{
				int j = 0;
				while (cmds->content[j])
				{
					printf("|%s|\n",cmds->content[j]); // this is for debug code
					j++;
				}
				cmds = cmds->next;
			}
		}
		// handdle_builtins(cmds->content);
		free(line);
		// ft_free_matrix(cmds->content);
	}
	return (0);
}
