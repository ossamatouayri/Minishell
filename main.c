/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blessed <blessed@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/19 23:19:12 by blessed           #+#    #+#             */
/*   Updated: 2025/05/26 13:25:13 by blessed          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_gob	g_ob;

static void	ft_exiter()
{
	rl_clear_history();
	ft_putendl_fd ("exit", 1);
	ft_lstclear_heap (&g_ob.heap);
	ft_lstclear_env (&g_ob.envlst);
	exit(EXIT_SUCCESS);
}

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
	signal (SIGINT, handler);
	while (1)
	{
		g_ob.mode = e_normal_mode;
		line = readline("minishell$ ");
		if (!line)
			ft_exiter();
		add_history(line);
		cmd_args = advanced_split(line, "&|<>()");
		if (cmd_args)
		{
			cmds = NULL;
			creat_linked_list(&cmds, cmd_args, line);
			if (cmds && check_syntax_error(&cmds, line))
			{
				cmds = NULL;
				recreat_linked_list(&cmds, line, cmd_args);
				if (creat_her_docs(&cmds) == -1)
					continue ;
				t_tree	*tree;
				tree = set_cmdl_in_tree(cmds);
				pids = NULL;
				execute(tree, &pids);
				ft_lstwait_pid(pids, &g_ob.exit_statu);
			}
		}
		(free(line), ft_lstclear_heap (&g_ob.heap));
	}
}
