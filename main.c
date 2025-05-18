/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ostouayr <ostouayr@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/07 00:05:22 by ostouayr          #+#    #+#             */
/*   Updated: 2025/05/18 17:16:11 by ostouayr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_gob	gob;

int	main(int ac, char **av, char **envp)
{
	char		*line;
	char		**cmd_args;
	t_cmdl		*cmds;
	// t_ex_tree	*tree;
	t_pid		*pids;

	(void)ac;
	(void)av;

	cmds = NULL;
	gob.envlst = NULL;
	creat_env(envp, &gob.envlst);
	while (1)
	{
		line = readline("minishell$ ");
		if (!line)
		{
			rl_clear_history();
			ft_putendl_fd ("exit", 1);
			ft_lstclear_heap (&gob.heap);
			ft_lstclear_env (&gob.envlst);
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
				expand_commands(&cmds);
				creat_her_docs(&cmds);
				expand_wildcard(&cmds);
				// t_cmdl *node = cmds;
				// while (node)
				// {
				// 	// if (node->token_type == e_heredoc)
				// 	// {
				// 	// 	// char buff[100];
				// 	// 	// read(node->fd,buff, 100);
				// 	// 	// printf("buff is :%s\n", buff);
				// 	// }
				// 	int i = 0;
				// 	while (node->content[i])
				// 	{
				// 		printf("|%s|%u|", node->content[i],node->token_type);
				// 		i++;
				// 	}
				// 	printf("\n");
				// 	node = node->next;
				// }
				t_ex_tree	*tree;
				tree = set_cmdl_in_tree(cmds);
				pids = NULL;
				execute(tree, &pids);
				ft_lstwait_pid(pids, &gob.exit_statu);
				gob.exit_statu = WEXITSTATUS (gob.exit_statu);
			}
		}
		free(line);
		ft_lstclear_heap (&gob.heap);
	}
	return (0);
}
