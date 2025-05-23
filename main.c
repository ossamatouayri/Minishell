/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blessed <blessed@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/19 23:19:12 by blessed           #+#    #+#             */
/*   Updated: 2025/05/23 13:13:11 by blessed          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_gob	g_ob;

int	main(int ac, char **av, char **envp)
{
	char		*line;
	char		**cmd_args;
	t_cmdl		*cmds;
	// t_tree	*tree;
	t_pid		*pids;

	(void)ac;
	(void)av;

	cmds = NULL;
	g_ob.envlst = NULL;
	creat_env(envp, &g_ob.envlst);
	while (1)
	{
		line = readline("minishell$ ");
		if (!line)
		{
			rl_clear_history();
			ft_putendl_fd ("exit", 1);
			ft_lstclear_heap (&g_ob.heap);
			ft_lstclear_env (&g_ob.envlst);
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
				//expand_commands(&cmds);
				creat_her_docs(&cmds);
				//expand_wildcard(&cmds);
				// t_cmdl *node = cmds;
				// while (node)
				// {
				// 	if (node->token_type == e_heredoc)
				// 	{
				// 		char buff[100];
				// 		read(node->fd,buff, 100);
				// 		printf("buff is :%s\n", buff);
				// 	}
				// 	// int i = 0;
				// 	// while (node->content[i])
				// 	// {
				// 	// 	printf("|%s|", node->content[i]);
				// 	// 	i++;
				// 	// }
				// 	// printf("\n");
				// 	node = node->next;
				// }
				t_tree	*tree;
				tree = set_cmdl_in_tree(cmds);
				pids = NULL;
				execute(tree, &pids);
				ft_lstwait_pid(pids, &g_ob.exit_statu);
				g_ob.exit_statu = WEXITSTATUS (g_ob.exit_statu);
			}
		}
		free(line);
		ft_lstclear_heap (&g_ob.heap);
	}
}
