/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aabouriz <aabouriz@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/07 00:05:22 by ostouayr          #+#    #+#             */
/*   Updated: 2025/03/10 20:00:02 by aabouriz         ###   ########.fr       */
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
	(void)ac;
	(void)av;
	(void)envp;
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
			int i = 0;
			while (i < count_words(line , "&|<>()"))
			{
				printf("-%s-\n",cmd_args[i]); // this for debug if it store in the 2d array
				i++;
			}
		}

		// handdle_builtins(cmds->content);
		free(line);
		// ft_free_matrix(cmds->content);
	}
	return (0);
}
