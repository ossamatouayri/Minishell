/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ostouayr <ostouayr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/19 23:19:12 by blessed           #+#    #+#             */
/*   Updated: 2025/06/18 11:17:31 by ostouayr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	g_exit_statu;

int	is_allspaces(char *str)
{
	while (*str == 32 || (*str >= 9 && *str <= 13))
		str++;
	if (!*str)
		return (1);
	return (0);
}

void	ft_exiter(void)
{
	rl_clear_history();
	ft_putendl_fd ("exit", 1);
	ft_malloc(0, 1);
	ft_env(NULL, 1);
	exit(g_exit_statu);
}

static void	promt(t_promt_vars *prmtv)
{
	t_pid		*pids;

	prmtv->line = readline("minishell$ ");
	if (!prmtv->line)
		ft_exiter();
	if (!is_allspaces(prmtv->line))
		add_history(prmtv->line);
	prmtv->cmd_args = advanced_split(prmtv->line, "&|<>()");
	if (prmtv->cmd_args)
	{
		prmtv->cmds = NULL;
		creat_linked_list(&prmtv->cmds, prmtv->cmd_args, prmtv->line);
		if (prmtv->cmds && check_syntax_error(&prmtv->cmds, prmtv->line))
		{
			prmtv->cmds = NULL;
			recreat_linked_list(&prmtv->cmds, prmtv->line, prmtv->cmd_args);
			if (creat_her_docs(&prmtv->cmds) == -1)
				return ;
			prmtv->tree = set_cmdl_in_tree(prmtv->cmds);
			pids = NULL;
			execute(prmtv->tree, &pids);
			(ft_lstwait_pid(pids), signal(SIGINT, normal_handler));
		}
	}
}

int	main(int ac, char **av, char **env)
{
	t_promt_vars	promt_vars;

	(void)ac;
	(void)av;
	printf ("-> %p\n", env);
	creat_env(env);
	signal (SIGQUIT, SIG_IGN);
	signal (SIGINT, normal_handler);
	promt_vars.line = NULL;
	promt_vars.tree = NULL;
	promt_vars.cmd_args = NULL;
	promt_vars.cmds = NULL;
	while (1)
	{
		promt(&promt_vars);
		(free(promt_vars.line), ft_malloc(0, 1));
	}
}
