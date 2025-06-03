/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aabouriz <aabouriz@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/19 23:19:12 by blessed           #+#    #+#             */
/*   Updated: 2025/06/02 18:31:42 by aabouriz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_gob	g_ob;

static void	ft_exiter(void)
{
	rl_clear_history();
	ft_putendl_fd ("exit", 1);
	ft_lstclear_heap (&g_ob.heap);
	ft_lstclear_env (&g_ob.envlst);
	exit(g_ob.exit_statu);
}

static void	promt(char *line, t_tree *tree, char **cmd_args)
{
	t_cmdl		*cmds;
	t_pid		*pids;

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
				return ;
			tree = set_cmdl_in_tree(cmds);
			pids = NULL;
			execute(tree, &pids);
			ft_lstwait_pid(pids, &g_ob.exit_statu);
			signal(SIGINT, handler);
		}
	}
}

int	main(int ac, char **av, char **envp)
{
	char		*line;
	t_tree		*tree;
	char		**cmd_args;

	(void)ac;
	(void)av;
	g_ob.envlst = NULL;
	creat_env(envp, &g_ob.envlst);
	signal (SIGQUIT, SIG_IGN);
	signal (SIGINT, handler);
	line = NULL;
	tree = NULL;
	cmd_args = NULL;
	while (1)
	{
		promt(line, tree, cmd_args);
		(free(line), ft_lstclear_heap (&g_ob.heap));
	}
}
