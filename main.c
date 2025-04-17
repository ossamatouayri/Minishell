/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ostouayr <ostouayr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/07 00:05:22 by ostouayr          #+#    #+#             */
/*   Updated: 2025/04/17 13:16:30 by ostouayr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_global_ob	global_ob;

int	main(int ac, char **av, char **envp)
{
	char	*line;
	char	**cmd_args;
	t_cmdl *cmds;
	(void)ac;
	(void)av;
	(void)envp;

	cmds = NULL;
	global_ob.list_envs = NULL;
	creat_env(envp, &global_ob.list_envs);
	while (global_ob.list_envs->next)
	{
		printf("%s\n", global_ob.list_envs->key);
		global_ob.list_envs = global_ob.list_envs->next;
	}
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
			if (cmds && check_syntax_error(&cmds))
			{
				printf("work\n");
			}
		}
		// handdle_builtins(cmds->content);
		free(line);
		ft_lstclear(&cmds, ft_free_matrix);
		// ft_free_matrix(cmds->content);
	}
	return (0);
}
