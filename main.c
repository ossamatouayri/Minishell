/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aabouriz <aabouriz@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/07 00:05:22 by ostouayr          #+#    #+#             */
/*   Updated: 2025/05/09 21:20:05 by aabouriz         ###   ########.fr       */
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
	while (1)
	{
		line = readline("minishell$ ");
		if (!line)
		{
			rl_clear_history();
			ft_putendl_fd ("exit", 1);
			ft_lstclear_heap (&global_ob.heap);
			ft_lstclear_env (&global_ob.list_envs);
			exit(EXIT_SUCCESS);
		}
		add_history(line);
		cmd_args = advanced_split(line, "&|<>()");
		if (cmd_args)
		{
			cmds = NULL;
			creat_linked_list(&cmds, cmd_args, line);
			if (cmds && check_syntax_error(&cmds, line))
			{
				recreat_linked_list(&cmds, line, cmd_args);
				t_cmdl *node = cmds;
				while (node)
				{
					int i = 0;
					while (node->content[i])
					{
						printf("-%s- %u", node->content[i], node->type);
						i++;
					}
					printf("\n");
					node = node->next;
				}
				// expands_commands(&cmds);
			}
		}
		t_ex_tree *tree;
		tree = set_cmdl_in_tree(cmds);
		execute(tree);
		// handdle_builtins(cmds->content);
		free(line);
		ft_lstclear_heap (&global_ob.heap);
		// ft_lstclear(&cmds, ft_free_matrix);
		// ft_free_matrix(cmds->content);
	}
	ft_lstclear_env (&global_ob.list_envs);
	return (0);
}
