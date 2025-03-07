/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blessed <blessed@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/07 00:05:22 by ostouayr          #+#    #+#             */
/*   Updated: 2025/03/07 15:36:26 by blessed          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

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
		free(line);
		ft_free_matrix(cmd_args);
	}
	return (0);
}
