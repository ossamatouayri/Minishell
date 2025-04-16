/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ostouayr <ostouayr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/07 00:05:22 by ostouayr          #+#    #+#             */
/*   Updated: 2025/04/16 18:53:01 by ostouayr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	main(int ac, char **av, char **envp)
{
	char	*line;
	char	**cmd_args;
	t_cmdl *cmds;
	t_envp *list_envs;
	(void)ac;
	(void)av;
	(void)envp;

	cmds = NULL;
	list_envs = NULL;
	creat_env(envp, &list_envs);
	printf("%s\n", list_envs->key);
	while (1)
	{
		line = readline("minishell$ ");
		if (!line)
		{
			rl_clear_history();
			exit(EXIT_SUCCESS);
		}
		add_history(line);
		if (!check_for_unclosed_quote(line))
			ft_putstr_fd("syntax error\n", 2);
		cmd_args = advanced_split(line, "&|<>()");
		if (cmd_args)
		{
			creat_linked_list(&cmds, cmd_args, line);
			t_cmdl *node = cmds;
			while (node)
			{
				int j = 0;
				while (node->content[j])
				{
					printf("-%s-\n", node->content[j]);
					j++;
				}
				node = node->next;
			}
			// if (cmds && check_syntax_error(&cmds))
			// {
			// 	printf("work\n");
			// }
		}
		// handdle_builtins(cmds->content);
		free(line);
		ft_lstclear(&cmds, ft_free_matrix);
		// ft_free_matrix(cmds->content);
	}
	return (0);
}
