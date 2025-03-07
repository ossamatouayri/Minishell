/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blessed <blessed@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/07 00:05:22 by ostouayr          #+#    #+#             */
/*   Updated: 2025/03/07 17:57:56 by blessed          ###   ########.fr       */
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

int	main(int ac, char **av, char **envp)
{
	char	*line;
	char	**cmd_args;
	t_list	*list;

	(void)ac;
	(void)av;
	(void)envp;
	(void)list;
	while (1)
	{
		line = readline("minishell> ");
		if (!line)
		{
			rl_clear_history(); // clear the history
			exit(EXIT_SUCCESS);
		}
		add_history(line);// will make you able to navegate the previous cmds through up and down arrows
		cmd_args = ft_split(line, ' ');
		handdle_builtins(cmd_args);
		free(line);
		ft_free_matrix(cmd_args);
	}
	return (0);
}
